#include "SelectorInternal.h"

namespace vpe {
SelectionResult selectModules(
    const std::vector<ModuleCandidate>& all,
    const std::vector<std::string>& requested) {
  // 1) 사용자가 명시한 모듈만 허용한다(임의 자동 선택 금지).
  if (!requested.empty()) {
    return seldetail::selectRequested(all, requested);
  }
  // 2) 다른 모듈이 인스턴스화하지 않은 모듈 = 최상위 후보.
  std::vector<ModuleCandidate> roots;
  for (const ModuleCandidate& c : all) {
    if (!c.instantiatedByOther) { roots.push_back(c); }
  }
  if (roots.empty()) {
    SelectionResult r;
    r.noCandidate = true;
    r.error = "최상위 모듈 후보를 찾지 못했습니다";
    return r;
  }
  if (roots.size() == 1) {
    return seldetail::pick(
        roots[0], "다른 모듈이 인스턴스화하지 않는 유일한 최상위 모듈");
  }
  // 3) 후보가 여럿이면 임의 선택하지 않고 사용자/--top 지정을 요구한다.
  SelectionResult r;
  r.needsUserChoice = true;
  r.error = "최상위 모듈 후보가 여러 개입니다";
  for (const ModuleCandidate& c : roots) { r.candidates.push_back(c.name); }
  return r;
}
}  // namespace vpe
