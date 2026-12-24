#pragma once
#include <cstdint>
#include <string>

namespace vpe {
struct FileSnapshot {
  std::string path;
  std::string hash;
  std::uintmax_t size = 0;
  bool valid = false;
};

FileSnapshot takeSnapshot(const std::string& path);
bool snapshotUnchanged(const FileSnapshot& snap);
std::string planCheckedPath(const std::string& finalPath,
                            const std::string& stamp);
bool commitCheckedWrite(const std::string& finalPath,
                        const std::string& tempPath,
                        const FileSnapshot& snap,
                        const std::string& stamp,
                        std::string& outPath, std::string& error);
}  // namespace vpe
