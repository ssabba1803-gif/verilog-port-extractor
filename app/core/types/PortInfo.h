#pragma once
#include <string>

namespace vpe {
struct PortInfo {
  std::string moduleName;
  std::string name;
  std::string direction;
  int bitDepth = 0;
  bool widthKnown = false;
  std::string declaration;
  std::string range;
  std::string array;
  std::string dataType;
  std::string parseStatus = "ok";
  std::string warning;
  std::string comment;
  std::string sourceFile;
  int sourceLine = 0;
};

inline std::string portKey(const std::string& module,
                           const std::string& name) {
  return module + "\x1f" + name;
}
}  // namespace vpe
