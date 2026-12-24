#include "ModuleFinder.h"
#include <string>
#include <vector>

namespace vpe {
namespace {
int totalLines(const std::string& text) {
  int lines = 1;
  for (char c : text) {
    if (c == '\n') { ++lines; }
  }
  return lines;
}
}  // namespace

std::vector<ModuleRange> findModuleRanges(
    const std::string& sanitizedText) {
  std::vector<ModuleDecl> decls = findModuleDeclarations(sanitizedText);
  std::vector<ModuleRange> out;
  const int last = totalLines(sanitizedText);
  for (size_t i = 0; i < decls.size(); ++i) {
    ModuleRange r;
    r.name = decls[i].name;
    r.startLine = decls[i].line;
    r.endLine = (i + 1 < decls.size()) ? decls[i + 1].line - 1 : last;
    out.push_back(r);
  }
  return out;
}
}  // namespace vpe
