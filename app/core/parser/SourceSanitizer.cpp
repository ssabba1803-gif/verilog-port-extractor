#include "SourceSanitizer.h"

namespace vpe {
namespace {
void blankLineComment(const std::string& src, std::string& out,
                      size_t& i) {
  while (i < src.size() && src[i] != '\n') { out[i] = ' '; ++i; }
}

void blankBlockComment(const std::string& src, std::string& out,
                       size_t& i) {
  while (i < src.size()) {
    if (src.compare(i, 2, "*/") == 0) {
      out[i] = ' ';
      out[i + 1] = ' ';
      i += 2;
      return;
    }
    if (src[i] != '\n') { out[i] = ' '; }
    ++i;
  }
}

void blankString(const std::string& src, std::string& out, size_t& i) {
  bool escape = false;
  out[i] = ' ';
  ++i;
  while (i < src.size()) {
    char c = src[i];
    if (c != '\n') { out[i] = ' '; }
    ++i;
    if (escape) { escape = false; continue; }
    if (c == '\\') { escape = true; continue; }
    if (c == '"') { return; }
  }
}
}  // namespace

std::string sanitizeSource(const std::string& text) {
  std::string out = text;
  size_t i = 0;
  while (i < text.size()) {
    if (text.compare(i, 2, "//") == 0) {
      blankLineComment(text, out, i);
      continue;
    }
    if (text.compare(i, 2, "/*") == 0) {
      blankBlockComment(text, out, i);
      continue;
    }
    if (text[i] == '"') {
      blankString(text, out, i);
      continue;
    }
    ++i;
  }
  return out;
}
}  // namespace vpe
