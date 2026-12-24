#pragma once
#include <string>

namespace vpe {
bool readAllBytes(const std::string& path, std::string& out);
bool writeAllBytes(const std::string& path, const std::string& data);
}  // namespace vpe
