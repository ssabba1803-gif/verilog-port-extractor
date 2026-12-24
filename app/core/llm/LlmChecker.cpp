#include "LlmChecker.h"
#include "../types/LlmCheckResult.h"
#include "LlmChunker.h"
#include "LlmResponse.h"
#include "UrlHost.h"

namespace vpe {
namespace {
bool cancelRequested(const std::atomic<bool>* cancel) {
  return cancel != nullptr && cancel->load();
}

LlmCheckResult stoppedResult(const std::string& moduleName,
                             const std::string& model) {
  LlmCheckResult r;
  r.moduleName = moduleName;
  r.model = model;
  r.status = LlmStatus::Skipped;
  r.detail = "사용자 취소로 중단";
  return r;
}
}  // namespace

std::vector<std::string> authHeaders(const LlmProfile& profile,
                                     const std::string& apiKey) {
  std::vector<std::string> h = {"Content-Type: application/json"};
  if (profile.needsApiKey && !apiKey.empty()) {
    h.push_back("Authorization: Bearer " + apiKey);
  }
  return h;
}

LlmCheckResult runLlmCheck(LlmTransport& transport,
                           const LlmProfile& profile,
                           const std::string& apiKey,
                           const LlmPromptInput& input,
                           size_t maxChars,
                           const std::atomic<bool>* cancel) {
  LlmCheckResult merged;
  merged.moduleName = input.moduleName;
  merged.model = profile.model;
  merged.status = LlmStatus::Passed;
  auto chunks = splitPortChunks(input.ports, maxChars);
  if (chunks.empty()) { chunks.push_back({}); }
  for (size_t i = 0; i < chunks.size(); ++i) {
    if (cancelRequested(cancel)) {
      return stoppedResult(input.moduleName, profile.model);
    }
    LlmPromptInput part = input;
    part.ports = chunks[i];
    part.partial = chunks.size() > 1;
    std::string req = buildChatRequestBody(profile, part);
    HttpResponse resp = transport.postJson(
        profile.baseUrl + "/chat/completions", req,
        authHeaders(profile, apiKey), clampTimeoutSec(profile.timeoutSec));
    if (cancelRequested(cancel)) {
      return stoppedResult(input.moduleName, profile.model);
    }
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
