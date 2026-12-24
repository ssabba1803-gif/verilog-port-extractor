#include "WidthDimEval.h"

namespace vpe {
namespace widthdetail {
WidthState toWidthState(ExprState s) {
  if (s == ExprState::Ok) { return WidthState::Resolved; }
  if (s == ExprState::Unresolved) { return WidthState::Unresolved; }
  if (s == ExprState::Invalid) { return WidthState::Invalid; }
  return WidthState::Unsupported;
}

WidthState worseState(WidthState a, WidthState b) {
  if (a == WidthState::Invalid || b == WidthState::Invalid) {
    return WidthState::Invalid;
  }
  if (a == WidthState::Unsupported || b == WidthState::Unsupported) {
    return WidthState::Unsupported;
  }
  if (a == WidthState::Unresolved || b == WidthState::Unresolved) {
    return WidthState::Unresolved;
  }
  return WidthState::Resolved;
}
}  // namespace widthdetail
}  // namespace vpe
