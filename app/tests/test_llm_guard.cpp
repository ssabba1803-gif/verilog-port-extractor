#include <gtest/gtest.h>
#include <string>
#include "llm/LlmThinkStripper.h"
#include "llm/UrlHost.h"
#include "types/LlmProfile.h"

using namespace vpe;

namespace {
LlmProfile profileFor(const std::string& url) {
  LlmProfile p;
  p.baseUrl = url;
  return p;
}
}  // namespace

TEST(UrlHost, ExtractsHostStrictly) {
  EXPECT_EQ(urlHost("http://127.0.0.1:11434/v1"), "127.0.0.1");
  EXPECT_EQ(urlHost("HTTP://LOCALHOST:11434/v1"), "localhost");
  EXPECT_EQ(urlHost("http://[::1]:11434/v1"), "::1");
  EXPECT_EQ(urlHost("http://user:pw@example.com:8080/x?y=1#z"),
            "example.com");
  EXPECT_EQ(urlHost("http://127.0.0.1@evil.example/v1"), "evil.example");
  EXPECT_EQ(urlHost("ftp://localhost/v1"), "");
  EXPECT_EQ(urlHost("localhost:11434"), "");
  EXPECT_EQ(urlHost("http://[::1].evil.example/v1"), "");
  EXPECT_EQ(urlHost("http://127.0.0.1%2eevil.example/"), "");
}

TEST(LlmProfile, RemoteGuardBlocksBypassUrls) {
  EXPECT_FALSE(profileFor("http://127.0.0.1:11434/v1").isRemote());
  EXPECT_FALSE(profileFor("http://localhost:11434/v1").isRemote());
  EXPECT_FALSE(profileFor("http://[::1]:11434/v1").isRemote());
  EXPECT_FALSE(profileFor("http://user@127.0.0.1:11434/v1").isRemote());
  EXPECT_TRUE(profileFor("http://127.0.0.1.evil.example/v1").isRemote());
  EXPECT_TRUE(profileFor("http://localhost.evil.example/v1").isRemote());
  EXPECT_TRUE(profileFor("http://127.0.0.1@evil.example/v1").isRemote());
  EXPECT_TRUE(profileFor("http://evil.example/127.0.0.1").isRemote());
  EXPECT_TRUE(profileFor("http://[::1].evil.example/v1").isRemote());
  EXPECT_TRUE(profileFor("http://192.168.0.10:11434/v1").isRemote());
  EXPECT_TRUE(profileFor("https://api.anthropic.com/v1").isRemote());
  EXPECT_TRUE(profileFor("").isRemote());
}

TEST(UrlHost, ClampsTimeoutRange) {
  EXPECT_EQ(clampTimeoutSec(-5), 1);
  EXPECT_EQ(clampTimeoutSec(0), 1);
  EXPECT_EQ(clampTimeoutSec(1), 1);
  EXPECT_EQ(clampTimeoutSec(300), 300);
  EXPECT_EQ(clampTimeoutSec(3600), 3600);
  EXPECT_EQ(clampTimeoutSec(3601), 3600);
}

TEST(ThinkStripper, KeepsJsonFenceContent) {
  std::string openTag = "<" "think" ">";
  std::string closeTag = "<" "/think" ">";
  std::string raw = openTag + "hide {bad}" + closeTag +
      "\n```json\n{\"passed\": true, \"summary\": \"ok\"}\n```\n";
  std::string cleaned = stripThinking(raw);
  EXPECT_EQ(cleaned.find("hide"), std::string::npos);
  EXPECT_EQ(extractJsonObject(cleaned),
            "{\"passed\": true, \"summary\": \"ok\"}");
  std::string fenceOnly = "```\n{\"passed\": false}\n```";
  EXPECT_EQ(extractJsonObject(stripThinking(fenceOnly)),
            "{\"passed\": false}");
  EXPECT_EQ(stripThinking("plain"), "plain");
}
