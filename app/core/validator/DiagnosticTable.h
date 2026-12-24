#pragma once
#include <vector>
#include "../types/Diagnostic.h"

namespace vpe {
struct DiagnosticRule {
  const char* keyword;
  Severity severity;
  const char* fixHint;
};

const std::vector<DiagnosticRule>& diagnosticTable();
}  // namespace vpe
