#include "BackupPlanner.h"
#include <filesystem>
#include "PathUtil.h"

namespace vpe {
namespace fs = std::filesystem;
namespace {
std::string joinPath(const std::string& dir, const std::string& file) {
  if (dir.empty()) { return file; }
  return pathToUtf8(pathFromUtf8(dir) / pathFromUtf8(file));
}

std::string uniquePath(const std::string& dir, const std::string& stem,
                       const std::string& ext) {
  for (int n = 0; n < 10000; ++n) {
    std::string suffix = n == 0 ? "" : "_" + std::to_string(n + 1);
    std::string candidate = joinPath(dir, stem + suffix + ext);
    if (!fs::exists(pathFromUtf8(candidate))) { return candidate; }
  }
  return joinPath(dir, stem + "_overflow" + ext);
}
}  // namespace

OutputPlan planOutput(const std::string& dir, const std::string& baseName,
                      const std::string& ext, bool exists, bool locked,
                      const std::string& stamp) {
  OutputPlan plan;
  std::string plain = baseName + ext;
  plan.finalPath = joinPath(dir, plain);
  plan.tempPath = uniquePath(dir, baseName + ".tmp_" + stamp, ext);
  if (!exists) { return plan; }
  if (locked) {
    // 기존 파일이 열려 있어 이름을 바꿀 수 없으면 새 파일에 시간을 붙인다.
    plan.finalPath = uniquePath(dir, baseName + "_" + stamp, ext);
    plan.usesTimestampedName = true;
    return plan;
  }
  plan.backupPath = uniquePath(dir, baseName + "_backup_" + stamp, ext);
  return plan;
}
}  // namespace vpe
