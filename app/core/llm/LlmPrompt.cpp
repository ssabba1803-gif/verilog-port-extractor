#include "LlmPrompt.h"
#include <map>
#include <string>
#include <vector>
#include "JsonWriter.h"
#include "PortsText.h"

namespace vpe {
namespace {
std::string systemText() {
  return "You review extracted Verilog module ports. Reply with JSON only: "
         "{\"passed\": true|false, \"errors\": [], \"warnings\": [], "
         "\"summary\": \"...\"}. Do not change values.";
}

std::string userText(const LlmPromptInput& in) {
  std::string s = "모듈: " + in.moduleName + "\n";
  if (in.partial) { s += "(포트가 많아 나눈 일부 묶음)\n"; }
  s += "포트 목록(Direction|Bit Depth|Signal Name|Description):\n";
  s += portsAsLines(in.ports);
  for (const auto& kv : in.params) {
    s += "parameter " + kv.first + "=" + std::to_string(kv.second) + "\n";
  }
  for (const std::string& w : in.warnings) { s += "경고: " + w + "\n"; }
  s += "추출 결과를 점검해 JSON만 답하세요.";
  return s;
}
}  // namespace

std::string buildChatRequestBody(const LlmProfile& profile,
                                 const LlmPromptInput& input) {
  // stream:false 로 한 번에 받는다.
  return "{\"model\": " + jsonQuote(profile.model) +
         ", \"stream\": false, \"temperature\": 0, \"messages\": [" +
         "{\"role\": \"system\", \"content\": " + jsonQuote(systemText()) +
         "}, {\"role\": \"user\", \"content\": " +
         jsonQuote(userText(input)) + "}]}";
}
}  // namespace vpe
