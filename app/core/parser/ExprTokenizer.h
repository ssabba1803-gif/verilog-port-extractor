#pragma once
#include <string>
#include <vector>
#include "ExprToken.h"

namespace vpe {
std::vector<ExprToken> tokenizeExpr(const std::string& s);
}  // namespace vpe
