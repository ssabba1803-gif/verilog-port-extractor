#include "RangeParser.h"
#include <string>

namespace vpe {
namespace {
bool isUnsupportedChar(char c) {
  static const std::string bad = "&|^~!<>=?{}[],.'\"`@#;\\";
  return bad.find(c) != std::string::npos;
}

std::string posText(size_t pos) {
  return " (위치 " + std::to_string(pos) + ")";
}
}  // namespace

RangeDim parseRangeInner(const std::string& inner, size_t basePos,
                         WidthState& state, std::string& error) {
  RangeDim d;
  d.original = trimText(inner);
  if (d.original.empty()) {
    state = WidthState::Invalid;
    error = "빈 범위식" + posText(basePos);
    return d;
  }
  int depth = 0;
  int colons = 0;
  size_t colonPos = 0;
  for (size_t i = 0; i < d.original.size(); ++i) {
    const char c = d.original[i];
    if (c == '(') { ++depth; continue; }
    if (c == ')' && depth == 0) {
      state = WidthState::Invalid;
      error = "짝 없는 닫는 괄호" + posText(basePos + i);
      return d;
    }
    if (c == ')') { --depth; continue; }
    if (c == ':' && depth == 0) { ++colons; colonPos = i; continue; }
    if (isUnsupportedChar(c)) {
      state = WidthState::Unsupported;
      error = "지원하지 않는 문자 '" + std::string(1, c) + "'" +
              posText(basePos + i);
      return d;
    }
  }
  if (depth != 0) {
    state = WidthState::Invalid;
    error = "여는 괄호 닫힘 누락" + posText(basePos);
    return d;
  }
  if (colons > 1) {
    state = WidthState::Invalid;
    error = "범위 구분자(:)가 여러 개" + posText(basePos + colonPos);
    return d;
  }
  if (colons == 0) {
    d.msb = d.original;
    return d;
  }
  d.hasColon = true;
  d.msb = trimText(d.original.substr(0, colonPos));
  d.lsb = trimText(d.original.substr(colonPos + 1));
  if (d.msb.empty() || d.lsb.empty()) {
    state = WidthState::Invalid;
    error = "범위 경계가 비어 있음" + posText(basePos + colonPos);
  }
  return d;
}
}  // namespace vpe
