#include "PathUtil.h"
#include <filesystem>

namespace vpe {
std::filesystem::path pathFromUtf8(const std::string& utf8) {
  std::u8string u8(utf8.begin(), utf8.end());
  return std::filesystem::path(u8);
}

std::string pathToUtf8(const std::filesystem::path& p) {
  std::u8string u8 = p.generic_u8string();
  return std::string(u8.begin(), u8.end());
}
}  // namespace vpe
