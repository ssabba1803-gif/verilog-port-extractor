#include "FormulaGuard.h"

namespace vpe {
std::string guardFormula(const std::string& text) {
  size_t i = 0;
  while (i < text.size() && text[i] == ' ') { ++i; }
  if (i >= text.size()) { return text; }
  char c = text[i];
  bool risky = c == '=' || c == '+' || c == '-' || c == '@';
  if (!risky) { return text; }
  return text.substr(0, i) + "'" + text.substr(i);
}
}  // namespace vpe
