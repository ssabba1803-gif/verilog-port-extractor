#pragma once
#include <cstddef>
#include <string>
#include <vector>

namespace vpe {
struct VerilogIssue {
  int line = 0;
  int column = 0;
  std::string message;
};

std::vector<VerilogIssue> checkVerilogSource(const std::string& text);
void scanIncludeAndKeywords(const std::string& clean,
                            std::vector<VerilogIssue>& out);
void scanSvOperators(const std::string& clean,
                     std::vector<VerilogIssue>& out);
void scanSvPortSyntax(const std::string& clean,
                      std::vector<VerilogIssue>& out);
void addIssueAt(const std::string& clean, size_t pos,
                const std::string& message,
                std::vector<VerilogIssue>& out);
bool verilogIdentStart(char c);
bool verilogIdentPart(char c);
}  // namespace vpe
