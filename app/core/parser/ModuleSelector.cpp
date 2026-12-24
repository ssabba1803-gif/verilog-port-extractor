#include "SelectorInternal.h"

namespace vpe {
SelectionResult selectModules(
    const std::vector<ModuleCandidate>& all,
    const std::vector<std::string>& requested,
    const std::vector<std::string>& inputFileStems) {
  // 1) 사용자 지정 모듈
  if (!requested.empty()) {
    return seldetail::selectRequested(all, requested);
  }
  // 2) 이름이 top
  SelectionResult top = seldetail::namedTop(all);
  if (!top.selected.empty()) { return top; }
  // 3) 파일명과 이름이 같은 모듈
  SelectionResult byFile = seldetail::fileNamed(all, inputFileStems);
  if (!byFile.selected.empty()) { return byFile; }
  // 4) 인스턴스되지 않은 모듈이 하나뿐
  std::vector<ModuleCandidate> roots;
  for (const ModuleCandidate& c : all) {
    if (!c.instantiatedByOther) { roots.push_back(c); }
  }
  if (roots.size() == 1) {
    return seldetail::pick(
        roots[0], "다른 모듈이 인스턴스하지 않는 유일한 모듈");
  }
  // 5) 선택 팝업 후보
  SelectionResult r;
  r.needsUserChoice = true;
  for (const ModuleCandidate& c : roots) { r.candidates.push_back(c.name); }
  if (r.candidates.empty()) {
    for (const ModuleCandidate& c : all) { r.candidates.push_back(c.name); }
  }
  return r;
}
}  // namespace vpe
