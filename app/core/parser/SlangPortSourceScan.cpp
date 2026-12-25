#include "SlangPortSourceInternal.h"
#include <cctype>
#include <cstring>

namespace vpe {
namespace slangdetail {
namespace srcscan {
bool ident(char c) {
  return std::isalnum(static_cast<unsigned char>(c)) || c == '_' || c == '$';
}
std::string bracketsBetween(const std::string& text, size_t a, size_t b) {
  std::string out;
  for (size_t i = a; i < b;) {
    size_t lb = text.find('[', i);
    if (lb == std::string::npos || lb >= b) { break; }
    size_t rb = text.find(']', lb);
    if (rb == std::string::npos || rb >= b) { break; }
    out += text.substr(lb, rb - lb + 1);
    i = rb + 1;
  }
  return out;
}
size_t exactName(const std::string& line, const std::string& name,
                 size_t column) {
  bool atColumn = column > 0 && column - 1 + name.size() <= line.size();
  if (atColumn && line.compare(column - 1, name.size(), name) == 0 &&
      (column == 1 || !ident(line[column - 2])) &&
      (column - 1 + name.size() == line.size() ||
       !ident(line[column - 1 + name.size()]))) {
    return column - 1;
  }
  size_t p = line.find(name);
  while (p != std::string::npos &&
         ((p > 0 && ident(line[p - 1])) ||
          (p + name.size() < line.size() && ident(line[p + name.size()])))) {
    p = line.find(name, p + 1);
  }
  return p;
}
// 문장 경계: 이전의 ; ) 또는 module 키워드 다음부터만 선언 키워드를 찾는다.
size_t statementStart(const std::string& clean, size_t before) {
  size_t lo = 0;
  const size_t semi = clean.rfind(';', before);
  if (semi != std::string::npos) { lo = semi + 1; }
  const size_t close = clean.rfind(')', before);
  if (close != std::string::npos && close + 1 > lo) { lo = close + 1; }
  const size_t mod = clean.rfind("module", before);
  if (mod != std::string::npos && mod > lo) { lo = mod; }
  return lo;
}
// clean은 주석·문자열을 공백으로 가린 사본이라 그대로 검색해도 안전하다.
size_t lastDeclKeyword(const std::string& clean, size_t before) {
  const size_t none = std::string::npos;
  const size_t lo = statementStart(clean, before);
  size_t best = none;
  for (const char* kw : {"input", "output", "inout", "ref"}) {
    const size_t klen = std::strlen(kw);
    size_t p = clean.rfind(kw, before);
    while (p != none && p >= lo &&
           ((p > 0 && ident(clean[p - 1])) ||
            (p + klen < clean.size() && ident(clean[p + klen])))) {
      p = p == 0 ? none : clean.rfind(kw, p - 1);
    }
    if (p == none || p < lo) { continue; }
    best = (best == none || p > best) ? p : best;
  }
  return best;
}
}  // namespace srcscan
}  // namespace slangdetail
}  // namespace vpe
