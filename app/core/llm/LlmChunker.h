#pragma once
#include <vector>
#include "../types/PortInfo.h"

namespace vpe {
std::vector<std::vector<PortInfo>> splitPortChunks(
    const std::vector<PortInfo>& ports, size_t maxChars);
}  // namespace vpe
