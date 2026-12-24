#include <filesystem>
#include "../parser/ModuleSelector.h"
#include "../parser/PortExtractor.h"
#include "PipelineInternal.h"

namespace vpe {
namespace pipeline {
void extractSelectedPorts(const ExtractConfig& cfg, const PreparedInputs& prep,
                 FrontendResult& fr, ExtractResult& res) {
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
  // 2) 최상위 모듈 판별: 명시 지정 또는 인스턴스되지 않은 유일 모듈
  SelectionResult sel = selectModules(cands, cfg.topModules);
  if (sel.needsUserChoice) {
    res.needsModuleChoice = true;
    res.candidateModules = sel.candidates;
    addError(res, "선택", res.inputFile, sel.error,
             "--top으로 명시하거나 선택 창에서 모듈을 고르세요");
    return;
  }
  if (sel.noCandidate) {
    addError(res, "선택", res.inputFile, sel.error,
             "모듈 인스턴스 관계(순환 등)를 확인하세요");
    return;
  }
  for (const std::string& miss : sel.missingRequested) {
    addError(res, "선택", res.inputFile,
             "지정한 모듈을 찾지 못함: " + miss, "--top 이름을 확인하세요");
  }
  if (hasErrors(res)) { return; }
  if (sel.selected.empty()) {
    addError(res, "선택", res.inputFile, "모듈을 찾지 못했습니다");
    return;
  }
  res.selectionReasons = sel.reasons;
  // 3) 선택한 모듈만 포트 추출(하위 모듈 포트는 섞지 않는다)
  res.modules.clear();
  static const std::string noText;
  for (size_t i = 0; i < sel.selected.size(); ++i) {
    const RawModule* raw = nullptr;
    for (const RawModule& rm : fr.modules) {
      if (rm.name == sel.selected[i]) { raw = &rm; break; }
    }
    if (raw == nullptr) { continue; }
    RawModule copy = *raw;
    copy.sourceFile = mapToOriginal(prep, raw->sourceFile);
    const std::string* text = findSourceText(prep, copy.sourceFile);
    res.modules.push_back(extractModulePorts(copy,
        text != nullptr ? *text : noText,
        cfg.parameterOverrides, defineInts(prep.defines), sel.reasons[i]));
  }
  // 4) 구조 검증과 이전 결과 비교
  validateAndDiff(cfg, prep, res);
}
}  // namespace pipeline
}  // namespace vpe
