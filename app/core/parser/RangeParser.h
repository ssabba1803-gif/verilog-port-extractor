#pragma once
#include <string>
#include <vector>
#include "../types/WidthState.h"

namespace vpe {
struct RangeDim {
  std::string msb;
  std::string lsb;
  bool hasColon = false;
  std::string original;  // 대괄호 안 원본 표현(무손실 보존)
};

// state: Resolved = 구문 정상, Invalid = 구문 오류, Unsupported = 미지원.
struct RangeParseResult {
  WidthState state = WidthState::Resolved;
  std::vector<RangeDim> dims;
  std::string original;  // 입력 전체에서 앞뒤 공백만 제거한 원본
  std::string error;
};

RangeParseResult parseRange(const std::string& text);
RangeDim parseRangeInner(const std::string& inner, size_t basePos,
                         WidthState& state, std::string& error);
std::string trimText(const std::string& s);
}  // namespace vpe
