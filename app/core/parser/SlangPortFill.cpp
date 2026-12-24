#include "SlangCollectInternal.h"

#ifdef VPE_HAS_SLANG
#include <fstream>
#include <string>
#include <string_view>
#include <vector>

namespace vpe {
namespace slangdetail {
namespace {
using namespace slang;

std::vector<std::string> readLines(const std::string& path) {
  std::vector<std::string> lines;
  std::ifstream in(path);
  std::string line;
  while (std::getline(in, line)) { lines.push_back(line); }
  return lines;
}

std::string baseName(const std::string& typeText) {
  size_t cut = typeText.find_first_of("[ ");
  if (cut == std::string::npos) { return typeText; }
  return typeText.substr(0, cut);
}

std::string bracketsBetween(const std::string& line, size_t a, size_t b) {
  std::string out;
  size_t i = a;
  while (i < b) {
    size_t lb = line.find('[', i);
    if (lb == std::string::npos || lb >= b) { break; }
    size_t rb = line.find(']', lb);
    if (rb == std::string::npos || rb >= b) { break; }
    out += line.substr(lb, rb - lb + 1);
    i = rb + 1;
  }
  return out;
}

size_t declKeywordStart(const std::string& line, size_t before) {
  size_t bestStart = 0;
  size_t bestEnd = 0;
  for (std::string_view kw : {"input", "output", "inout", "ref"}) {
    const size_t p = line.rfind(kw.data(), before, kw.size());
    if (p == std::string::npos || p + kw.size() > before) { continue; }
    const size_t end = p + kw.size();
    if (end > bestEnd) { bestEnd = end; bestStart = p; }
  }
  return bestStart;
}

void sourceRanges(const SourceManager& sm, const ast::PortSymbol& p,
                  RawPort& out) {
  std::string file(sm.getFileName(p.location));
  int lineNo = static_cast<int>(sm.getLineNumber(p.location));
  if (file.empty() || lineNo <= 0) { return; }
  std::vector<std::string> lines = readLines(file);
  if (static_cast<size_t>(lineNo) > lines.size()) { return; }
  const std::string& line = lines[lineNo - 1];
  size_t namePos = line.find(out.name);
  if (namePos == std::string::npos) { return; }
  size_t begin = declKeywordStart(line, namePos);
  out.rangeText = bracketsBetween(line, begin, namePos);
  size_t after = namePos + out.name.size();
  size_t stop = line.find_first_of(",;)", after);
  if (stop == std::string::npos) { stop = line.size(); }
  out.arrayText = bracketsBetween(line, after, stop);
}
}  // namespace

void fillPort(const ast::PortSymbol& p, const SourceManager& sm,
              RawPort& out) {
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
  sourceRanges(sm, p, out);
}
}  // namespace slangdetail
}  // namespace vpe
#endif
