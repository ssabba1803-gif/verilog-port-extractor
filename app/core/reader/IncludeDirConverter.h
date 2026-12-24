#pragma once
#include <string>
#include <vector>
#include "../types/Diagnostic.h"

namespace vpe {
bool convertIncludeDir(const std::string& srcDir,
                       const std::string& dstDir,
                       std::vector<Diagnostic>& diags);
}  // namespace vpe
