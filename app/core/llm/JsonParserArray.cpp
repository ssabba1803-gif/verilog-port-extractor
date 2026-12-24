#include "JsonParserClass.h"
#include <optional>

namespace vpe {
std::optional<JsonValue> JsonParser::parseArray() {
  JsonValue arr;
  arr.type = JsonType::Array;
  ++pos_;
  skipWs();
  if (pos_ < t_.size() && t_[pos_] == ']') { ++pos_; return arr; }
  while (pos_ < t_.size()) {
    auto val = parseValue();
    if (!val.has_value()) { return std::nullopt; }
    arr.items.push_back(*val);
    skipWs();
    if (pos_ >= t_.size()) { return std::nullopt; }
    if (t_[pos_] == ',') { ++pos_; continue; }
    if (t_[pos_] != ']') { return std::nullopt; }
    ++pos_;
    return arr;
  }
  return std::nullopt;
}

std::optional<JsonValue> JsonParser::parseObject() {
  JsonValue obj;
  obj.type = JsonType::Object;
  ++pos_;
  skipWs();
  if (pos_ < t_.size() && t_[pos_] == '}') { ++pos_; return obj; }
  while (pos_ < t_.size()) {
    skipWs();
    auto key = parseString();
    if (!key.has_value()) { return std::nullopt; }
    skipWs();
    if (pos_ >= t_.size() || t_[pos_] != ':') { return std::nullopt; }
    ++pos_;
    auto val = parseValue();
    if (!val.has_value()) { return std::nullopt; }
    obj.fields.emplace_back(*key, *val);
    skipWs();
    if (pos_ >= t_.size()) { return std::nullopt; }
    if (t_[pos_] == ',') { ++pos_; continue; }
    if (t_[pos_] != '}') { return std::nullopt; }
    ++pos_;
    return obj;
  }
  return std::nullopt;
}
}  // namespace vpe
