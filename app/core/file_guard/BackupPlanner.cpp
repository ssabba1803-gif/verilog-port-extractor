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
}  // namespace

OutputPlan planOutput(const std::string& dir, const std::string& baseName,
                      const std::string& ext, bool exists, bool locked,
                      const std::string& stamp) {
  OutputPlan plan;
  std::string plain = baseName + ext;
  plan.finalPath = joinPath(dir, plain);
  plan.tempPath = joinPath(dir, baseName + ".tmp_" + stamp + ext);
  if (!exists) { return plan; }
  if (locked) {
    // 기존 파일이 열려 있어 이름을 바꿀 수 없으면 새 파일에 시간을 붙인다.
    plan.finalPath = joinPath(dir, baseName + "_" + stamp + ext);
    plan.usesTimestampedName = true;
    return plan;
  }
  plan.backupPath =
      joinPath(dir, baseName + "_backup_" + stamp + ext);
  return plan;
}
}  // namespace vpe
