#include "SlangCollectInternal.h"
#include "SourceSnapshot.h"
#include "SourceKeyword.h"
#ifdef VPE_HAS_SLANG
#include <cctype>
#include <cstring>
#include <vector>
namespace vpe {
namespace slangdetail {
namespace {
using namespace slang;
bool ident(char c) {
  return std::isalnum(static_cast<unsigned char>(c)) || c == '_' || c == '$';
}
std::string bracketsBetween(const std::string& text, size_t a, size_t b) {
  std::string out;
  for (size_t i = a; i < b;) {
    size_t lb = text.find('[', i);
    if (lb == std::string::npos || lb >= b) { break; }
    size_t rb = text.find(']', lb);
    if (rb == std::string::npos || rb >= b) { break; }
    out += text.substr(lb, rb - lb + 1);
    i = rb + 1;
  }
  return out;
}
size_t exactName(const std::string& line, const std::string& name,
                 size_t column) {
  bool atColumn = column > 0 && column - 1 + name.size() <= line.size();
  if (atColumn && line.compare(column - 1, name.size(), name) == 0 &&
      (column == 1 || !ident(line[column - 2])) &&
      (column - 1 + name.size() == line.size() ||
       !ident(line[column - 1 + name.size()]))) {
    return column - 1;
  }
  size_t p = line.find(name);
  while (p != std::string::npos &&
         ((p > 0 && ident(line[p - 1])) ||
          (p + name.size() < line.size() && ident(line[p + name.size()])))) {
    p = line.find(name, p + 1);
  }
  return p;
}
size_t lastDeclKeyword(const std::string& text, size_t before) {
  const size_t none = std::string::npos;
  size_t best = none;
  for (const char* kw : {"input", "output", "inout", "ref"}) {
    size_t p = text.rfind(kw, before);
    while (p != std::string::npos &&
           (isSuppressedKeyword(text, p) ||
            (p > 0 && ident(text[p - 1])) ||
            (p + std::strlen(kw) < text.size() &&
             ident(text[p + std::strlen(kw)])))) {
      p = p == 0 ? std::string::npos : text.rfind(kw, p - 1);
    }
    best = p != none && (best == none || p > best) ? p : best;
  }
  return best;
}
}  // namespace
void fillSourceRanges(const ast::PortSymbol& p, const SourceManager& sm,
                      RawPort& out) {
  std::string file(sm.getFileName(p.location));
  int lineNo = static_cast<int>(sm.getLineNumber(p.location));
  if (file.empty() || lineNo <= 0) { return; }
  auto snapshot = sourceSnapshotFor(file);
  if (!snapshot || static_cast<size_t>(lineNo) > snapshot->lines.size()) {
    return;
  }
  size_t local = exactName(snapshot->lines[lineNo - 1], out.name,
      static_cast<size_t>(sm.getColumnNumber(p.location)));
  if (local == std::string::npos) { return; }
  const std::string& text = snapshot->text;
  size_t lineStart = snapshot->starts[lineNo - 1];
  auto namePos = lineStart + local; auto begin = lastDeclKeyword(text, namePos);
  if (begin == std::string::npos) { return; }
  out.rangeText = bracketsBetween(text, begin, namePos);
  size_t stop = text.find_first_of(",;)", namePos + out.name.size());
  if (stop == std::string::npos) { stop = text.size(); }
  out.arrayText = bracketsBetween(text, namePos + out.name.size(), stop);
}
}  // namespace slangdetail
}  // namespace vpe
#endif
