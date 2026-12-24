#include "CommentMatcher.h"
#include <vector>
#include "RangeParser.h"

namespace vpe {
size_t findLineCommentColumn(const std::string& line) {
  bool inString = false;
  size_t i = 0;
  while (i < line.size()) {
    char c = line[i];
    if (inString && c == '\\') { i += 2; continue; }
    if (inString && c == '"') { inString = false; ++i; continue; }
    if (!inString && c == '"') { inString = true; ++i; continue; }
    bool slash = !inString && c == '/' && i + 1 < line.size() &&
                 line[i + 1] == '/';
    if (slash) { return i; }
    ++i;
  }
  return std::string::npos;
}
std::string normalizeComment(const std::string& s) {
  std::string t = trimText(s);
  std::string out;
  bool prevSpace = false;
  for (char c : t) {
    bool sp = c == '\t' || c == '\r';
    if (sp) { c = ' '; }
    if (c == ' ' && prevSpace) { continue; }
    prevSpace = c == ' ';
    out.push_back(c);
  }
  return out;
}
std::string sliceLine(const std::string& text, size_t start, size_t nl) {
  if (nl == std::string::npos) { return text.substr(start); }
  return text.substr(start, nl - start);
}
std::vector<size_t> makeLineStarts(const std::string& text) {
  std::vector<size_t> starts{0};
  for (size_t i = 0; i < text.size(); ++i) {
    if (text[i] == '\n') { starts.push_back(i + 1); }
  }
  return starts;
}
std::string lineAt(const std::string& text, int lineNumber) {
  if (lineNumber <= 0) { return ""; }
  static thread_local const std::string* indexed = nullptr;
  static thread_local size_t indexedSize = 0;
  static thread_local std::vector<size_t> starts;
  bool changed = indexed != &text || indexedSize != text.size();
  if (changed) {
    starts = makeLineStarts(text);
    indexed = &text;
    indexedSize = text.size();
  }
  size_t number = static_cast<size_t>(lineNumber - 1);
  if (number >= starts.size()) { return ""; }
  size_t nl = text.find('\n', starts[number]);
  return sliceLine(text, starts[number], nl);
}
std::string trailingComment(const std::string& text, int lineNumber) {
  std::string line = lineAt(text, lineNumber);
  size_t col = findLineCommentColumn(line);
  if (col == std::string::npos) { return ""; }
  return normalizeComment(line.substr(col + 2));
}
}  // namespace vpe
