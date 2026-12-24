#include "JsonParser.h"
#include "LlmChecker.h"
#include "UrlHost.h"

namespace vpe {
HttpResponse testProfileConnection(LlmTransport& transport,
                                   const LlmProfile& profile,
                                   const std::string& apiKey) {
  return transport.get(profile.baseUrl + "/models",
                       authHeaders(profile, apiKey),
                       clampTimeoutSec(profile.timeoutSec));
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
}  // namespace vpe
