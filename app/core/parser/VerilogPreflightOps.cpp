#include <cctype>
#include <string>
#include <vector>
#include "VerilogPreflight.h"

namespace vpe {
namespace {
bool startsWithAt(const std::string& s, size_t i, const char* p) {
  return s.compare(i, std::char_traits<char>::length(p), p) == 0;
}

const char* matchSvOperator(const std::string& s, size_t i) {
  static const char* three[] = {"<<<=", ">>>=", "<<=", ">>="};
  static const char* two[] = {"::", "'{", "++", "--", "+=", "-=", "*=",
      "/=", "%=", "&=", "|=", "^="};
  for (const char* op : three) {
    if (startsWithAt(s, i, op)) { return op; }
  }
  for (const char* op : two) {
    if (!startsWithAt(s, i, op)) { continue; }
    // 일반 시프트(<<, >>)는 Verilog-2001 연산자이므로 대입형만 막는다.
    return op;
  }
  return nullptr;
}

bool isUnsizedSvLiteral(const std::string& s, size_t i) {
  if (s[i] != '\'') { return false; }
  if (i + 1 >= s.size()) { return false; }
  const char n = s[i + 1];
  if (n != '0' && n != '1' && n != 'x' && n != 'X' && n != 'z' && n != 'Z') {
    return false;
  }
  if (i + 2 < s.size() && verilogIdentPart(s[i + 2])) { return false; }
  return true;
}
}  // namespace

void scanSvOperators(const std::string& clean,
                     std::vector<VerilogIssue>& out) {
  size_t i = 0;
  while (i < clean.size()) {
    if (clean[i] == '\'' && isUnsizedSvLiteral(clean, i)) {
      addIssueAt(clean, i,
          "SystemVerilog 전용 리터럴('0/'1 등)는 지원하지 않습니다", out);
      ++i;
      continue;
    }
    const char* op = matchSvOperator(clean, i);
    if (op == nullptr) { ++i; continue; }
    addIssueAt(clean, i,
        "SystemVerilog 전용 연산자 '" + std::string(op) +
            "' 는 지원하지 않습니다",
        out);
    i += std::char_traits<char>::length(op);
  }
}
}  // namespace vpe
