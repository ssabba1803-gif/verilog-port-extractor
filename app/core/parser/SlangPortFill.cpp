#include "SlangCollectInternal.h"

#ifdef VPE_HAS_SLANG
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

void fillPort(const ast::PortSymbol& p, const SourceManager& sm, RawPort& out) {
  out.name = std::string(p.name);
  out.direction = dirText(p.direction);
  out.sourceLine = static_cast<int>(sm.getLineNumber(p.location));
  out.sourceColumn = static_cast<int>(sm.getColumnNumber(p.location));
  const ast::Type& t = p.getType();
  out.typeText = t.toString();
  out.dataType = baseName(out.typeText);
  out.declaration = out.typeText + " " + out.name;
  auto width = t.getBitWidth();
  out.slangWidth = width ? static_cast<int>(*width) : -1;
  fillSourceRanges(p, sm, out);
}
}  // namespace slangdetail
}  // namespace vpe
#endif
