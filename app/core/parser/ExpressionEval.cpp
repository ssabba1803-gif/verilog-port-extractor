#include "ExpressionEval.h"
#include <map>
#include <optional>
#include <string>
#include "ExprEvaluator.h"
#include "ExprTokenizer.h"

namespace vpe {
bool isUnsupportedExprOp(const std::string& op) {
  static const std::string ops = "&|^~!<>=?'\"{}[],;:.";
  return op.size() == 1 && ops.find(op[0]) != std::string::npos;
}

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

ExprResult ExprEvaluator::run() {
  ExprResult v = parseAdd();
  if (v.state != ExprState::Ok) { return v; }
  const ExprToken& t = peek();
  if (t.kind == ExprTokKind::End) { return v; }
  if (t.kind == ExprTokKind::Op && isUnsupportedExprOp(t.text)) {
    return exprFail(ExprState::Unsupported,
                    "지원하지 않는 연산자: " + t.text);
  }
  return exprFail(ExprState::Invalid,
                  "식 뒤에 남는 토큰: " + t.text);
}

ExprResult evaluateExpr(const std::string& expr,
    const std::map<std::string, long long>& vars) {
  auto toks = tokenizeExpr(expr);
  for (const ExprToken& t : toks) {
    if (t.kind == ExprTokKind::Bad) {
      return exprFail(ExprState::Invalid, t.error);
    }
  }
  ExprEvaluator ev(toks, vars);
  return ev.run();
}

std::optional<long long> evalExpr(const std::string& expr,
    const std::map<std::string, long long>& vars) {
  ExprResult r = evaluateExpr(expr, vars);
  if (r.state != ExprState::Ok) { return std::nullopt; }
  return r.value;
}
}  // namespace vpe
