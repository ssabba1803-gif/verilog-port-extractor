#include <filesystem>
#include "../parser/ModuleSelector.h"
#include "PipelineInternal.h"

namespace vpe {
namespace pipeline {
void fillModules(const ExtractConfig& cfg, const PreparedInputs& prep,
                 FrontendResult& fr, ExtractResult& res) {
  using fs::path;
  // 1) 모듈 후보 목록(원본 경로로 되돌림)
  std::vector<ModuleCandidate> cands;
  for (const RawModule& rm : fr.modules) {
    ModuleCandidate c;
    c.name = rm.name;
    c.file = mapToOriginal(prep, rm.sourceFile);
    c.line = rm.sourceLine;
    c.instantiatedByOther = rm.instantiatedByOther;
    cands.push_back(c);
  }
  res.moduleCountFound = static_cast<int>(cands.size());
  // 2) 5단계 선택 규칙 적용
  std::vector<std::string> stems;
  for (const SourceText& st : prep.sources) {
    stems.push_back(path(st.path).stem().string());
  }
  SelectionResult sel = selectModules(cands, cfg.topModules, stems);
  if (sel.needsUserChoice) {
    res.needsModuleChoice = true;
    res.candidateModules = sel.candidates;
    addError(res, "선택", res.inputFile,
             "최상위 모듈을 하나로 정할 수 없습니다",
             "선택 창에서 모듈을 고르거나 --top을 지정하세요");
    return;
  }
  for (const std::string& miss : sel.missingRequested) {
    addError(res, "선택", res.inputFile,
             "지정한 모듈을 찾지 못함: " + miss, "--top 이름을 확인하세요");
  }
  if (sel.selected.empty()) {
    addError(res, "선택", res.inputFile, "모듈을 찾지 못했습니다");
    return;
  }
  res.selectionReasons = sel.reasons;
  // 3) 선택한 모듈의 포트 추출
  res.modules.clear();
  for (size_t i = 0; i < sel.selected.size(); ++i) {
    const RawModule* raw = nullptr;
    for (const RawModule& rm : fr.modules) {
      if (rm.name == sel.selected[i]) { raw = &rm; break; }
    }
    if (raw == nullptr) { continue; }
    RawModule copy = *raw;
    copy.sourceFile = mapToOriginal(prep, raw->sourceFile);
    std::string text = sourceTextFor(prep, copy.sourceFile, raw->sourceFile);
    res.modules.push_back(extractModulePorts(copy, text,
        cfg.parameterOverrides, defineInts(prep.defines), sel.reasons[i]));
  }
  // 4) 구조 검증과 이전 결과 비교
  validateAndDiff(cfg, prep, res);
}
}  // namespace pipeline
}  // namespace vpe
