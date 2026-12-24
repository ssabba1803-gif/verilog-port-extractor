#include <cctype>
#include <string>
#include <vector>
#include "VerilogPreflight.h"

namespace vpe {
void scanArrayPorts(const std::string& clean, std::vector<VerilogIssue>& out);

void scanSvPortSyntax(const std::string& clean,
                      std::vector<VerilogIssue>& out) {
  for (size_t i = 0; i < clean.size(); ++i) {
    if (clean[i] != ']') { continue; }
    size_t j = i + 1;
    while (j < clean.size() &&
           std::isspace(static_cast<unsigned char>(clean[j]))) {
      ++j;
    }
    if (j < clean.size() && clean[j] == '[') {
      addIssueAt(clean, j,
          "다차원 packed 범위([..][..])는 SystemVerilog 전용입니다", out);
    }
  }
  scanArrayPorts(clean, out);
}
}  // namespace vpe
