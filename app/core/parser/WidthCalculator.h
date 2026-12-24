#pragma once
#include <map>
#include <string>
#include "../types/RawPort.h"

namespace vpe {
struct WidthResult {
  long long value = 0;
  bool parsed = false;
  bool known = false;
  std::string detail;
  std::string unknownReason;
};

WidthResult computeWidth(const RawPort& port,
    const std::map<std::string, long long>& params,
    const std::map<std::string, long long>& defineInts);
}  // namespace vpe
