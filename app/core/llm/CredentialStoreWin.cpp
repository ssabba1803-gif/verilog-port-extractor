#include "CredentialStore.h"
#ifdef _WIN32
#include <windows.h>
#include <wincred.h>

namespace vpe {
namespace {
std::wstring widen(const std::string& s) {
  if (s.empty()) { return {}; }
  int n = MultiByteToWideChar(CP_UTF8, 0, s.data(),
                              static_cast<int>(s.size()), nullptr, 0);
  if (n <= 0) { return {}; }
  std::wstring w(static_cast<size_t>(n), L'\0');
  MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()),
                      w.data(), n);
  return w;
}

std::string narrow(const std::wstring& w) {
  if (w.empty()) { return {}; }
  int n = WideCharToMultiByte(CP_UTF8, 0, w.data(),
                              static_cast<int>(w.size()), nullptr, 0,
                              nullptr, nullptr);
  if (n <= 0) { return {}; }
  std::string s(static_cast<size_t>(n), '\0');
  WideCharToMultiByte(CP_UTF8, 0, w.data(), static_cast<int>(w.size()),
                      s.data(), n, nullptr, nullptr);
  return s;
}

std::wstring targetName(const std::string& key) {
  return L"VPE_LLM_" + widen(key);
}
}  // namespace

bool saveSecret(const std::string& key, const std::string& value) {
  std::wstring target = targetName(key);
  std::wstring blob = widen(value);
  const size_t blobBytes = blob.size() * sizeof(wchar_t);
  if (blobBytes > CRED_MAX_CREDENTIAL_BLOB_SIZE) { return false; }
  CREDENTIALW cred{};
  cred.Type = CRED_TYPE_GENERIC;
  cred.TargetName = target.data();
  cred.CredentialBlobSize = static_cast<DWORD>(blobBytes);
  cred.CredentialBlob = reinterpret_cast<LPBYTE>(blob.data());
  cred.Persist = CRED_PERSIST_LOCAL_MACHINE;
  cred.UserName = const_cast<LPWSTR>(L"vpe");
  return CredWriteW(&cred, 0) == TRUE;
}

bool loadSecret(const std::string& key, std::string& value) {
  std::wstring target = targetName(key);
  CREDENTIALW* cred = nullptr;
  if (!CredReadW(target.c_str(), CRED_TYPE_GENERIC, 0, &cred)) {
    return false;
  }
  const wchar_t* data = reinterpret_cast<const wchar_t*>(
      cred->CredentialBlob);
  std::wstring blob(data,
      cred->CredentialBlobSize / sizeof(wchar_t));
  value = narrow(blob);
  CredFree(cred);
  return true;
}

bool deleteSecret(const std::string& key) {
  std::wstring target = targetName(key);
  return CredDeleteW(target.c_str(), CRED_TYPE_GENERIC, 0) == TRUE;
}
}  // namespace vpe
#endif
