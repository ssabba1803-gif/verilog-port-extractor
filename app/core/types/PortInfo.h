#pragma once
#include <string>
#include "WidthState.h"

namespace vpe {
struct PortInfo {
  std::string moduleName;
  std::string name;
  std::string direction;
  int bitDepth = 0;
  bool widthKnown = false;
  // 폭을 확정하지 못했을 때 Bit Depth 열에 그대로 보여 줄 식.
  std::string widthExpr;
  WidthState widthState = WidthState::Unresolved;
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
