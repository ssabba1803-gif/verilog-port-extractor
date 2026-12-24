#include "ExpressionEval.h"
#include <map>
#include <optional>
#include <string>
#include "ExprEvaluator.h"
#include "ExprTokenizer.h"

namespace vpe {
ExprEvaluator::ExprEvaluator(
    const std::vector<ExprToken>& toks,
    const std::map<std::string, long long>& vars)
    : toks_(toks), vars_(vars) {}

const ExprToken& ExprEvaluator::peek() const { return toks_[pos_]; }

bool ExprEvaluator::isOp(const char* text) const {
  return peek().kind == ExprTokKind::Op && peek().text == text;
}

bool ExprEvaluator::eatOp(const char* text) {
  if (!isOp(text)) { return false; }
  ++pos_;
  return true;
}

std::optional<long long> ExprEvaluator::run() {
  auto v = parseAdd();
  if (!v.has_value()) { return std::nullopt; }
  if (peek().kind != ExprTokKind::End) { return std::nullopt; }
  return v;
}

std::optional<long long> ExprEvaluator::parseAdd() {
  auto v = parseMul();
  if (!v.has_value()) { return std::nullopt; }
  while (isOp("+") || isOp("-")) {
    std::string op = peek().text;
    ++pos_;
    auto rhs = parseMul();
    if (!rhs.has_value()) { return std::nullopt; }
    *v = (op == "+") ? *v + *rhs : *v - *rhs;
  }
  return v;
}

std::optional<long long> ExprEvaluator::parseMul() {
  auto v = parseUnary();
  if (!v.has_value()) { return std::nullopt; }
  while (isOp("*") || isOp("/") || isOp("%")) {
    std::string op = peek().text;
    ++pos_;
    auto rhs = parseUnary();
    if (!rhs.has_value()) { return std::nullopt; }
    if (op == "*") { *v = *v * *rhs; continue; }
    if (*rhs == 0) { return std::nullopt; }
    *v = (op == "/") ? *v / *rhs : *v % *rhs;
  }
  return v;
}

std::optional<long long> evalExpr(
    const std::string& expr,
    const std::map<std::string, long long>& vars) {
  auto toks = tokenizeExpr(expr);
  ExprEvaluator ev(toks, vars);
  return ev.run();
}
}  // namespace vpe
