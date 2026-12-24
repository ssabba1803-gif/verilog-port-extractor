#pragma once
#include <string>

namespace vpe {
struct OutputPlan {
  std::string finalPath;
  std::string backupPath;
  std::string tempPath;
  bool usesTimestampedName = false;
};

OutputPlan planOutput(const std::string& dir, const std::string& baseName,
                      const std::string& ext, bool exists, bool locked,
                      const std::string& stamp);
}  // namespace vpe
