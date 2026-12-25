#include "SlangCollectInternal.h"

#ifdef VPE_HAS_SLANG
#include <climits>
#include <string>

namespace vpe {
namespace slangdetail {
namespace {
using namespace slang;

std::string baseName(const std::string& typeText) {
  size_t cut = typeText.find_first_of("[ ");
  if (cut == std::string::npos) { return typeText; }
  return typeText.substr(0, cut);
}
}  // namespace

void fillPort(const slang::ast::PortSymbol& p,
              const slang::SourceManager& sm, RawPort& out) {
  using namespace slang;
  out.name = std::string(p.name);
  out.direction = dirText(p.direction);
  out.sourceLine = static_cast<int>(sm.getLineNumber(p.location));
  out.sourceColumn = static_cast<int>(sm.getColumnNumber(p.location));
  const ast::Type& t = p.getType();
  out.typeText = t.toString();
  out.dataType = baseName(out.typeText);
  out.declaration = out.direction + " " + out.typeText + " " + out.name;
  // slang v9.0 Type::getBitWidth()는 optional이 아닌 bitwidth_t 값을 돌려준다.
  const auto width = t.getBitWidth();
  const bool fits = width > 0 && width <= static_cast<bitwidth_t>(INT_MAX);
  out.slangWidth = fits ? static_cast<int>(width) : -1;
  fillSourceRanges(p, sm, out);
}
}  // namespace slangdetail
}  // namespace vpe
#endif
