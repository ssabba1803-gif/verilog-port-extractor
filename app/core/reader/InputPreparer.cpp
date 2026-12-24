#include "InputPreparer.h"
#include <string>
#include <filesystem>
#include "IncludeDirConverter.h"

namespace vpe {
namespace fs = std::filesystem;

void cleanupPrepared(const PreparedInputs& prep) {
  if (prep.tempDir.empty()) { return; }
  std::error_code ec;
  fs::remove_all(prep.tempDir, ec);
}

PreparedInputs prepareInputs(const ExtractConfig& cfg,
                             const std::string& tempRoot) {
  PreparedInputs p;
  p.tempDir = tempRoot;
  p.defines = cfg.defines;
  for (const std::string& input : cfg.inputFiles) {
    expandInputPath(p, input, 0);
  }
  for (size_t i = 0; i < cfg.includeDirs.size(); ++i) {
    fs::path dst = fs::path(tempRoot) / ("inc_" + std::to_string(i));
    convertIncludeDir(cfg.includeDirs[i], dst.generic_string(),
                      p.diagnostics);
    p.includeDirs.push_back(dst.generic_string());
  }
  for (const Diagnostic& d : p.diagnostics) {
    if (d.severity == Severity::Error) { p.ok = false; }
  }
  return p;
}
}  // namespace vpe
