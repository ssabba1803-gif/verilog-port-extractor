#include <gtest/gtest.h>
#include "reader/EncodingDetector.h"

using namespace vpe;

TEST(EncodingDetector, Utf8AndBom) {
  EXPECT_EQ(detectEncoding("module top; endmodule\n"),
            EncodingKind::Utf8);
  std::string bom("\xEF\xBB\xBFmodule a;");
  EXPECT_EQ(detectEncoding(bom), EncodingKind::Utf8Bom);
  EXPECT_EQ(stripUtf8Bom(bom), "module a;");
}

TEST(EncodingDetector, Cp949) {
  std::string s = "// ";
  s.push_back(static_cast<char>(0xC7));
  s.push_back(static_cast<char>(0xD1));
  EXPECT_FALSE(isValidUtf8(s));
  EXPECT_TRUE(looksLikeCp949(s));
  EXPECT_EQ(detectEncoding(s), EncodingKind::Cp949);
}

TEST(EncodingDetector, UnknownBytes) {
  std::string s;
  s.push_back(static_cast<char>(0xFF));
  s.push_back(static_cast<char>(0xFE));
  s.push_back(static_cast<char>(0xC0));
  EXPECT_EQ(detectEncoding(s), EncodingKind::Unknown);
}

TEST(EncodingDetector, RejectsOverlongAndSurrogateBytes) {
  const std::string overlong("\xC0\xAF", 2);
  EXPECT_FALSE(isValidUtf8(overlong));
  const std::string longForm("\xE0\x80\xAF", 3);
  EXPECT_FALSE(isValidUtf8(longForm));
  const std::string surrogate("\xED\xA0\x80", 3);
  EXPECT_FALSE(isValidUtf8(surrogate));
  const std::string tooHigh("\xF4\x90\x80\x80", 4);
  EXPECT_FALSE(isValidUtf8(tooHigh));
  EXPECT_TRUE(isValidUtf8("\xEA\xB5\xAD\xEC\x96\xB4"));  // 한글 2음절
  EXPECT_TRUE(isValidUtf8("\xF0\x9F\x98\x80"));        // 이모지
}
