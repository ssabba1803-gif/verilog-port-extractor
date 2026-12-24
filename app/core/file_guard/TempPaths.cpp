#include "TempPaths.h"
#include <filesystem>
#include "PathUtil.h"

namespace vpe {
std::string tempBaseDir() {
  std::error_code ec;
  const std::filesystem::path base =
      std::filesystem::temp_directory_path(ec) / "verilog-port-extractor";
  std::filesystem::create_directories(base, ec);
  return pathToUtf8(base);
}
}  // namespace vpe
