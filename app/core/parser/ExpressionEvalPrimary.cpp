#include "ExprEvaluator.h"
#include <optional>
#include <string>

namespace vpe {
namespace {
std::optional<long long> negate(std::optional<long long> v) {
  if (!v.has_value()) { return std::nullopt; }
  return -*v;
}
}  // namespace

long long ExprEvaluator::clog2(long long n) {
  long long r = 0;
  long long p = 1;
  while (p < n) { p <<= 1; ++r; }
  return r;
}

std::optional<long long> ExprEvaluator::parseUnary() {
  if (eatOp("-")) { return negate(parseUnary()); }
  if (eatOp("+")) { return parseUnary(); }
  return parsePrimary();
}

std::optional<long long> ExprEvaluator::parsePrimary() {
  const ExprToken& t = peek();
  if (t.kind == ExprTokKind::Number) { ++pos_; return t.number; }
  if (t.kind == ExprTokKind::Ident) { return parseIdent(); }
  if (!eatOp("(")) { return std::nullopt; }
  auto v = parseAdd();
  if (!v.has_value()) { return std::nullopt; }
  if (!eatOp(")")) { return std::nullopt; }
  return v;
}

std::optional<long long> ExprEvaluator::parseClog2() {
  if (!eatOp("(")) { return std::nullopt; }
  auto v = parseAdd();
  if (!v.has_value()) { return std::nullopt; }
  if (!eatOp(")")) { return std::nullopt; }
  return clog2(*v);
}

std::optional<long long> ExprEvaluator::parseIdent() {
  std::string name = peek().text;
  ++pos_;
  if (name == "$clog2") { return parseClog2(); }
  auto it = vars_.find(name);
  if (it == vars_.end()) { return std::nullopt; }
  return it->second;
}
}  // namespace vpe
