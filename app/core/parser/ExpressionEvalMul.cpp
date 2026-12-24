#include "ExprArith.h"
#include "ExprEvaluator.h"

namespace vpe {
ExprResult ExprEvaluator::parseMul() {
  ExprResult v = parseUnary();
  if (v.state != ExprState::Ok) { return v; }
  while (isOp("*") || isOp("/") || isOp("%")) {
    std::string op = peek().text;
    ++pos_;
    ExprResult rhs = parseUnary();
    if (rhs.state != ExprState::Ok) { return rhs; }
    ExprResult c;
    if (op == "*") { c = arithMul(v.value, rhs.value); }
    else if (op == "/") { c = arithDiv(v.value, rhs.value); }
    else { c = arithMod(v.value, rhs.value); }
    if (c.state != ExprState::Ok) { return c; }
    v = c;
  }
  return v;
}
}  // namespace vpe
