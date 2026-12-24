#include <algorithm>
#include <cctype>
#include <string>
#include <vector>
#include "VerilogPreflight.h"

namespace vpe {
namespace {
std::string lowerText(std::string s) {
  for (char& c : s) {
    c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
  }
  return s;
}

bool isSvKeyword(const std::string& w) {
  static const std::vector<std::string> words = {
      "logic", "bit", "byte", "shortint", "longint", "int", "shortreal",
      "chandle", "string", "interface", "endinterface", "modport",
      "typedef", "struct", "union", "enum", "class", "endclass",
      "package", "endpackage", "import", "export", "program", "endprogram",
      "clocking", "endclocking", "property", "endproperty", "sequence",
      "endsequence", "always_ff", "always_comb", "always_latch", "rand",
      "randc", "constraint", "void", "ref", "var", "const", "packed",
      "tagged", "virtual", "pure", "extern", "foreach", "inside", "unique",
      "priority", "final", "do", "return", "break", "continue", "assert",
      "assume", "cover", "covergroup", "coverpoint", "randcase",
      "randsequence", "checker", "endchecker"};
  return std::find(words.begin(), words.end(), w) != words.end();
}
size_t handleDirective(const std::string& clean, size_t i,
                       std::vector<VerilogIssue>& out) {
  size_t j = i + 1;
  const size_t st = j;
  while (j < clean.size() && verilogIdentPart(clean[j])) { ++j; }
  const std::string dir = clean.substr(st, j - st);
  if (dir == "include") {
    addIssueAt(clean, i,
        "`include 지시문은 지원하지 않습니다 — 단일 파일만 분석합니다",
        out);
  }
  return j;
}
}  // namespace

void scanIncludeAndKeywords(const std::string& clean,
                            std::vector<VerilogIssue>& out) {
  size_t i = 0;
  while (i < clean.size()) {
    const char c = clean[i];
    if (c == '`') {
      i = handleDirective(clean, i, out);
      continue;
    }
    if (!verilogIdentStart(c)) { ++i; continue; }
    const size_t st = i;
    while (i < clean.size() && verilogIdentPart(clean[i])) { ++i; }
    const std::string w = clean.substr(st, i - st);
    if (isSvKeyword(lowerText(w))) {
      addIssueAt(clean, st,
          "SystemVerilog 전용 키워드 '" + w +
              "' 는 지원하지 않습니다 (Verilog-2005만 지원)",
          out);
    }
  }
}
}  // namespace vpe
