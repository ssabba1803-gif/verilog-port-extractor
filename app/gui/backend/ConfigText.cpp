#include "ConfigText.h"

namespace vpe {
std::vector<std::string> splitItemLines(const QString& text) {
  QString norm = text;
  norm.replace(';', '\n');
  norm.replace('\r', '\n');
  std::vector<std::string> out;
  for (const QString& line : norm.split('\n', Qt::SkipEmptyParts)) {
    std::string s = line.trimmed().toStdString();
    if (!s.empty()) { out.push_back(s); }
  }
  return out;
}

std::map<std::string, std::string> parseDefineItems(const QString& text) {
  std::map<std::string, std::string> out;
  for (const std::string& item : splitItemLines(text)) {
    size_t eq = item.find('=');
    if (eq == std::string::npos) { out[item] = "1"; continue; }
    out[item.substr(0, eq)] = item.substr(eq + 1);
  }
  return out;
}

std::map<std::string, long long> parseParamItems(const QString& text) {
  std::map<std::string, long long> out;
  for (const std::string& item : splitItemLines(text)) {
    size_t eq = item.find('=');
    if (eq == std::string::npos) { continue; }
    std::string key = item.substr(0, eq);
    std::string val = item.substr(eq + 1);
    try {
      size_t used = 0;
      long long v = std::stoll(val, &used, 0);
      if (used == val.size()) { out[key] = v; }
    } catch (...) {}
  }
  return out;
}

std::vector<std::string> toStringVector(const QStringList& list) {
  std::vector<std::string> out;
  for (const QString& s : list) { out.push_back(s.toStdString()); }
  return out;
}
}  // namespace vpe
