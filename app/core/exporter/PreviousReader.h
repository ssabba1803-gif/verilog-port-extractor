#pragma once
#include <string>
#include <vector>
#include "../types/PreviousPort.h"

namespace vpe {
bool readPreviousWorkbook(const std::string& path,
                          std::vector<PreviousPort>& out,
                          std::string& error);
}  // namespace vpe
