#pragma once
#include <string>
#include <vector>

namespace vpe {
struct ModuleDecl {
  std::string name;
  int line = 0;
};

std::vector<ModuleDecl> findModuleDeclarations(
    const std::string& sanitizedText);
}  // namespace vpe
