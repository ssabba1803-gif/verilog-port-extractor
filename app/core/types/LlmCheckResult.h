#pragma once
#include <string>
#include <vector>

namespace vpe {
enum class LlmStatus { Skipped, Checking, Passed, Mismatch, Failed };

struct LlmCheckResult {
  std::string moduleName;
  LlmStatus status = LlmStatus::Skipped;
  std::vector<std::string> errors;
  std::vector<std::string> warnings;
  std::string summary;
  std::string model;
  std::string detail;
};
}  // namespace vpe
