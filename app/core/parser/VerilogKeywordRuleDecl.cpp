#include "VerilogKeywordRule.h"
#include <algorithm>

namespace vpe {
namespace kwdetail {
namespace {
bool isDeclWord(const std::string& w) {
  static const std::string words =
      " input output inout wire reg tri tri0 tri1 wand wor triand trior "
      "trireg supply0 supply1 uwire signed unsigned integer real realtime "
      "time genvar parameter localparam automatic ";
  return words.find(" " + w + " ") != std::string::npos;
}
bool punctIn(const KwTok& t, const std::string& set) {
  return !t.ident && t.text.size() == 1 &&
         set.find(t.text[0]) != std::string::npos;
}
bool endsDeclarator(const std::vector<KwTok>& t, size_t i) {
  return i >= t.size() || punctIn(t[i], ";,)=");
}
bool bracketDeclarator(const std::vector<KwTok>& t, size_t k) {
  int depth = 0;
  for (size_t j = k + 1; j < t.size(); ++j) {
    if (!t[j].ident && t[j].text == "[") { ++depth; }
    if (!t[j].ident && t[j].text == "]") { --depth; }
    if (depth == 0) { return endsDeclarator(t, j + 1); }
  }
  return false;
}
// 이름 뒤의 , ; ) = 는 이름 자리다. [ 는 뒤에 다른 식별자가 오면 packed
// 범위(logic [7:0] a)라 이름이 아니다.
bool nameFollower(const std::vector<KwTok>& t, size_t k) {
  if (k + 1 >= t.size()) { return false; }
  if (punctIn(t[k + 1], ";,)=")) { return true; }
  return punctIn(t[k + 1], "[") && bracketDeclarator(t, k);
}
bool hasLater(const std::vector<KwTok>& toks, size_t k,
              const std::string& word) {
  for (size_t j = k + 1; j < toks.size(); ++j) {
    if (toks[j].ident && toks[j].text == word) { return true; }
  }
  return false;
}
bool doWhileStart(const std::string& next) {
  static const std::string words =
      " begin @ # if for case forever repeat ";
  return words.find(" " + next + " ") != std::string::npos;
}
}  // namespace

// 선언문(포트·넷·변수)의 이름 자리 단어는 식별자다. (input logic 등)
bool namePosition(const std::vector<KwTok>& toks, size_t k) {
  if (!nameFollower(toks, k)) { return false; }
  for (size_t j = k; j > 0; --j) {
    const KwTok& back = toks[j - 1];
    if (back.ident && isDeclWord(back.text)) { return true; }
    if (punctIn(back, ";()")) { return false; }
  }
  return false;
}

// 연산자·구두점 사이의 단어는 식의 식별자다. (assign y = do; 등)
bool operandPosition(const std::vector<KwTok>& toks, size_t k) {
  if (k == 0 || k + 1 >= toks.size()) { return false; }
  const bool prevOp = punctIn(toks[k - 1], "=(),.:?&|^~!+-*/%<>");
  const bool nextOp = punctIn(toks[k + 1], ";,)]}.=?&|^+-*/%<>:[");
  return prevOp && nextOp;
}

// Verilog-2005에서 식별자로도 쓰이는 SV 키워드(do/ref/sequence/property)는
// 문맥을 보고 판정한다.
bool ambiguousIdentifier(const std::vector<KwTok>& toks, size_t k) {
  const std::string& w = toks[k].text;
  const std::string next = k + 1 < toks.size() ? toks[k + 1].text : "";
  const std::string prev = k > 0 ? toks[k - 1].text : "";
  if (next == "=") { return true; }
  if (w == "do") { return !doWhileStart(next); }
  if (w == "sequence") { return !hasLater(toks, k, "endsequence"); }
  if (w == "property") { return !hasLater(toks, k, "endproperty"); }
  if (w == "ref") { return prev != "(" && prev != ","; }
  return false;
}
}  // namespace kwdetail
}  // namespace vpe
