#include "FileListParser.h"
#include <cctype>
#include <filesystem>
#include <map>

namespace vpe {
namespace fs = std::filesystem;
namespace {
bool isSpace(char ch) {
  return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}
std::string stripComment(const std::string& line) {
  bool quoted = false;
  for (size_t i = 0; i < line.size(); ++i) {
    if (line[i] == '"') { quoted = !quoted; continue; }
    bool slash = !quoted && line.compare(i, 2, "//") == 0;
    if (slash) { return line.substr(0, i); }
  }
  return line;
}
void pushToken(std::vector<std::string>& out, std::string& cur) {
  if (cur.empty()) { return; }
  out.push_back(cur);
  cur.clear();
}
std::vector<std::string> splitTokens(const std::string& line) {
  std::vector<std::string> out;
  std::string cur;
  bool quoted = false;
  for (char ch : line) {
    if (ch == '"') { quoted = !quoted; continue; }
    if (!quoted && isSpace(ch)) { pushToken(out, cur); continue; }
    cur.push_back(ch);
  }
  pushToken(out, cur);
  return out;
}
std::vector<std::string> splitPlus(const std::string& s) {
  std::vector<std::string> out;
  std::string cur;
  for (char ch : s) {
    if (ch == '+') { pushToken(out, cur); continue; }
    cur.push_back(ch);
  }
  pushToken(out, cur);
  return out;
}
void addDefineItem(std::map<std::string, std::string>& defines,
                   const std::string& d) {
  size_t eq = d.find('=');
  if (eq == std::string::npos) { defines[d] = "1"; return; }
  defines[d.substr(0, eq)] = d.substr(eq + 1);
}
std::string resolve(const fs::path& base, const std::string& rel) {
  fs::path p(rel);
  if (p.is_absolute()) { return p.lexically_normal().string(); }
  return (base / p).lexically_normal().string();
}
}  // namespace

FileListResult parseFileList(const std::string& listPath,
                             const std::string& text) {
  FileListResult res;
  fs::path base = fs::path(listPath).parent_path();
  size_t start = 0;
  while (start <= text.size()) {
    size_t nl = text.find('\n', start);
    std::string line = text.substr(start, nl - start);
    for (const std::string& tok : splitTokens(stripComment(line))) {
      if (tok.rfind("+incdir+", 0) == 0) {
        for (const auto& d : splitPlus(tok.substr(8))) {
          res.includeDirs.push_back(resolve(base, d));
        }
        continue;
      }
      if (tok.rfind("+define+", 0) == 0) {
        for (const auto& d : splitPlus(tok.substr(8))) {
          addDefineItem(res.defines, d);
        }
        continue;
      }
      if (tok[0] == '+') { continue; }
      res.files.push_back(resolve(base, tok));
    }
    if (nl == std::string::npos) { break; }
    start = nl + 1;
  }
  return res;
}
}  // namespace vpe
