#pragma once
#include <string>
#include <utility>
#include <vector>

namespace vpe {
enum class JsonType { Null, Bool, Number, String, Array, Object };

struct JsonValue {
  JsonType type = JsonType::Null;
  bool boolean = false;
  double number = 0.0;
  std::string text;
  std::vector<JsonValue> items;
  std::vector<std::pair<std::string, JsonValue>> fields;

  const JsonValue* find(const std::string& key) const;
  std::string str(const std::string& fallback = "") const;
  bool flag(bool fallback = false) const;
};
}  // namespace vpe
