#pragma once
#include "ModuleSelector.h"

namespace vpe {
namespace seldetail {
std::string lowerText(std::string s);
SelectionResult pick(const ModuleCandidate& c, const std::string& why);
SelectionResult selectRequested(const std::vector<ModuleCandidate>& all,
    const std::vector<std::string>& requested);
SelectionResult namedTop(const std::vector<ModuleCandidate>& all);
SelectionResult fileNamed(const std::vector<ModuleCandidate>& all,
                          const std::vector<std::string>& stems);
}  // namespace seldetail
}  // namespace vpe
