#pragma once
#include <set>
#include <string>
#include <vector>

namespace vpe {
std::string outputBaseName(const std::string& inputPath);
std::string fitSheetName(const std::string& raw,
                         std::set<std::string>& used);
std::vector<std::string> makePortsSheetNames(
    const std::vector<std::string>& modules);
}  // namespace vpe
