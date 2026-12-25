#include "SlangCollectInternal.h"
#include "SlangPortSourceInternal.h"
#include "SourceSnapshot.h"
#ifdef VPE_HAS_SLANG
namespace vpe {
namespace slangdetail {
void fillSourceRanges(const ast::PortSymbol& p, const SourceManager& sm,
                      RawPort& out) {
  std::string file(sm.getFileName(p.location));
  int lineNo = static_cast<int>(sm.getLineNumber(p.location));
  if (file.empty() || lineNo <= 0) { return; }
  auto snapshot = sourceSnapshotFor(file);
  if (!snapshot || static_cast<size_t>(lineNo) > snapshot->lines.size()) {
    return;
  }
  size_t local = srcscan::exactName(snapshot->lines[lineNo - 1], out.name,
      static_cast<size_t>(sm.getColumnNumber(p.location)));
  if (local == std::string::npos) { return; }
  const std::string& text = snapshot->text;
  size_t lineStart = snapshot->starts[lineNo - 1];
  auto namePos = lineStart + local;
  auto begin = srcscan::lastDeclKeyword(snapshot->clean, namePos);
  if (begin == std::string::npos) { return; }
  out.rangeText = srcscan::bracketsBetween(text, begin, namePos);
  size_t stop = text.find_first_of(",;)", namePos + out.name.size());
  if (stop == std::string::npos) { stop = text.size(); }
  out.arrayText = srcscan::bracketsBetween(text, namePos + out.name.size(),
                                           stop);
}
}  // namespace slangdetail
}  // namespace vpe
#endif
