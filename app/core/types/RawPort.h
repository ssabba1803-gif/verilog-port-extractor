#pragma once
#include <string>

namespace vpe {
struct RawPort {
  std::string name;
  std::string direction;
  std::string typeText;
  std::string rangeText;
  std::string arrayText;
  std::string declaration;
  std::string dataType;
  std::string interfaceName;
  bool isInterface = false;
  int sourceLine = 0;
  int sourceColumn = 0;
  int slangWidth = -1;
  std::string evalNote;
};
}  // namespace vpe
