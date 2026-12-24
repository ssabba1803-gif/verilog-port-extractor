#include "RangeParser.h"
#include <cctype>

namespace vpe {
std::string trimText(const std::string& s) {
  size_t a = 0;
  size_t b = s.size();
  while (a < b && std::isspace(static_cast<unsigned char>(s[a]))) { ++a; }
  while (b > a && std::isspace(static_cast<unsigned char>(s[b - 1]))) {
    --b;
  }
  return s.substr(a, b - a);
}

namespace {
size_t findCloseBracket(const std::string& s, size_t open) {
  int depth = 0;
  for (size_t j = open; j < s.size(); ++j) {
    if (s[j] == '[') { ++depth; continue; }
    if (s[j] != ']') { continue; }
    --depth;
    if (depth == 0) { return j; }
  }
  return std::string::npos;
}

RangeParseResult badRange(const std::string& original,
                          const std::string& error) {
  RangeParseResult out;
  out.state = WidthState::Invalid;
  out.original = original;
  out.error = error;
  return out;
}
}  // namespace

RangeParseResult parseRange(const std::string& text) {
  RangeParseResult out;
  out.original = trimText(text);
  size_t i = 0;
  while (i < out.original.size()) {
    const char c = out.original[i];
    if (std::isspace(static_cast<unsigned char>(c))) { ++i; continue; }
    if (c != '[') {
      return badRange(out.original,
          "대괄호가 아닌 문자 (위치 " + std::to_string(i + 1) + ")");
    }
    const size_t close = findCloseBracket(out.original, i);
    if (close == std::string::npos) {
      return badRange(out.original,
          "닫는 대괄호 ] 누락 (위치 " + std::to_string(i + 1) + ")");
    }
    const std::string inner =
        out.original.substr(i + 1, close - i - 1);
    WidthState st = WidthState::Resolved;
    std::string err;
    RangeDim d = parseRangeInner(inner, i + 2, st, err);
    if (st != WidthState::Resolved) {
      out.state = st;
      out.error = err;
      return out;
    }
    out.dims.push_back(d);
    i = close + 1;
  }
  return out;
}
}  // namespace vpe
