#pragma once
#include <string>
#include <vector>
#include "../types/Diagnostic.h"
#include "../types/ModuleInfo.h"
#include "../types/RawModule.h"

namespace vpe {
std::vector<Diagnostic> validateModules(
    const std::vector<ModuleInfo>& modules);
void validateSourceText(const std::string& file, const std::string& text,
                        std::vector<Diagnostic>& diags);
}  // namespace vpe
