#include <cctype>
#include <string>
#include <vector>
#include "VerilogPreflight.h"

namespace vpe {
namespace {
struct Tok {
  std::string text;
  bool ident = false;
  size_t pos = 0;
};

std::vector<Tok> lexTokens(const std::string& s) {
  std::vector<Tok> out;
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

bool isDirection(const std::string& t) {
  return t == "input" || t == "output" || t == "inout";
}

bool isTypeWord(const std::string& t) {
  static const char* words[] = {"wire", "reg", "tri", "tri0", "tri1",
      "wand", "wor", "triand", "trior", "supply0", "supply1", "uwire",
      "signed", "unsigned", "integer", "real", "realtime", "time"};
  for (const char* w : words) { if (t == w) { return true; } }
  return false;
}

void handlePunct(const std::string& text, bool& inDir, bool& expectName,
                 int& bracket) {
  if (text == "[") { ++bracket; return; }
  if (text == "]" && bracket > 0) { --bracket; return; }
  if (bracket > 0) { return; }
  if (text == ")") { inDir = false; return; }
  if (text == ";") {
    inDir = false;
    expectName = false;
    return;
  }
  if (text == "," && inDir) { expectName = true; }
}
}  // namespace

void scanArrayPorts(const std::string& clean,
                    std::vector<VerilogIssue>& out) {
  const std::vector<Tok> toks = lexTokens(clean);
  bool inDir = false;
  bool expectName = false;
  int bracket = 0;
  for (size_t k = 0; k < toks.size(); ++k) {
    const Tok& t = toks[k];
    if (!t.ident) {
      handlePunct(t.text, inDir, expectName, bracket);
      continue;
    }
    if (bracket > 0) { continue; }
    if (isDirection(t.text)) {
      inDir = true;
      expectName = true;
      continue;
    }
    if (!inDir || !expectName || isTypeWord(t.text)) { continue; }
    expectName = false;
    if (k + 1 < toks.size() && !toks[k + 1].ident &&
        toks[k + 1].text == "[") {
      addIssueAt(clean, toks[k + 1].pos,
          "unpacked 배열 포트는 SystemVerilog 전용입니다", out);
    }
  }
}
}  // namespace vpe
