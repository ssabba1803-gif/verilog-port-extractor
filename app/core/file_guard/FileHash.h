#pragma once
#include <string>

namespace vpe {
std::string hashBytes(const std::string& data);
std::string hashFile(const std::string& path);
}  // namespace vpe
