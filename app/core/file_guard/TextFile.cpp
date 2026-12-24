#include "TextFile.h"
#include <filesystem>
#include <fstream>
#include <sstream>
#include "PathUtil.h"

namespace vpe {
bool readAllBytes(const std::string& path, std::string& out) {
  std::ifstream in(pathFromUtf8(path), std::ios::binary);
  if (!in) { return false; }
  std::ostringstream ss;
  ss << in.rdbuf();
  out = ss.str();
  return true;
}

bool writeAllBytes(const std::string& path, const std::string& data) {
  std::error_code ec;
  std::filesystem::path p = pathFromUtf8(path);
  if (p.has_parent_path()) {
    std::filesystem::create_directories(p.parent_path(), ec);
  }
  std::ofstream out(p, std::ios::binary | std::ios::trunc);
  if (!out) { return false; }
  out.write(data.data(), static_cast<std::streamsize>(data.size()));
  return out.good();
}
}  // namespace vpe
