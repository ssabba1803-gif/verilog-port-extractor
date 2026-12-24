#include "SelectorInternal.h"

namespace vpe {
namespace seldetail {
SelectionResult pick(const ModuleCandidate& c, const std::string& why) {
  SelectionResult r;
  r.selected.push_back(c.name);
  r.reasons.push_back(why);
  return r;
}

SelectionResult selectRequested(const std::vector<ModuleCandidate>& all,
    const std::vector<std::string>& requested) {
  SelectionResult r;
  for (const std::string& want : requested) {
    bool found = false;
    for (const ModuleCandidate& c : all) {
      if (c.name == want) { found = true; break; }
    }
    if (!found) {
      r.missingRequested.push_back(want);
      continue;
    }
    bool dup = false;
    for (const std::string& s : r.selected) {
      if (s == want) { dup = true; }
    }
    if (dup) { continue; }
    r.selected.push_back(want);
    r.reasons.push_back("사용자 지정");
  }
  return r;
}
}  // namespace seldetail
}  // namespace vpe
