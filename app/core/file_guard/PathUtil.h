#pragma once
#include <filesystem>
#include <string>

namespace vpe {
std::filesystem::path pathFromUtf8(const std::string& utf8);
std::string pathToUtf8(const std::filesystem::path& p);
}  // namespace vpe
