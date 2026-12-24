#include "ExprTokenizer.h"
#include <string>
#include <cctype>

namespace vpe {
namespace {
bool identStart(char c) {
  unsigned char u = static_cast<unsigned char>(c);
  return std::isalpha(u) || c == '_' || c == '$';
}

bool identPart(char c) {
  unsigned char u = static_cast<unsigned char>(c);
  return std::isalnum(u) || c == '_' || c == '$';
}

ExprToken numberToken(const std::string& s, size_t& i) {
  long long v = 0;
  while (i < s.size() && (std::isdigit(s[i]) || s[i] == '_')) {
    if (s[i] != '_') { v = v * 10 + (s[i] - '0'); }
    ++i;
  }
  ExprToken t;
  t.kind = ExprTokKind::Number;
  t.number = v;
  t.text = std::to_string(v);
  return t;
}

ExprToken identToken(const std::string& s, size_t& i) {
  size_t st = i;
  while (i < s.size() && identPart(s[i])) { ++i; }
  ExprToken t;
  t.kind = ExprTokKind::Ident;
  t.text = s.substr(st, i - st);
  return t;
}
}  // namespace

std::vector<ExprToken> tokenizeExpr(const std::string& s) {
  std::vector<ExprToken> out;
  size_t i = 0;
  while (i < s.size()) {
    char c = s[i];
    if (std::isspace(static_cast<unsigned char>(c))) { ++i; continue; }
    if (std::isdigit(static_cast<unsigned char>(c))) {
      out.push_back(numberToken(s, i));
      continue;
    }
    if (identStart(c)) {
      out.push_back(identToken(s, i));
      continue;
    }
    ExprToken t;
    t.kind = ExprTokKind::Op;
    t.text = std::string(1, c);
    out.push_back(t);
    ++i;
  }
  ExprToken end;
  end.kind = ExprTokKind::End;
  out.push_back(end);
  return out;
}
}  // namespace vpe
