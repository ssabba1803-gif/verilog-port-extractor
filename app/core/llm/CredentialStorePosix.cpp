#include "CredentialStore.h"
#ifndef _WIN32
#include <map>

namespace vpe {
namespace {
std::map<std::string, std::string>& memoryStore() {
  static std::map<std::string, std::string> store;
  return store;
}
}  // namespace

// Linux: 세션 메모리에만 보관한다(디스크 평문 저장 금지).
bool saveSecret(const std::string& key, const std::string& value) {
  memoryStore()[key] = value;
  return true;
}

bool loadSecret(const std::string& key, std::string& value) {
  auto it = memoryStore().find(key);
  if (it == memoryStore().end()) { return false; }
  value = it->second;
  return true;
}

bool deleteSecret(const std::string& key) {
  return memoryStore().erase(key) > 0;
}
}  // namespace vpe
#endif
