#pragma once
#include <string>
#include <vector>

namespace vpe {
struct ModuleCandidate {
  std::string name;
  std::string file;
  int line = 0;
  bool instantiatedByOther = false;
};

struct SelectionResult {
  std::vector<std::string> selected;
  std::vector<std::string> reasons;
  bool needsUserChoice = false;
  bool noCandidate = false;
  std::vector<std::string> candidates;
  std::vector<std::string> missingRequested;
  std::string error;
};

SelectionResult selectModules(
    const std::vector<ModuleCandidate>& all,
    const std::vector<std::string>& requested);
}  // namespace vpe
