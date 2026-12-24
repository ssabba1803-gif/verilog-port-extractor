#pragma once
#include <string>
#include "ExprResult.h"
#include "RangeParser.h"

namespace vpe {
namespace widthdetail {
struct Endpoint {
  ExprResult eval;
  std::string raw;
};

std::string compactExpr(const std::string& s);
std::string simplifyAddConst(const std::string& expr, long long delta);
std::string symbolicDimText(const RangeDim& dim, const Endpoint& msb,
                            const Endpoint& lsb);
}  // namespace widthdetail
}  // namespace vpe
