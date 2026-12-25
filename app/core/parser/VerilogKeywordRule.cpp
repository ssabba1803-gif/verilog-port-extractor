#include "VerilogKeywordRule.h"
#include <algorithm>
#include <string>
#include <vector>
namespace vpe {
namespace {
bool isDeclWord(const std::string& w) {
  static const std::vector<std::string> words = {
      "input", "output", "inout", "wire", "reg", "tri", "tri0", "tri1",
      "wand", "wor", "triand", "trior", "trireg", "supply0", "supply1",
      "uwire", "signed", "unsigned", "integer", "real", "realtime", "time",
      "genvar", "parameter", "localparam", "automatic"};
  return std::find(words.begin(), words.end(), w) != words.end();
}
bool punctIn(const KwTok& t, const std::string& set) {
  return !t.ident && t.text.size() == 1 &&
         set.find(t.text[0]) != std::string::npos;
}
// 선언문(포트·넷·변수)의 이름 자리 단어는 식별자다. (input logic 등)
bool namePosition(const std::vector<KwTok>& toks, size_t k) {
  static const std::string ends = ";,)=[";
  if (k + 1 >= toks.size() || !punctIn(toks[k + 1], ends)) { return false; }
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
bool hasLater(const std::vector<KwTok>& toks, size_t k,
              const std::string& word) {
  for (size_t j = k + 1; j < toks.size(); ++j) {
    if (toks[j].ident && toks[j].text == word) { return true; }
  }
  return false;
}
bool doWhileStart(const std::string& next) {
  static const std::vector<std::string> words = {
      "begin", "@", "#", "if", "for", "case", "forever", "repeat"};
  return std::find(words.begin(), words.end(), next) != words.end();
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
}  // namespace

bool isSvKeywordWord(const std::string& w) {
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

bool isIdentifierUse(const std::vector<KwTok>& toks, size_t k) {
  const std::string& w = toks[k].text;
  const bool ambiguous = w == "do" || w == "ref" || w == "sequence" ||
                         w == "property";
  if (ambiguous) { return ambiguousIdentifier(toks, k); }
  return namePosition(toks, k) || operandPosition(toks, k);
}
}  // namespace vpe
