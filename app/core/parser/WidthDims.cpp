#include <climits>
#include <map>
#include <string>
#include "WidthDetail.h"
#include "WidthDimEval.h"
#include "WidthInternal.h"

namespace vpe {
namespace widthdetail {
namespace {
std::string joinedSymbols(const std::vector<std::string>& packed,
                          const std::vector<std::string>& arr,
                          long long product) {
  std::string out;
  for (const std::string& s : packed) {
    if (!out.empty()) { out += "*"; }
    out += s;
  }
  for (const std::string& s : arr) {
    if (!out.empty()) { out += "*"; }
    out += s;
  }
  if (product != 1) { out += "*" + std::to_string(product); }
  return out;
}
}  // namespace

std::string combineOriginal(const RangeParseResult& rr,
                            const RangeParseResult& ar) {
  if (rr.original.empty()) { return ar.original; }
  if (ar.original.empty()) { return rr.original; }
  return rr.original + " " + ar.original;
}

WidthResult evalRangeDims(const RangeParseResult& rr,
    const RangeParseResult& ar,
    const std::map<std::string, long long>& vars) {
  const std::string orig = combineOriginal(rr, ar);
  Part packed;
  Part arr;
  WidthResult fail;
  for (const RangeDim& d : rr.dims) {
    if (!addOneDim(packed, d, vars, fail)) { return fail; }
  }
  for (const RangeDim& d : ar.dims) {
    if (!addOneDim(arr, d, vars, fail)) { return fail; }
  }
  if (arr.product > 0 && packed.product > INT_MAX / arr.product) {
    return invalidWidth("폭 계산 오버플로", orig);
  }
  const long long product = packed.product * arr.product;
  if (!packed.symbols.empty() || !arr.symbols.empty()) {
    const std::string why = !packed.reason.empty() ? packed.reason
                                                   : arr.reason;
    const std::string expr = joinedSymbols(packed.symbols, arr.symbols,
                                           product);
    WidthResult r = unresolvedWidth("폭 미확정: " + why, expr);
    r.original = orig;
    r.detail = "기호 폭";
    return r;
  }
  if (product <= 0) { return invalidWidth("계산된 폭이 0 이하", orig); }
  return makeResolved(product, describeWidth(packed.sizes, arr.sizes),
                      orig);
}
}  // namespace widthdetail
}  // namespace vpe
