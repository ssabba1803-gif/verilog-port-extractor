#pragma once
#include <string>

namespace vpe {
struct PreviousPort {
  std::string moduleName;
  std::string sheetName;
  std::string direction;
  std::string bitDepth;
  std::string name;
  std::string description;
  std::string comment;
};
}  // namespace vpe
