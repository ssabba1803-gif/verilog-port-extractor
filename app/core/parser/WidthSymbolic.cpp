#include "WidthSymbolic.h"
#include <cctype>
#include <vector>
#include "ExprArith.h"

namespace vpe {
namespace widthdetail {
namespace {
struct Term { int sign = 1; std::string text; };

bool isAllDigits(const std::string& s) {
  if (s.empty()) { return false; }
  for (char c : s) {
    if (!std::isdigit(static_cast<unsigned char>(c))) { return false; }
  }
  return true;
}

bool splitableOp(char prev, char c) {
  if (c != '+' && c != '-') { return false; }
  return prev != '+' && prev != '-' && prev != '*' && prev != '/' &&
         prev != '%' && prev != '(';
}

void splitTerms(const std::string& s, std::vector<Term>& terms) {
  size_t start = 0;
  int sign = 1;
  if (!s.empty() && (s[0] == '+' || s[0] == '-')) {
    sign = (s[0] == '-') ? -1 : 1;
    start = 1;
  }
  size_t termStart = start;
  for (size_t i = start; i < s.size(); ++i) {
    if (!splitableOp(i > 0 ? s[i - 1] : '(', s[i])) { continue; }
    terms.push_back({sign, s.substr(termStart, i - termStart)});
    sign = (s[i] == '-') ? -1 : 1;
    termStart = i + 1;
  }
  terms.push_back({sign, s.substr(termStart)});
}

bool parseSmallNumber(const std::string& s, long long& out) {
  if (!isAllDigits(s) || s.size() > 18) { return false; }
  out = std::stoll(s);
  return true;
}
}  // namespace

std::string compactExpr(const std::string& s) {
  std::string out;
  for (char c : s) {
    if (!std::isspace(static_cast<unsigned char>(c))) { out.push_back(c); }
  }
  return out;
}

std::string simplifyAddConst(const std::string& expr, long long delta) {
  const std::string s = compactExpr(expr);
  std::vector<Term> terms;
  splitTerms(s, terms);
  long long total = delta;
  std::vector<Term> kept;
  for (const Term& t : terms) {
    long long num = 0;
    const bool isNum = parseSmallNumber(t.text, num);
    if (!isNum && t.text.empty()) { continue; }
    if (!isNum) {
      kept.push_back(t);
      continue;
    }
    ExprResult r = t.sign < 0 ? arithSub(total, num) : arithAdd(total, num);
    if (r.state != ExprState::Ok) { return s; }
    total = r.value;
  }
  const long long c = total;
  if (kept.empty()) { return std::to_string(c); }
  std::string out;
  for (size_t i = 0; i < kept.size(); ++i) {
    const bool neg = kept[i].sign < 0;
    out += (i == 0) ? (neg ? "-" : "") : (neg ? "-" : "+");
    out += kept[i].text;
  }
  if (c > 0) { out += "+" + std::to_string(c); }
  if (c < 0) { out += std::to_string(c); }
  return out;
}
}  // namespace widthdetail
}  // namespace vpe
