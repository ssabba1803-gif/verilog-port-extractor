#include <gtest/gtest.h>
#include "llm/JsonParser.h"
#include "llm/JsonWriter.h"
#include "llm/LlmThinkStripper.h"

using namespace vpe;

TEST(MiniJson, ParsesNestedValues) {
  auto doc = parseJson("{\"a\": [1, 2, {\"b\": \"x\\ny\"}], \"ok\": true}");
  ASSERT_TRUE(doc.has_value());
  EXPECT_TRUE(doc->find("ok")->flag());
  const JsonValue* a = doc->find("a");
  ASSERT_NE(a, nullptr);
  EXPECT_EQ(a->items.size(), 3u);
  EXPECT_EQ(a->items[2].find("b")->str(), "x\ny");
  EXPECT_FALSE(parseJson("{bad}").has_value());
  EXPECT_EQ(jsonQuote("a\"b"), "\"a\\\"b\"");
  EXPECT_EQ(jsonEscape("a\nb"), "a\\nb");
  EXPECT_EQ(parseJson("[]")->items.size(), 0u);
  EXPECT_EQ(parseJson("{}")->fields.size(), 0u);
}

TEST(ThinkStripper, RemovesThinkingAndFences) {
  const std::string openTag = "<" "think" ">";
  const std::string closeTag = "<" "/think" ">";
  std::string raw = openTag + "maybe {not this}" + closeTag +
      "```json\n{\"passed\": true}\n```";
  EXPECT_EQ(extractJsonObject(stripThinking(raw)), "{\"passed\": true}");
  EXPECT_EQ(extractJsonObject("no braces"), "");
  EXPECT_EQ(extractJsonObject("{\"a\": \"}\"} trailing"),
            "{\"a\": \"}\"}");
}
