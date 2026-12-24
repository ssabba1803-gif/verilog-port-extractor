#pragma once
#include <string>
#include <vector>

namespace vpe {
struct ModuleDecl {
  std::string name;
  int line = 0;
};

struct ModuleRange {
  std::string name;
  int startLine = 0;
  int endLine = 0;
};

std::vector<ModuleDecl> findModuleDeclarations(
    const std::string& sanitizedText);
std::vector<ModuleRange> findModuleRanges(
    const std::string& sanitizedText);
}  // namespace vpe
