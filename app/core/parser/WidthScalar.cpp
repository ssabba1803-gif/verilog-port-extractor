#include "WidthInternal.h"

namespace vpe {
namespace widthdetail {
WidthResult unknownResult(const std::string& why) {
  WidthResult r;
  r.unknownReason = why;
  return r;
}

WidthResult fromSlang(const RawPort& p, const std::string& why) {
  if (p.slangWidth <= 0) { return unknownResult(why); }
  WidthResult r;
  r.value = p.slangWidth;
  r.parsed = true;
  r.known = true;
  r.detail = "slang 계산 폭";
  return r;
}

bool isBuiltinScalar(const std::string& t) {
  static const char* names[] = {"", "wire", "reg", "logic", "tri", "var",
      "bit", "signed", "unsigned", "integer", "int", "byte", "shortint"};
  for (const char* n : names) { if (t == n) { return true; } }
  return false;
}

WidthResult scalarOrType(const RawPort& p) {
  if (p.slangWidth > 0) {
    WidthResult r;
    r.value = p.slangWidth;
    r.parsed = true;
    r.known = true;
    r.detail = p.dataType.empty() ? "스칼라(범위 없음)" : p.dataType;
    return r;
  }
  if (p.dataType == "integer" || p.dataType == "int") {
    WidthResult r;
    r.value = 32;
    r.parsed = true;
    r.known = true;
    r.detail = p.dataType;
    return r;
  }
  if (!isBuiltinScalar(p.dataType)) {
    return unknownResult("타입 폭 미정: " + p.dataType);
  }
  WidthResult r;
  r.value = 1;
  r.parsed = true;
  r.known = true;
  r.detail = "스칼라(범위 없음)";
  return r;
}
}  // namespace widthdetail
}  // namespace vpe
