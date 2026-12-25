#include <algorithm>
#include <vector>
#include "CommentMatcher.h"
#include "RangeParser.h"

namespace vpe {
namespace {
bool startsWith(const std::string& s, const char* p) {
  return s.rfind(p, 0) == 0;
}

bool endsWith(const std::string& s, const char* p) {
  std::string tail(p);
  if (s.size() < tail.size()) { return false; }
  return s.compare(s.size() - tail.size(), tail.size(), tail) == 0;
}

std::string joinParts(const std::vector<std::string>& parts) {
  std::string out;
  for (const std::string& p : parts) {
    if (p.empty()) { continue; }
    if (!out.empty()) { out += " "; }
    out += p;
  }
  return out;
}

std::string stripBlockMarkers(const std::string& line) {
  std::string inner = line.substr(2);
  if (!endsWith(inner, "*/")) { return inner; }
  return inner.substr(0, inner.size() - 2);
}

std::string blockAbove(const std::string& text, int lastLine) {
  std::vector<std::string> parts;
  int n = lastLine;
  while (n >= 1) {
    std::string t = trimText(lineAt(text, n));
    if (startsWith(t, "/*")) {
      parts.push_back(normalizeComment(stripBlockMarkers(t)));
      break;
    }
    if (endsWith(t, "*/")) {
      // 코드에 붙은 /* note */ 는 note만 취하고 그 줄에서 멈춘다.
      const size_t open = t.rfind("/*");
      const bool sameLine =
          open != std::string::npos && open + 2 <= t.size() - 2;
      const size_t from = sameLine ? open + 2 : 0;
      parts.push_back(normalizeComment(t.substr(from, t.size() - 2 - from)));
      n = sameLine ? 0 : n - 1;
      continue;
    }
    parts.push_back(normalizeComment(t));
    --n;
  }
  std::reverse(parts.begin(), parts.end());
  return joinParts(parts);
}
}  // namespace

std::string leadingComment(const std::string& text, int lineNumber) {
  int n = lineNumber - 1;
  std::vector<std::string> parts;
  while (n >= 1) {
    std::string t = trimText(lineAt(text, n));
    if (!startsWith(t, "//")) { break; }
    parts.push_back(normalizeComment(t.substr(2)));
    --n;
  }
  if (!parts.empty()) {
    std::reverse(parts.begin(), parts.end());
    return joinParts(parts);
  }
  std::string prev = trimText(lineAt(text, lineNumber - 1));
  if (endsWith(prev, "*/")) { return blockAbove(text, lineNumber - 1); }
  return "";
}

std::string commentForLine(const std::string& text, int lineNumber) {
  if (text.empty()) { return ""; }
  std::string t = trailingComment(text, lineNumber);
  if (!t.empty()) { return t; }
  return leadingComment(text, lineNumber);
}
}  // namespace vpe
