#include <cctype>
#include <string>
#include <vector>
#include "VerilogPreflight.h"

namespace vpe {
void scanArrayPorts(const std::string& clean, std::vector<VerilogIssue>& out);

namespace {
struct PortTok { std::string text; bool ident = false; size_t pos = 0; };

std::vector<PortTok> lexPorts(const std::string& s) {
  std::vector<PortTok> out;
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

struct PortState {
  bool header = false;    // module 키워드 ~ 포트 목록 끝
  bool portList = false;  // module 헤더의 ANSI 포트 목록 괄호 안
  bool dirDecl = false;   // input/output/inout 선언 ~ ; 또는 )
  int depth = 0;          // 괄호 깊이
};

void updatePunct(const std::string& text, const std::string& prev,
                 PortState& st) {
  const bool open = text == "(";
  const bool close = text == ")";
  const bool listStart = open && st.header && st.depth == 0 && prev != "#";
  if (listStart) { st.portList = true; }
  if (open) { ++st.depth; return; }
  if (close && st.depth > 0) { --st.depth; }
  const bool listEnd = close && st.depth == 0 && st.portList;
  if (listEnd) { st.portList = false; st.header = false; st.dirDecl = false; }
  const bool declEnd = text == ";" && st.depth == 0;
  if (declEnd) { st.dirDecl = false; st.header = false; }
}

// module 헤더의 포트 목록과 input/output/inout 선언만 포트 문맥으로 본다.
void handleIdent(const PortTok& t, PortState& st) {
  const bool moduleKw = t.text == "module" || t.text == "macromodule";
  if (moduleKw) { st = PortState{true, false, false, 0}; return; }
  const bool dirKw = t.text == "input" || t.text == "output" ||
                     t.text == "inout";
  if (dirKw) { st.dirDecl = true; }
}

bool packedPairAt(const std::vector<PortTok>& toks, size_t k) {
  return toks[k].text == "]" && k + 1 < toks.size() &&
         toks[k + 1].text == "[";
}
}  // namespace

void scanSvPortSyntax(const std::string& clean,
                      std::vector<VerilogIssue>& out) {
  const std::vector<PortTok> toks = lexPorts(clean);
  PortState st;
  std::string prev;
  for (size_t k = 0; k < toks.size(); ++k) {
    const PortTok& t = toks[k];
    const bool inPort = st.portList || st.dirDecl;
    if (!t.ident && inPort && packedPairAt(toks, k)) {
      addIssueAt(clean, toks[k + 1].pos,
          "다차원 packed 범위([..][..])는 SystemVerilog 전용입니다", out);
    }
    if (t.ident) { handleIdent(t, st); }
    else { updatePunct(t.text, prev, st); }
    prev = t.text;
  }
  scanArrayPorts(clean, out);
}
}  // namespace vpe
