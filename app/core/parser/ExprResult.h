#pragma once
#include <string>

namespace vpe {
enum class ExprState { Ok, Unresolved, Invalid, Unsupported };

struct ExprResult {
  ExprState state = ExprState::Ok;
  long long value = 0;
  std::string ident;
  std::string reason;
};

inline ExprResult exprOk(long long v) {
  ExprResult r;
  r.value = v;
  return r;
}

inline ExprResult exprFail(ExprState s, const std::string& why,
                           const std::string& ident = "") {
  ExprResult r;
  r.state = s;
  r.ident = ident;
  r.reason = why;
  return r;
}
}  // namespace vpe
