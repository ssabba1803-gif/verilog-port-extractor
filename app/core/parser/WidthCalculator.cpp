#include "WidthCalculator.h"
#include <map>
#include <optional>
#include <string>
#include <cstdlib>
#include <optional>
#include "ExpressionEval.h"
#include "RangeParser.h"
#include "WidthDetail.h"
#include "WidthInternal.h"

namespace vpe {
namespace {
using Vars = std::map<std::string, long long>;

Vars mergeVars(const Vars& defines, const Vars& params) {
  Vars v = defines;
  for (const auto& kv : params) { v[kv.first] = kv.second; }
  return v;
}

std::optional<long long> dimSize(const RangeDim& d, const Vars& vars) {
  auto msb = evalExpr(d.msb, vars);
  if (!msb.has_value()) { return std::nullopt; }
  if (!d.hasColon) { return *msb; }
  auto lsb = evalExpr(d.lsb, vars);
  if (!lsb.has_value()) { return std::nullopt; }
  return std::llabs(*msb - *lsb) + 1;
}

bool evalDims(const std::vector<RangeDim>& in, const Vars& vars,
              std::vector<long long>& out, std::string& bad) {
  for (const RangeDim& d : in) {
    auto sz = dimSize(d, vars);
    if (!sz.has_value()) {
      bad = d.msb + (d.hasColon ? ":" + d.lsb : "");
      return false;
    }
    out.push_back(*sz);
  }
  return true;
}
}  // namespace

WidthResult computeWidth(const RawPort& port, const Vars& params,
                         const Vars& defineInts) {
  // 1) interface 는 폭을 정할 수 없다.
  if (port.isInterface) {
    WidthResult r = widthdetail::unknownResult("interface 포트");
    r.detail = "방향 interface, " + port.interfaceName;
    return r;
  }
  // 2) 범위·배열이 없으면 스칼라/타입 폭으로 판정한다.
  auto dims = parseRangeDims(port.rangeText);
  auto arr = parseRangeDims(port.arrayText);
  if (dims.empty() && arr.empty()) {
    return widthdetail::scalarOrType(port);
  }
  // 3) 각 차원 크기를 계산해 곱한다.
  Vars vars = mergeVars(defineInts, params);
  std::vector<long long> dimSizes;
  std::vector<long long> arrSizes;
  std::string bad;
  bool okDims = evalDims(dims, vars, dimSizes, bad);
  bool okArr = evalDims(arr, vars, arrSizes, bad);
  if (!okDims || !okArr) {
    return widthdetail::fromSlang(port, "범위식 평가 실패: " + bad);
  }
  long long total = 1;
  for (long long s : dimSizes) { total *= s; }
  for (long long s : arrSizes) { total *= s; }
  WidthResult r;
  r.parsed = true;
  r.value = total;
  r.known = total > 0;
  r.detail = describeWidth(dimSizes, arrSizes);
  if (total <= 0) { r.unknownReason = "계산된 폭이 0 이하"; }
  return r;
}
}  // namespace vpe
