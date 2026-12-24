#include "ProfileStore.h"
#include <string>
#include "../file_guard/TextFile.h"
#include "JsonParser.h"
#include "JsonWriter.h"
#include "UrlHost.h"

namespace vpe {
namespace {
LlmProfile fromJson(const JsonValue& v) {
  LlmProfile p;
  p.name = v.find("name") ? v.find("name")->str() : "";
  p.baseUrl = v.find("baseUrl") ? v.find("baseUrl")->str() : "";
  p.model = v.find("model") ? v.find("model")->str() : "";
  p.needsApiKey = v.find("needsApiKey") ? v.find("needsApiKey")->flag()
                                        : false;
  p.allowRemote = v.find("allowRemote") ? v.find("allowRemote")->flag()
                                        : false;
  p.timeoutSec = v.find("timeoutSec")
      ? clampTimeoutSec(static_cast<int>(v.find("timeoutSec")->number))
      : 300;
  return p;
}

std::string toJson(const LlmProfile& p) {
  // API 키는 설정 파일에 평문으로 두지 않는다(자격 증명 관리자 보관).
  return "    {\"name\": " + jsonQuote(p.name) +
         ", \"baseUrl\": " + jsonQuote(p.baseUrl) +
         ", \"model\": " + jsonQuote(p.model) +
         ", \"needsApiKey\": " + (p.needsApiKey ? "true" : "false") +
         ", \"allowRemote\": " + (p.allowRemote ? "true" : "false") +
         ", \"timeoutSec\": " + std::to_string(clampTimeoutSec(p.timeoutSec)) +
         "}";
}
}  // namespace

std::vector<LlmProfile> loadProfiles(const std::string& path) {
  std::string text;
  if (!readAllBytes(path, text)) { return defaultProfiles(); }
  auto doc = parseJson(text);
  if (!doc.has_value()) { return defaultProfiles(); }
  std::vector<LlmProfile> out;
  const JsonValue* arr = doc->find("profiles");
  if (arr == nullptr) { return defaultProfiles(); }
  for (const JsonValue& item : arr->items) {
    LlmProfile p = fromJson(item);
#ifdef VPE_COMPANY_PC
    if (p.allowRemote) { continue; }
#endif
    out.push_back(p);
  }
  return out;
}

bool saveProfiles(const std::string& path,
                  const std::vector<LlmProfile>& profiles) {
  std::string text = "{\n  \"profiles\": [\n";
  for (size_t i = 0; i < profiles.size(); ++i) {
    text += toJson(profiles[i]);
    text += (i + 1 < profiles.size()) ? ",\n" : "\n";
  }
  text += "  ]\n}\n";
  return writeAllBytes(path, text);
}
}  // namespace vpe
