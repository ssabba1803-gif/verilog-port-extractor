#include "DiagnosticMapper.h"
#include <cctype>
#include "DiagnosticTable.h"

namespace vpe {
namespace {
std::string lowerText(std::string s) {
  for (char& c : s) {
    c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
  }
  return s;
}
}  // namespace

Diagnostic mapSlangDiagnostic(const RawDiagnostic& raw) {
  Diagnostic d;
  d.code = raw.code;
  d.stage = "파싱";
  d.file = raw.file;
  d.line = raw.line;
  d.column = raw.column;
  d.message = raw.message;
  std::string hay = lowerText(raw.code + " " + raw.message);
  for (const DiagnosticRule& rule : diagnosticTable()) {
    if (hay.find(rule.keyword) == std::string::npos) { continue; }
    d.severity = rule.severity;
    d.fixHint = rule.fixHint;
    return d;
  }
  d.severity = raw.isWarning ? Severity::Warning : Severity::Error;
  d.fixHint = "slang 진단 원문을 확인하세요";
  return d;
}

Diagnostic makeDiag(Severity severity, const std::string& stage,
                    const std::string& file, int line, int column,
                    const std::string& message, const std::string& hint) {
  Diagnostic d;
  d.severity = severity;
  d.stage = stage;
  d.file = file;
  d.line = line;
  d.column = column;
  d.message = message;
  d.fixHint = hint;
  return d;
}
}  // namespace vpe
