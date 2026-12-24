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
