#pragma once
#include <map>
#include <string>
#include <vector>
#include "ExprResult.h"
#include "RangeParser.h"
#include "WidthCalculator.h"

namespace vpe {
namespace widthdetail {
struct Part {
  std::vector<long long> sizes;
  std::vector<std::string> symbols;
  long long product = 1;
  std::string reason;
};

WidthState toWidthState(ExprState s);
WidthState worseState(WidthState a, WidthState b);
bool addOneDim(Part& part, const RangeDim& d,
               const std::map<std::string, long long>& vars,
               WidthResult& fail);
}  // namespace widthdetail
}  // namespace vpe
