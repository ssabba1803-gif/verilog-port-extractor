#pragma once
#include <string>

namespace vpe {
enum class ExprTokKind { Number, Ident, Op, End };

struct ExprToken {
  ExprTokKind kind = ExprTokKind::End;
  long long number = 0;
  std::string text;
};
}  // namespace vpe
