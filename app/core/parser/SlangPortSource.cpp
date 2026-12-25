#include "SlangCollectInternal.h"
#include "SlangPortSourceInternal.h"
#include "SourceSnapshot.h"
#ifdef VPE_HAS_SLANG
namespace vpe {
namespace slangdetail {
void fillSourceRanges(const slang::ast::PortSymbol& p,
                      const slang::SourceManager& sm, RawPort& out) {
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
  // clean은 주석·문자열을 공백으로 가린 같은 길이 사본이다. 주석 안의 대괄호·쉼표를
  // 범위식으로 잘못 읽지 않도록 인덱스 계산을 모두 clean에서 한다.
  const std::string& clean = snapshot->clean;
  size_t lineStart = snapshot->starts[lineNo - 1];
  auto namePos = lineStart + local;
  auto begin = srcscan::lastDeclKeyword(clean, namePos);
  if (begin == std::string::npos) { return; }
  out.rangeText = srcscan::bracketsBetween(clean, begin, namePos);
  size_t stop = clean.find_first_of(",;)", namePos + out.name.size());
  if (stop == std::string::npos) { stop = clean.size(); }
  out.arrayText = srcscan::bracketsBetween(clean, namePos + out.name.size(),
                                           stop);
}
}  // namespace slangdetail
}  // namespace vpe
#endif
