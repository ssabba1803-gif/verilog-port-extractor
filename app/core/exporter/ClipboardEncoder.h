#pragma once
#include <string>
#include <vector>
#include "../types/ModuleInfo.h"

namespace vpe {
std::string encodePortsTsv(const ModuleInfo& m,
                           const std::vector<int>& rowIndices,
                           bool includeHeader);
}  // namespace vpe
