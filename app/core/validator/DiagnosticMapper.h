#pragma once
#include <string>
#include "../parser/Frontend.h"
#include "../types/Diagnostic.h"

namespace vpe {
Diagnostic mapSlangDiagnostic(const RawDiagnostic& raw);
Diagnostic makeDiag(Severity severity, const std::string& stage,
                    const std::string& file, int line, int column,
                    const std::string& message, const std::string& hint);
}  // namespace vpe
