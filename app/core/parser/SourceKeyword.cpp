#include "SourceKeyword.h"
namespace vpe {
bool isSuppressedKeyword(const std::string& text, size_t position) {
  bool line = false;
  bool block = false;
  bool string = false;
  for (size_t i = 0; i < position && i < text.size(); ++i) {
    char c = text[i];
    char next = i + 1 < text.size() ? text[i + 1] : '\0';
    if (line) {
      line = c != '\n';
      continue;
    }
    if (block) {
      bool end = c == '*' && next == '/';
      block = !end;
      i += end;
      continue;
    }
    if (string) {
      bool escape = c == '\\';
      string = !(!escape && c == '"');
      i += escape;
      continue;
    }
    if (c == '/' && next == '/') { line = true; ++i; continue; }
    if (c == '/' && next == '*') { block = true; ++i; continue; }
    if (c == '"') { string = true; }
  }
  return line || block || string;
}
}  // namespace vpe
