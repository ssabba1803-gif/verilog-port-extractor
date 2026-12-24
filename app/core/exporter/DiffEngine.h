#pragma once
#include <map>
#include <string>
#include <vector>
#include "../types/ChangeEntry.h"
#include "../types/ModuleInfo.h"
#include "../types/PreviousPort.h"

namespace vpe {
struct DiffOutput {
  std::vector<ChangeEntry> changes;
  std::map<std::string, std::string> keptDescriptions;
};

DiffOutput diffAgainstPrevious(
    const std::vector<PreviousPort>& previous,
    const std::vector<ModuleInfo>& now);
void applyKeptDescriptions(
    std::vector<ModuleInfo>& modules,
    const std::map<std::string, std::string>& kept);
}  // namespace vpe
