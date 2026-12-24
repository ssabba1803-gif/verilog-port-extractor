#pragma once
#include <map>
#include <string>
#include "../types/ModuleInfo.h"
#include "../types/RawModule.h"

namespace vpe {
ModuleInfo extractModulePorts(const RawModule& raw,
    const std::string& sourceText,
    const std::map<std::string, long long>& parameterOverrides,
    const std::map<std::string, long long>& defineInts,
    const std::string& selectionReason);
}  // namespace vpe
