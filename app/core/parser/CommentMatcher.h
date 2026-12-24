#pragma once
#include <string>

namespace vpe {
size_t findLineCommentColumn(const std::string& line);
std::string normalizeComment(const std::string& s);
std::string lineAt(const std::string& text, int lineNumber);
std::string trailingComment(const std::string& text, int lineNumber);
std::string leadingComment(const std::string& text, int lineNumber);
std::string commentForLine(const std::string& text, int lineNumber);
}  // namespace vpe
