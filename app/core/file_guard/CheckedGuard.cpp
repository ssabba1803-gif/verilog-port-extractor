#include "CheckedGuard.h"
#include <filesystem>
#include "FileGuard.h"
#include "FileHash.h"
#include "FileLockChecker.h"
#include "PathUtil.h"

namespace vpe {
namespace fs = std::filesystem;
namespace {
fs::path toPath(const std::string& s) {
  return fs::path(std::u8string(s.begin(), s.end()));
}
}  // namespace

FileSnapshot takeSnapshot(const std::string& path) {
  FileSnapshot snap;
  snap.path = path;
  std::error_code ec;
  fs::path p = toPath(path);
  if (!fs::exists(p, ec)) { return snap; }
  snap.size = fs::file_size(p, ec);
  snap.hash = hashFile(path);
  snap.valid = !ec;
  return snap;
}

bool snapshotUnchanged(const FileSnapshot& snap) {
  if (!snap.valid) { return false; }
  FileSnapshot now = takeSnapshot(snap.path);
  if (!now.valid) { return false; }
  return now.hash == snap.hash && now.size == snap.size;
}

std::string planCheckedPath(const std::string& finalPath,
                            const std::string& stamp) {
  fs::path p = toPath(finalPath);
  std::string stem = pathToUtf8(p.stem());
  fs::path dir = p.parent_path();
  std::string ext = p.extension().string();
  std::string candidate =
      pathToUtf8(dir / pathFromUtf8(stem + "_checked" + ext));
  if (!fileExists(candidate)) { return candidate; }
  return pathToUtf8(dir /
      pathFromUtf8(stem + "_checked_" + stamp + ext));
}

bool commitCheckedWrite(const std::string& finalPath,
                        const std::string& tempPath,
                        const FileSnapshot& snap,
                        const std::string& stamp,
                        std::string& outPath, std::string& error) {
  bool safe = snapshotUnchanged(snap) && !isFileLocked(finalPath);
  if (!safe) {
    // 점검 사이에 사용자가 수정하거나 열어 두었으면 덮어쓰지 않는다.
    outPath = planCheckedPath(finalPath, stamp);
    return moveReplace(tempPath, outPath, error);
  }
  outPath = finalPath;
  return moveReplace(tempPath, finalPath, error);
}
}  // namespace vpe
