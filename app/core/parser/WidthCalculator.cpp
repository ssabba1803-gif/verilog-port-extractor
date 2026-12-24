#include "WidthCalculator.h"
#include <map>
#include <string>
#include "RangeParser.h"
#include "WidthInternal.h"

namespace vpe {
WidthResult computeWidth(const RawPort& port,
                         const std::map<std::string, long long>& params,
                         const std::map<std::string, long long>& defineInts) {
  // 1) interface 포트는 폭을 숫자로 확정하지 않는다.
  if (port.isInterface) { return widthdetail::interfaceResult(port); }
  // 2) 범위·배열 구문을 먼저 검증한다(원본 표현 보존).
  const RangeParseResult rr = parseRange(port.rangeText);
  const RangeParseResult ar = parseRange(port.arrayText);
  const std::string orig = widthdetail::combineOriginal(rr, ar);
  if (rr.state == WidthState::Invalid) {
    return widthdetail::invalidWidth("범위식 오류: " + rr.error, orig);
  }
  if (ar.state == WidthState::Invalid) {
    return widthdetail::invalidWidth("배열 범위식 오류: " + ar.error, orig);
  }
  if (rr.state == WidthState::Unsupported) {
    return widthdetail::unsupportedWidth(rr.error, orig);
  }
  if (ar.state == WidthState::Unsupported) {
    return widthdetail::unsupportedWidth(ar.error, orig);
  }
  // 3) 범위·배열이 없으면 스칼라/타입 폭으로 판정한다.
  if (rr.dims.empty() && ar.dims.empty()) {
    return widthdetail::scalarOrType(port);
  }
  // 4) 각 차원 식을 평가한다. 실패해도 숫자를 추측하지 않는다.
  std::map<std::string, long long> vars = defineInts;
  for (const auto& kv : params) { vars[kv.first] = kv.second; }
  return widthdetail::evalRangeDims(rr, ar, vars);
}
}  // namespace vpe
