#pragma once
#include <map>
#include <string>
#include <vector>
#include "RawPort.h"

namespace vpe {
struct RawModule {
  std::string name;
  std::string sourceFile;
  int sourceLine = 0;
  bool instantiatedByOther = false;
  std::map<std::string, long long> parameters;
  std::vector<RawPort> ports;
};
}  // namespace vpe
