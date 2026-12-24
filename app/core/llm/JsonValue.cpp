#include "JsonValue.h"

namespace vpe {
const JsonValue* JsonValue::find(const std::string& key) const {
  if (type != JsonType::Object) { return nullptr; }
  for (const auto& kv : fields) {
    if (kv.first == key) { return &kv.second; }
  }
  return nullptr;
}

std::string JsonValue::str(const std::string& fallback) const {
  if (type != JsonType::String) { return fallback; }
  return text;
}

bool JsonValue::flag(bool fallback) const {
  if (type != JsonType::Bool) { return fallback; }
  return boolean;
}
}  // namespace vpe
