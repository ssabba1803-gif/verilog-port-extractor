#pragma once
#include "ModuleSelector.h"

namespace vpe {
namespace seldetail {
SelectionResult pick(const ModuleCandidate& c, const std::string& why);
SelectionResult selectRequested(const std::vector<ModuleCandidate>& all,
    const std::vector<std::string>& requested);
}  // namespace seldetail
}  // namespace vpe
