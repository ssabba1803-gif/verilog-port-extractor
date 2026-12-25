#include <cctype>
#include <string>
#include <vector>
#include "VerilogKeywordRule.h"
#include "VerilogPreflight.h"

namespace vpe {
namespace {
std::vector<KwTok> lexKw(const std::string& s) {
  std::vector<KwTok> out;
  size_t i = 0;
  while (i < s.size()) {
    const char c = s[i];
    if (std::isspace(static_cast<unsigned char>(c))) { ++i; continue; }
    if (verilogIdentStart(c)) {
      const size_t st = i;
      while (i < s.size() && verilogIdentPart(s[i])) { ++i; }
      out.push_back({s.substr(st, i - st), true, st});
      continue;
    }
    out.push_back({std::string(1, c), false, i});
    ++i;
  }
  return out;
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
    if (clean[i] != '`') { ++i; continue; }
    i = handleDirective(clean, i, out);
  }
  const std::vector<KwTok> toks = lexKw(clean);
  for (size_t k = 0; k < toks.size(); ++k) {
    const KwTok& t = toks[k];
    if (!t.ident || !isSvKeywordWord(t.text)) { continue; }
    if (isIdentifierUse(toks, k)) { continue; }
    addIssueAt(clean, t.pos,
        "SystemVerilog 전용 키워드 '" + t.text +
            "' 는 지원하지 않습니다 (Verilog-2005만 지원)",
        out);
  }
}
}  // namespace vpe
