#pragma once
#include <map>
#include <string>
#include <vector>

namespace vpe {
struct ExtractConfig {
  std::vector<std::string> inputFiles;
  std::vector<std::string> topModules;
  std::map<std::string, std::string> defines;
  std::map<std::string, long long> parameterOverrides;
  std::string outputDir;
};
}  // namespace vpe
