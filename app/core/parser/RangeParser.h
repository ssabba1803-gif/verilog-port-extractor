#pragma once
#include <string>
#include <vector>

namespace vpe {
struct RangeDim {
  std::string msb;
  std::string lsb;
  bool hasColon = false;
};

std::vector<RangeDim> parseRangeDims(const std::string& text);
std::string trimText(const std::string& s);
}  // namespace vpe
