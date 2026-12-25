#include <climits>
#include <string>
#include "ExpressionEval.h"
#include "WidthDimEval.h"
#include "WidthInternal.h"
#include "WidthSymbolic.h"

namespace vpe {
namespace widthdetail {
namespace {
WidthState mergedState(bool hasColon, const ExprResult& m,
                       const ExprResult& l, std::string& why) {
  const WidthState mst = toWidthState(m.state);
  const WidthState lst = hasColon ? toWidthState(l.state) : mst;
  const WidthState merged = worseState(mst, lst);
  // m이 정상이고 l이 미정/미지원이면 l의 이유를 남긴다([7:UNKNOWN] 등).
  why = m.state == ExprState::Ok ? "" : m.reason;
  const bool lBad = lst == WidthState::Invalid ||
                    lst == WidthState::Unsupported;
  const bool takeL = why.empty() || (lBad && merged != mst);
  if (hasColon && takeL) { why = l.reason; }
  return merged;
}

unsigned long long magnitude(long long v) {
  if (v < 0) { return 0ULL - static_cast<unsigned long long>(v); }
  return static_cast<unsigned long long>(v);
}

bool dimSize(bool hasColon, long long msb, long long lsb, long long& out) {
  if (!hasColon) {
    out = msb;
    return msb > 0 && msb <= INT_MAX;
  }
  const unsigned long long a = magnitude(msb);
  const unsigned long long b = magnitude(lsb);
  const bool sameSign = (msb < 0) == (lsb < 0);
  unsigned long long diff = a >= b ? a - b : b - a;
  if (!sameSign) { diff = a + b; }
  if (diff >= static_cast<unsigned long long>(INT_MAX)) { return false; }
  out = static_cast<long long>(diff) + 1;
  return true;
}
}  // namespace

bool addOneDim(Part& part, const RangeDim& d,
               const std::map<std::string, long long>& vars,
               WidthResult& fail) {
  ExprResult m = evaluateExpr(d.msb, vars);
  ExprResult l;
  if (d.hasColon) { l = evaluateExpr(d.lsb, vars); }
  std::string why;
  const WidthState st = mergedState(d.hasColon, m, l, why);
  if (st == WidthState::Invalid) {
    fail = invalidWidth("잘못된 범위식: " + why, d.original);
    return false;
  }
  if (st == WidthState::Unsupported) {
    fail = unsupportedWidth("지원하지 않는 범위식: " + why, d.original);
    return false;
  }
  if (st == WidthState::Unresolved) {
    Endpoint me{m, d.msb};
    Endpoint le{l, d.lsb};
    const std::string sym = symbolicDimText(d, me, le);
    part.symbols.push_back(sym.empty() ? d.original : sym);
    part.reason = part.reason.empty() ? why : part.reason;
    return true;
  }
  long long sz = 0;
  if (!dimSize(d.hasColon, m.value, l.value, sz)) {
    fail = invalidWidth("범위 크기 오류/오버플로: " + d.original,
                        d.original);
    return false;
  }
  if (part.product > INT_MAX / sz) {
    fail = invalidWidth("폭 계산 오버플로: " + d.original, d.original);
    return false;
  }
  part.product *= sz;
  part.sizes.push_back(sz);
  return true;
}
}  // namespace widthdetail
}  // namespace vpe
