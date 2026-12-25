#include "ExprArith.h"
#include "ExprEvaluator.h"
#include <climits>
#include <string>

namespace vpe {
namespace {
ExprResult negateResult(const ExprResult& v) {
  if (v.state != ExprState::Ok) { return v; }
  return arithNeg(v.value);
}
}  // namespace

ExprResult ExprEvaluator::parseUnary() {
  bool negate = false;
  int signs = 0;
  while (isOp("-") || isOp("+")) {
    if (isOp("-")) { negate = !negate; }
    ++pos_;
    if (++signs > kMaxDepth) {
      return exprFail(ExprState::Unsupported, "단항 부호가 너무 많음");
    }
  }
  ExprResult v = parsePrimary();
  return negate ? negateResult(v) : v;
}

ExprResult ExprEvaluator::parseParen() {
  ExprResult v = parseAdd();
  if (v.state != ExprState::Ok) { return v; }
  if (!eatOp(")")) {
    return exprFail(ExprState::Invalid, "닫는 괄호 ) 누락");
  }
  return v;
}

ExprResult ExprEvaluator::parsePrimary() {
  const ExprToken& t = peek();
  if (t.kind == ExprTokKind::Number) { ++pos_; return exprOk(t.number); }
  if (t.kind == ExprTokKind::Ident) { return parseIdent(); }
  if (t.kind == ExprTokKind::Bad) {
    return exprFail(ExprState::Invalid, t.error);
  }
  if (t.kind == ExprTokKind::End) {
    return exprFail(ExprState::Invalid, "식이 일찍 끝남");
  }
  if (eatOp("(")) { return parseParen(); }
  if (isUnsupportedExprOp(t.text)) {
    return exprFail(ExprState::Unsupported,
                    "지원하지 않는 연산자: " + t.text);
  }
  return exprFail(ExprState::Invalid,
                  "예상치 못한 연산자: " + t.text);
}

ExprResult ExprEvaluator::parseClog2() {
  if (!eatOp("(")) {
    return exprFail(ExprState::Invalid, "$clog2 인자 형식 오류");
  }
  ExprResult v = parseAdd();
  if (v.state != ExprState::Ok) { return v; }
  if (!eatOp(")")) {
    return exprFail(ExprState::Invalid, "$clog2 닫는 괄호 누락");
  }
  if (v.value <= 1) { return exprOk(0); }
  long long p = 1;
  long long r = 0;
  while (p < v.value) {
    if (p > LLONG_MAX / 2) {
      return exprFail(ExprState::Invalid, "$clog2 계산 오버플로");
    }
    p <<= 1;
    ++r;
  }
  return exprOk(r);
}

ExprResult ExprEvaluator::parseIdent() {
  std::string name = peek().text;
  ++pos_;
  if (name == "$clog2") { return parseClog2(); }
  auto it = vars_.find(name);
  if (it == vars_.end()) {
    return exprFail(ExprState::Unresolved,
                    "정의되지 않은 식별자: " + name, name);
  }
  return exprOk(it->second);
}
}  // namespace vpe
