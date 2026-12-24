#include "ExprArith.h"
#include <climits>

namespace vpe {
namespace {
ExprResult overflow() {
  return exprFail(ExprState::Invalid, "폭 식 계산 오버플로");
}

bool addOverflows(long long a, long long b) {
  if (b > 0) { return a > LLONG_MAX - b; }
  if (b < 0) { return a < LLONG_MIN - b; }
  return false;
}

bool subOverflows(long long a, long long b) {
  if (b < 0) { return a > LLONG_MAX + b; }
  if (b > 0) { return a < LLONG_MIN + b; }
  return false;
}

bool mulOverflows(long long a, long long b) {
  if (a == 0 || b == 0) { return false; }
  if (a > 0 && b > 0) { return a > LLONG_MAX / b; }
  if (a > 0 && b < 0) { return b < LLONG_MIN / a; }
  if (a < 0 && b > 0) { return a < LLONG_MIN / b; }
  return a < LLONG_MAX / b;
}
}  // namespace

ExprResult arithAdd(long long a, long long b) {
  if (addOverflows(a, b)) { return overflow(); }
  return exprOk(a + b);
}

ExprResult arithSub(long long a, long long b) {
  if (subOverflows(a, b)) { return overflow(); }
  return exprOk(a - b);
}

ExprResult arithMul(long long a, long long b) {
  if (mulOverflows(a, b)) { return overflow(); }
  return exprOk(a * b);
}

ExprResult arithDiv(long long a, long long b) {
  if (b == 0) { return exprFail(ExprState::Invalid, "0으로 나눔"); }
  if (a == LLONG_MIN && b == -1) { return overflow(); }
  return exprOk(a / b);
}

ExprResult arithMod(long long a, long long b) {
  if (b == 0) { return exprFail(ExprState::Invalid, "0으로 나눔"); }
  if (a == LLONG_MIN && b == -1) { return exprOk(0); }
  return exprOk(a % b);
}

ExprResult arithNeg(long long a) {
  if (a == LLONG_MIN) { return overflow(); }
  return exprOk(-a);
}
}  // namespace vpe
