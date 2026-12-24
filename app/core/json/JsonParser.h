#pragma once
#include <optional>
#include <string>
#include "JsonValue.h"

namespace vpe {
std::optional<JsonValue> parseJson(const std::string& text);
}  // namespace vpe
