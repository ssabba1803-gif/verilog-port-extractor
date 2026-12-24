#include "ExprArith.h"
#include "ExprEvaluator.h"

namespace vpe {
ExprResult ExprEvaluator::parseAdd() {
  ExprResult v = parseMul();
  if (v.state != ExprState::Ok) { return v; }
  while (isOp("+") || isOp("-")) {
    std::string op = peek().text;
    ++pos_;
    ExprResult rhs = parseMul();
    if (rhs.state != ExprState::Ok) { return rhs; }
    ExprResult c = (op == "+") ? arithAdd(v.value, rhs.value)
                               : arithSub(v.value, rhs.value);
    if (c.state != ExprState::Ok) { return c; }
    v = c;
  }
  return v;
}
}  // namespace vpe
