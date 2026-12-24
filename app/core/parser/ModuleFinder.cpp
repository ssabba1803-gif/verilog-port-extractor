#include "ModuleFinder.h"
#include <cctype>

namespace vpe {
namespace {
bool identStart(char c) {
  unsigned char u = static_cast<unsigned char>(c);
  return std::isalpha(u) || c == '_';
}

bool identPart(char c) {
  unsigned char u = static_cast<unsigned char>(c);
  return std::isalnum(u) || c == '_' || c == '$';
}

int lineOf(const std::string& text, size_t pos) {
  int line = 1;
  for (size_t i = 0; i < pos && i < text.size(); ++i) {
    if (text[i] == '\n') { ++line; }
  }
  return line;
}

bool isSkipWord(const std::string& w) {
  return w == "automatic" || w == "static";
}
}  // namespace

std::vector<ModuleDecl> findModuleDeclarations(
    const std::string& sanitizedText) {
  std::vector<ModuleDecl> out;
  size_t i = 0;
  const std::string& text = sanitizedText;
  while (i < text.size()) {
    if (!identStart(text[i])) { ++i; continue; }
    size_t kwStart = i;
    while (i < text.size() && identPart(text[i])) { ++i; }
    std::string word = text.substr(kwStart, i - kwStart);
    if (word != "module" && word != "macromodule") { continue; }
    size_t j = i;
    while (j < text.size() && !identStart(text[j])) { ++j; }
    size_t nameStart = j;
    while (j < text.size() && identPart(text[j])) { ++j; }
    std::string name = text.substr(nameStart, j - nameStart);
    if (name.empty() || isSkipWord(name)) {
      // `module automatic foo` 형태: 이름을 다시 읽는다.
      size_t k = j;
      while (k < text.size() && !identStart(text[k])) { ++k; }
      size_t ns = k;
      while (k < text.size() && identPart(text[k])) { ++k; }
      name = text.substr(ns, k - ns);
      j = k;
    }
    if (name.empty() || isSkipWord(name)) { i = j; continue; }
    out.push_back({name, lineOf(text, kwStart)});
    i = j;
  }
  return out;
}
}  // namespace vpe
