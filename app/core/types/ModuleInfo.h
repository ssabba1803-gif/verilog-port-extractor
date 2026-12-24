#pragma once
#include <string>
#include <vector>
#include "PortInfo.h"

namespace vpe {
struct ModuleInfo {
  std::string name;
  std::string sourceFile;
  int sourceLine = 0;
  std::string selectionReason;
  std::vector<PortInfo> ports;
};
}  // namespace vpe
