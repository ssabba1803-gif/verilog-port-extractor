#pragma once
#include <map>
#include <string>
#include <vector>

namespace vpe {
struct FileListResult {
  std::vector<std::string> files;
  std::vector<std::string> includeDirs;
  std::map<std::string, std::string> defines;
  std::vector<std::string> errors;
};

FileListResult parseFileList(const std::string& listPath,
                             const std::string& text);
}  // namespace vpe
