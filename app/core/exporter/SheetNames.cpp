#include "SheetNames.h"
#include <set>
#include <string>
#include <cctype>
#include <filesystem>
#include "../file_guard/PathUtil.h"

namespace vpe {
namespace {
std::string lower(std::string s) {
  for (char& c : s) {
    c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
  }
  return s;
}

std::string sanitize(const std::string& s) {
  std::string out;
  for (char c : s) {
    bool bad = c == '[' || c == ']' || c == ':' || c == '*' || c == '?' ||
               c == '/' || c == '\\';
    out.push_back(bad ? '_' : c);
  }
  return out;
}
}  // namespace

std::string outputBaseName(const std::string& inputPath) {
  std::filesystem::path p = pathFromUtf8(inputPath);
  return pathToUtf8(p.stem()) + "_ports";
}

std::string fitSheetName(const std::string& raw,
                         std::set<std::string>& used) {
  std::string base = sanitize(raw);
  for (int n = 0; ; ++n) {
    std::string suffix = (n == 0) ? "" : "_" + std::to_string(n + 1);
    if (suffix.size() >= 31) { continue; }
    size_t maxBase = 31 - suffix.size();
    std::string head =
        base.size() > maxBase ? base.substr(0, maxBase) : base;
    std::string cand = head + suffix;
    std::string key = lower(cand);
    if (used.count(key) != 0) { continue; }
    used.insert(key);
    return cand;
  }
}

std::vector<std::string> makePortsSheetNames(
    const std::vector<std::string>& modules) {
  std::set<std::string> used = {"details", "report", "changes"};
  std::vector<std::string> out;
  if (modules.size() == 1) {
    out.push_back(fitSheetName("Ports", used));
    return out;
  }
  for (const std::string& m : modules) {
    out.push_back(fitSheetName("Ports_" + m, used));
  }
  return out;
}
}  // namespace vpe
