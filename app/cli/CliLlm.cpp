#include "CliLlm.h"
#include <cstdio>
#include "../core/file_guard/TimeStamp.h"
#include "../core/llm/CredentialStore.h"
#include "../core/llm/LlmChecker.h"
#include "../core/llm/ProfileStore.h"
#include "../core/llm/LlmStatusText.h"
#include "../gui/backend/AppPaths.h"
#include "../gui/backend/QtLlmTransport.h"

void runCliLlm(const vpe::ExtractConfig& cfg, vpe::ExtractResult& result) {
  std::vector<vpe::LlmProfile> profiles =
      vpe::loadProfiles(vpe::profilesFilePath());
  const vpe::LlmProfile* prof = nullptr;
  for (const vpe::LlmProfile& p : profiles) {
    if (p.name == cfg.profileName) { prof = &p; }
  }
  if (prof == nullptr) {
    std::fprintf(stderr, "LLM 프로필 없음: %s (점검만 건너뜀)\n",
                 cfg.profileName.c_str());
    return;
  }
  std::string key;
  vpe::loadSecret("profile:" + prof->name, key);
  if (prof->needsApiKey && key.empty()) {
    std::fprintf(stderr, "API 키 없음: 프로필 %s\n", prof->name.c_str());
    return;
  }
#ifdef VPE_COMPANY_PC
  if (prof->allowRemote || prof->isRemote()) {
    std::fprintf(stderr, "회사 PC는 원격 LLM 서버를 쓸 수 없습니다\n");
    return;
  }
#endif
  std::vector<std::string> warnings;
  for (const vpe::Diagnostic& d : result.diagnostics) {
    if (d.severity == vpe::Severity::Warning) {
      warnings.push_back(d.message);
    }
  }
  QtLlmTransport transport;
  result.llmResults.clear();
  for (const vpe::ModuleInfo& m : result.modules) {
    vpe::LlmPromptInput in;
    in.moduleName = m.name;
    in.ports = m.ports;
    in.warnings = warnings;
    vpe::LlmCheckResult r = vpe::runLlmCheck(
        transport, *prof, key, in,
        static_cast<size_t>(cfg.chunkCharLimit));
    std::printf("LLM %s: %s\n", m.name.c_str(),
                vpe::llmStatusText(r.status).c_str());
    result.llmResults.push_back(r);
  }
  std::string note;
  if (!vpe::rewriteAfterLlm(cfg, result, vpe::nowStamp(), note)) {
    std::fprintf(stderr, "LLM 점검 후 재저장 실패: %s\n", note.c_str());
    return;
  }
  if (!note.empty()) { std::printf("%s\n", note.c_str()); }
}
