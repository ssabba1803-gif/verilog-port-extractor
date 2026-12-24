#include <gtest/gtest.h>
#include "llm/JsonWriter.h"
#include "llm/LlmChecker.h"
#include "llm/LlmChunker.h"
#include "llm/LlmPrompt.h"
#include "llm/LlmResponse.h"

using namespace vpe;

namespace {
HttpResponse okResp(const std::string& content) {
  HttpResponse r;
  r.ok = true;
  r.httpStatus = 200;
  r.body = "{\"choices\":[{\"message\":{\"reasoning_content\":\"r\","
           "\"content\":" + jsonQuote(content) + "}}]}";
  return r;
}
}  // namespace

TEST(LlmResponse, PassedMismatchFailed) {
  LlmCheckResult r = parseLlmResponse(okResp(
      "{\"passed\": true, \"errors\": [], \"warnings\": [\"w\"], "
      "\"summary\": \"좋음\"}"), "top", "m");
  EXPECT_EQ(r.status, LlmStatus::Passed);
  EXPECT_EQ(r.summary, "좋음");
  LlmCheckResult rb = parseLlmResponse(okResp(
      "{\"passed\": false, \"errors\": [\"width wrong\"], "
      "\"warnings\": [], \"summary\": \"s\"}"), "top", "m");
  EXPECT_EQ(rb.status, LlmStatus::Mismatch);
  EXPECT_EQ(rb.errors.size(), 1u);
  EXPECT_EQ(parseLlmResponse(okResp("no json"), "top", "m").status,
            LlmStatus::Failed);
  HttpResponse down;
  down.error = "connection refused";
  EXPECT_EQ(parseLlmResponse(down, "top", "m").status, LlmStatus::Failed);
}

TEST(LlmChecker, RequestBodyModelListAndChunks) {
  LlmProfile p;
  p.model = "qwen";
  LlmPromptInput in;
  in.moduleName = "top";
  PortInfo port;
  port.direction = "input";
  port.name = "clk";
  port.bitDepth = 1;
  port.widthKnown = true;
  port.comment = "clock";
  in.ports.push_back(port);
  std::string body = buildChatRequestBody(p, in);
  EXPECT_NE(body.find("\"stream\": false"), std::string::npos);
  EXPECT_NE(body.find("\"model\": \"qwen\""), std::string::npos);
  EXPECT_NE(body.find("input|1|clk|clock"), std::string::npos);
  std::string modelBody =
      "{\"data\": [{\"id\": \"a\"}, {\"id\": \"b\"}]}";
  auto models = parseModelList(modelBody);
  EXPECT_EQ(models.size(), 2u);
  EXPECT_EQ(splitPortChunks(in.ports, 6).size(), 1u);
  in.ports.push_back(port);
  EXPECT_EQ(splitPortChunks(in.ports, 14).size(), 2u);
  EXPECT_EQ(authHeaders(p, "").size(), 1u);
  p.needsApiKey = true;
  EXPECT_EQ(authHeaders(p, "k").size(), 2u);
}
