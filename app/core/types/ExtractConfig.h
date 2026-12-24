#pragma once
#include <map>
#include <string>
#include <vector>

namespace vpe {
struct ExtractConfig {
  std::vector<std::string> inputFiles;
  std::vector<std::string> topModules;
  std::vector<std::string> includeDirs;
  std::map<std::string, std::string> defines;
  std::map<std::string, long long> parameterOverrides;
  std::string outputDir;
  std::string profileName;
  bool llmEnabled = false;
  int llmTimeoutSec = 300;
  int chunkCharLimit = 6000;
};
}  // namespace vpe
