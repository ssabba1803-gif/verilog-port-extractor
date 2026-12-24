#pragma once
#include <map>
#include <string>
#include <vector>
#include "../types/RawModule.h"

namespace vpe {
struct RawDiagnostic {
  std::string code;
  std::string file;
  int line = 0;
  int column = 0;
  std::string message;
  bool isWarning = false;
};

struct FrontendOptions {
  std::vector<std::string> utf8Files;
  std::vector<std::string> includeDirs;
  std::map<std::string, std::string> defines;
  std::string topModule;
};

struct FrontendResult {
  bool ok = false;
  bool slangLinked = false;
  std::vector<RawModule> modules;
  std::vector<RawDiagnostic> diagnostics;
  std::string parserVersion;
  std::string fatalError;
};

class Frontend {
 public:
  virtual ~Frontend() = default;
  virtual FrontendResult run(const FrontendOptions& opts) = 0;
};
}  // namespace vpe
