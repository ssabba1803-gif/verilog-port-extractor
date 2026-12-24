#pragma once
#include <map>
#include <optional>
#include <string>

namespace vpe {
std::optional<long long> evalExpr(
    const std::string& expr,
    const std::map<std::string, long long>& vars);
}  // namespace vpe
