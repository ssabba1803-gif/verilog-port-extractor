#include "LlmService.h"
#include "../../core/llm/LlmChecker.h"

namespace {
vpe::LlmCheckResult skippedResult(const std::string& moduleName,
                                  const std::string& model) {
  vpe::LlmCheckResult r;
  r.moduleName = moduleName;
  r.model = model;
  r.status = vpe::LlmStatus::Skipped;
  r.detail = "사용자 취소로 건너뜀";
  return r;
}
}  // namespace

void LlmService::runModules(vpe::LlmProfile prof, std::string key,
                            std::vector<vpe::ModuleInfo> modules,
                            std::vector<std::string> warnings,
                            int chunkLimit) {
  QVariantList all;
  for (size_t i = 0; i < modules.size(); ++i) {
    vpe::LlmCheckResult r;
    if (cancelled_.load()) {
      r = skippedResult(modules[i].name, prof.model);
    } else {
      vpe::LlmPromptInput input;
      input.moduleName = modules[i].name;
      input.ports = modules[i].ports;
      input.warnings = warnings;
      r = vpe::runLlmCheck(*transport_, prof, key, input,
                           static_cast<size_t>(chunkLimit), &cancelled_);
      if (r.status == vpe::LlmStatus::Skipped) {
        r = skippedResult(modules[i].name, prof.model);
      }
    }
    QVariantMap m = llmResultToMap(r);
    all.append(m);
    emit moduleFinished(static_cast<int>(i), m);
    if (!cancelled_.load()) { continue; }
    for (size_t j = i + 1; j < modules.size(); ++j) {
      QVariantMap sj = llmResultToMap(
          skippedResult(modules[j].name, prof.model));
      all.append(sj);
      emit moduleFinished(static_cast<int>(j), sj);
    }
    break;
  }
  emit allFinished(all);
}
