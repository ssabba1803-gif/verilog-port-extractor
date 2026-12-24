#include "JsonParser.h"
#include <optional>
#include <string>
#include "JsonParserClass.h"

namespace vpe {
std::optional<JsonValue> parseJson(const std::string& text) {
  JsonParser p(text);
  return p.parseDocument();
}

void JsonParser::skipWs() {
  while (pos_ < t_.size()) {
    char c = t_[pos_];
    if (c != ' ' && c != '\t' && c != '\n' && c != '\r') { break; }
    ++pos_;
  }
}

std::optional<JsonValue> JsonParser::parseDocument() {
  skipWs();
  auto v = parseValue();
  if (!v.has_value()) { return std::nullopt; }
  skipWs();
  if (pos_ != t_.size()) { return std::nullopt; }
  return v;
}

std::optional<JsonValue> JsonParser::parseStringValue() {
  auto s = parseString();
  if (!s.has_value()) { return std::nullopt; }
  JsonValue v;
  v.type = JsonType::String;
  v.text = *s;
  return v;
}

std::optional<JsonValue> JsonParser::parseValue() {
  skipWs();
  if (pos_ >= t_.size()) { return std::nullopt; }
  char c = t_[pos_];
  if (c == '{') { return parseObject(); }
  if (c == '[') { return parseArray(); }
  if (c == '"') { return parseStringValue(); }
  if (t_.compare(pos_, 4, "true") == 0) {
    pos_ += 4;
    JsonValue v;
    v.type = JsonType::Bool;
    v.boolean = true;
    return v;
  }
  if (t_.compare(pos_, 5, "false") == 0) {
    pos_ += 5;
    JsonValue v;
    v.type = JsonType::Bool;
    return v;
  }
  if (t_.compare(pos_, 4, "null") == 0) {
    pos_ += 4;
    return JsonValue{};
  }
  auto num = parseNumber();
  if (!num.has_value()) { return std::nullopt; }
  JsonValue v;
  v.type = JsonType::Number;
  v.number = *num;
  return v;
}

}  // namespace vpe
