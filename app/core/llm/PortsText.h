#pragma once
#include <string>
#include <vector>
#include "../types/PortInfo.h"

namespace vpe {
std::string portLine(const PortInfo& p);
std::string portsAsLines(const std::vector<PortInfo>& ports);
}  // namespace vpe
