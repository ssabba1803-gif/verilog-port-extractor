#pragma once
#include <map>
#include <optional>
#include <string>
#include "ExprResult.h"

namespace vpe {
ExprResult evaluateExpr(const std::string& expr,
    const std::map<std::string, long long>& vars);
std::optional<long long> evalExpr(const std::string& expr,
    const std::map<std::string, long long>& vars);
}  // namespace vpe
