#include <cctype>
#include "SelectorInternal.h"

namespace vpe {
namespace seldetail {
std::string lowerText(std::string s) {
  for (char& c : s) {
    c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
  }
  return s;
}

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
    r.selected.push_back(want);
    r.reasons.push_back("사용자 지정");
  }
  return r;
}

SelectionResult namedTop(const std::vector<ModuleCandidate>& all) {
  SelectionResult r;
  for (const ModuleCandidate& c : all) {
    if (c.name != "top") { continue; }
    r.selected.push_back(c.name);
    r.reasons.push_back("이름이 top");
  }
  return r;
}

bool stemMatches(const ModuleCandidate& c,
                 const std::vector<std::string>& stems) {
  std::string cs = lowerText(c.name);
  for (const std::string& s : stems) {
    if (lowerText(s) == cs) { return true; }
  }
  return false;
}

SelectionResult fileNamed(const std::vector<ModuleCandidate>& all,
                          const std::vector<std::string>& stems) {
  SelectionResult r;
  for (const ModuleCandidate& c : all) {
    if (!stemMatches(c, stems)) { continue; }
    r.selected.push_back(c.name);
    r.reasons.push_back("파일명과 이름이 같은 모듈");
  }
  return r;
}
}  // namespace seldetail
}  // namespace vpe
