#pragma once
#include <string>

namespace vpe {
enum class ExprTokKind { Number, Ident, Op, End, Bad };

struct ExprToken {
  ExprTokKind kind = ExprTokKind::End;
  long long number = 0;
  std::string text;
  std::string error;
};
}  // namespace vpe
