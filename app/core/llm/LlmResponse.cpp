#include "LlmResponse.h"
#include "JsonParser.h"
#include "LlmThinkStripper.h"

namespace vpe {
namespace {
void addStrings(const JsonValue* arr, std::vector<std::string>& out) {
  if (arr == nullptr) { return; }
  for (const JsonValue& v : arr->items) { out.push_back(v.str()); }
}

LlmCheckResult failed(const std::string& module, const std::string& model,
                      const std::string& detail) {
  LlmCheckResult r;
  r.moduleName = module;
  r.model = model;
  r.status = LlmStatus::Failed;
  r.detail = detail;
  return r;
}
}  // namespace

std::string extractMessageContent(const std::string& body) {
  auto doc = parseJson(body);
  if (!doc.has_value()) { return ""; }
  const JsonValue* choices = doc->find("choices");
  if (choices == nullptr || choices->items.empty()) { return ""; }
  const JsonValue* msg = choices->items[0].find("message");
  if (msg == nullptr) { return ""; }
  const JsonValue* content = msg->find("content");
  if (content == nullptr) { return ""; }
  return content->str();
}

LlmCheckResult parseLlmResponse(const HttpResponse& resp,
                                const std::string& moduleName,
                                const std::string& model) {
  if (!resp.ok) {
    return failed(moduleName, model, "LLM 호출 실패: " + resp.error);
  }
  std::string content = extractMessageContent(resp.body);
  if (content.empty()) { content = resp.body; }
  std::string json = extractJsonObject(stripThinking(content));
  if (json.empty()) {
    return failed(moduleName, model, "응답에서 JSON을 찾지 못함");
  }
  auto doc = parseJson(json);
  if (!doc.has_value()) {
    return failed(moduleName, model, "LLM 응답 JSON 형식 오류");
  }
  const JsonValue* passed = doc->find("passed");
  if (passed == nullptr) {
    return failed(moduleName, model, "LLM 응답에 passed 없음");
  }
  LlmCheckResult r;
  r.moduleName = moduleName;
  r.model = model;
  r.summary = doc->find("summary") ? doc->find("summary")->str() : "";
  addStrings(doc->find("errors"), r.errors);
  addStrings(doc->find("warnings"), r.warnings);
  bool ok = passed->flag(false) && r.errors.empty();
  r.status = ok ? LlmStatus::Passed : LlmStatus::Mismatch;
  return r;
}
}  // namespace vpe
