#include "WidthInternal.h"
#include <string>

namespace vpe {
namespace widthdetail {
namespace {
std::string displayText(const std::string& expr) {
  return expr.empty() ? "unknown" : expr;
}
}  // namespace

WidthResult makeResolved(long long value, const std::string& detail,
                         const std::string& original) {
  WidthResult r;
  r.state = WidthState::Resolved;
  r.value = value;
  r.detail = detail;
  r.original = original;
  r.widthText = std::to_string(value);
  return r;
}

WidthResult unresolvedWidth(const std::string& why,
                            const std::string& expr) {
  WidthResult r;
  r.state = WidthState::Unresolved;
  r.reason = why;
  r.original = expr;
  r.widthText = displayText(expr);
  return r;
}

WidthResult invalidWidth(const std::string& why, const std::string& expr) {
  WidthResult r = unresolvedWidth(why, expr);
  r.state = WidthState::Invalid;
  r.widthText = expr.empty() ? "unknown" : expr;
  return r;
}

WidthResult unsupportedWidth(const std::string& why,
                             const std::string& expr) {
  WidthResult r = unresolvedWidth(why, expr);
  r.state = WidthState::Unsupported;
  r.widthText = expr.empty() ? "unknown" : expr;
  return r;
}

bool isBuiltinScalar(const std::string& t) {
  static const char* names[] = {
      "", "wire", "reg", "tri", "tri0", "tri1", "wand", "wor", "triand",
      "trior", "supply0", "supply1", "uwire", "signed", "unsigned"};
  for (const char* n : names) { if (t == n) { return true; } }
  return false;
}

WidthResult interfaceResult(const RawPort& p) {
  WidthResult r = unsupportedWidth(
      "interface 포트: 폭을 숫자로 확정할 수 없음", "");
  r.detail = "방향 interface, " + p.interfaceName;
  return r;
}

WidthResult scalarOrType(const RawPort& p) {
  if (p.dataType == "integer") {
    return makeResolved(32, p.dataType, "");
  }
  if (p.dataType == "real" || p.dataType == "realtime") {
    return makeResolved(64, p.dataType, "");
  }
  const bool customType = !p.dataType.empty() &&
                          !isBuiltinScalar(p.dataType);
  const bool slangOk = p.slangWidth > 0;
  if (customType && slangOk) {
    return makeResolved(p.slangWidth, "타입 폭: " + p.dataType, "");
  }
  if (customType) {
    return unresolvedWidth("타입 폭 미정: " + p.dataType, "");
  }
  if (p.slangWidth > 0) {
    return makeResolved(p.slangWidth, "스칼라(범위 없음)", "");
  }
  return makeResolved(1, "스칼라(범위 없음)", "");
}
}  // namespace widthdetail
}  // namespace vpe
