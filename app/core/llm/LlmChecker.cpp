#include "LlmChecker.h"
#include "../types/LlmCheckResult.h"
#include "JsonParser.h"
#include "LlmChunker.h"
#include "LlmResponse.h"

namespace vpe {
std::vector<std::string> authHeaders(const LlmProfile& profile,
                                     const std::string& apiKey) {
  std::vector<std::string> h = {"Content-Type: application/json"};
  if (profile.needsApiKey && !apiKey.empty()) {
    h.push_back("Authorization: Bearer " + apiKey);
  }
  return h;
}

HttpResponse testProfileConnection(LlmTransport& transport,
                                   const LlmProfile& profile,
                                   const std::string& apiKey) {
  return transport.get(profile.baseUrl + "/models",
                       authHeaders(profile, apiKey), profile.timeoutSec);
}

std::vector<std::string> parseModelList(const std::string& body) {
  std::vector<std::string> out;
  auto doc = parseJson(body);
  if (!doc.has_value()) { return out; }
  const JsonValue* data = doc->find("data");
  if (data == nullptr) { return out; }
  for (const JsonValue& item : data->items) {
    const JsonValue* id = item.find("id");
    if (id == nullptr) { continue; }
    out.push_back(id->str());
  }
  return out;
}

LlmCheckResult runLlmCheck(LlmTransport& transport,
                           const LlmProfile& profile,
                           const std::string& apiKey,
                           const LlmPromptInput& input,
                           size_t maxChars) {
  LlmCheckResult merged;
  merged.moduleName = input.moduleName;
  merged.model = profile.model;
  merged.status = LlmStatus::Passed;
  auto chunks = splitPortChunks(input.ports, maxChars);
  if (chunks.empty()) { chunks.push_back({}); }
  for (size_t i = 0; i < chunks.size(); ++i) {
    LlmPromptInput part = input;
    part.ports = chunks[i];
    part.partial = chunks.size() > 1;
    std::string req = buildChatRequestBody(profile, part);
    HttpResponse resp = transport.postJson(
        profile.baseUrl + "/chat/completions", req,
        authHeaders(profile, apiKey), profile.timeoutSec);
    LlmCheckResult r = parseLlmResponse(resp, input.moduleName,
                                        profile.model);
    for (const auto& e : r.errors) { merged.errors.push_back(e); }
    for (const auto& w : r.warnings) { merged.warnings.push_back(w); }
    if (r.status == LlmStatus::Failed) {
      merged.status = LlmStatus::Failed;
      merged.detail = r.detail;
      return merged;
    }
    if (r.status == LlmStatus::Mismatch) {
      merged.status = LlmStatus::Mismatch;
    }
    if (merged.summary.empty()) { merged.summary = r.summary; }
  }
  return merged;
}
}  // namespace vpe
