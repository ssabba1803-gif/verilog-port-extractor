#pragma once
#include <QString>
#include <QStringList>
#include <map>
#include <string>
#include <vector>

namespace vpe {
std::vector<std::string> splitItemLines(const QString& text);
std::map<std::string, std::string> parseDefineItems(const QString& text);
std::map<std::string, long long> parseParamItems(const QString& text);
std::vector<std::string> toStringVector(const QStringList& list);
}  // namespace vpe
