#include "WidthSymbolic.h"
#include "ExprArith.h"

namespace vpe {
namespace widthdetail {
std::string symbolicDimText(const RangeDim& dim, const Endpoint& msb,
                            const Endpoint& lsb) {
  const bool mOk = msb.eval.state == ExprState::Ok;
  const bool lOk = lsb.eval.state == ExprState::Ok;
  if (!dim.hasColon) { return compactExpr(msb.raw); }
  if (!mOk && lOk && lsb.eval.value == 0) {
    return simplifyAddConst(msb.raw, 1);
  }
  if (mOk && !lOk && msb.eval.value == 0) {
    return simplifyAddConst(lsb.raw, 1);
  }
  if (mOk && !lOk) { return compactExpr(lsb.raw); }
  if (!mOk && lOk) {
    const ExprResult d = arithSub(1, lsb.eval.value);
    return d.state == ExprState::Ok ? simplifyAddConst(msb.raw, d.value)
                                    : compactExpr(dim.original);
  }
  return compactExpr(dim.original);
}
}  // namespace widthdetail
}  // namespace vpe
