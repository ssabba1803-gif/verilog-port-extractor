#pragma once
#include <optional>
#include <string>
#include "JsonValue.h"

namespace vpe {
class JsonParser {
 public:
  explicit JsonParser(const std::string& text) : t_(text) {}
  std::optional<JsonValue> parseDocument();

 private:
  void skipWs();
  std::optional<JsonValue> parseValue();
  std::optional<JsonValue> parseStringValue();
  std::optional<JsonValue> parseObject();
  std::optional<JsonValue> parseArray();
  std::optional<std::string> parseString();
  std::optional<double> parseNumber();
  bool parseEscape(std::string& out);
  bool parseHex4(std::string& out);

  const std::string& t_;
  size_t pos_ = 0;
};
}  // namespace vpe
