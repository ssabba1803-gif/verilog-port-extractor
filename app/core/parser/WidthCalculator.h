#pragma once
#include <map>
#include <string>
#include "../types/RawPort.h"
#include "../types/WidthState.h"

namespace vpe {
struct WidthResult {
  WidthState state = WidthState::Unresolved;
  long long value = 0;  // Resolved일 때만 유효
  std::string detail;
  std::string widthText;  // 임시 확정 숫자 또는 보존할 원래 식
  std::string original;   // 원본 범위/배열 표현(무손실)
  std::string reason;
};

WidthResult computeWidth(const RawPort& port,
    const std::map<std::string, long long>& params,
    const std::map<std::string, long long>& defineInts);
}  // namespace vpe
