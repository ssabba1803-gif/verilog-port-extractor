#include "VerilogPreflight.h"
#include <cctype>
#include "SourceSanitizer.h"

namespace vpe {
bool verilogIdentStart(char c) {
  const unsigned char u = static_cast<unsigned char>(c);
  return std::isalpha(u) || c == '_' || c == '$';
}

bool verilogIdentPart(char c) {
  const unsigned char u = static_cast<unsigned char>(c);
  return std::isalnum(u) || c == '_' || c == '$';
}

void addIssueAt(const std::string& clean, size_t pos,
                const std::string& message,
                std::vector<VerilogIssue>& out) {
  VerilogIssue issue;
  issue.line = 1;
  issue.column = 1;
  for (size_t i = 0; i < pos && i < clean.size(); ++i) {
    if (clean[i] == '\n') {
      ++issue.line;
      issue.column = 1;
    } else {
      ++issue.column;
    }
  }
  issue.message = message;
  out.push_back(issue);
}

std::vector<VerilogIssue> checkVerilogSource(const std::string& text) {
  const std::string clean = sanitizeSource(text);
  std::vector<VerilogIssue> out;
  scanIncludeAndKeywords(clean, out);
  scanSvOperators(clean, out);
  scanSvPortSyntax(clean, out);
  return out;
}
}  // namespace vpe
