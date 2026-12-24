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

std::vector<RangeDim> parseRangeDims(const std::string& text) {
  std::vector<RangeDim> out;
  size_t i = 0;
  while (i < text.size()) {
    size_t lb = text.find('[', i);
    if (lb == std::string::npos) { break; }
    size_t rb = text.find(']', lb);
    if (rb == std::string::npos) { break; }
    std::string inner = trimText(text.substr(lb + 1, rb - lb - 1));
    size_t colon = inner.find(':');
    RangeDim d;
    if (colon == std::string::npos) {
      d.msb = inner;
    } else {
      d.msb = trimText(inner.substr(0, colon));
      d.lsb = trimText(inner.substr(colon + 1));
      d.hasColon = true;
    }
    out.push_back(d);
    i = rb + 1;
  }
  return out;
}
}  // namespace vpe
