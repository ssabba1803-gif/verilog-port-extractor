#pragma once
#include <map>
#include <string>
#include <vector>
#include "ChangeEntry.h"
#include "Diagnostic.h"
#include "ExtractConfig.h"
#include "ModuleInfo.h"

namespace vpe {
struct OutputPaths {
  std::string xlsx;
  std::string report;
  std::string xlsxBackup;
  std::string reportBackup;
};

struct ExtractResult {
  std::string status = "error";  // ok | warning | error
  std::vector<ModuleInfo> modules;
  std::vector<std::string> selectionReasons;
  std::vector<Diagnostic> diagnostics;
  std::vector<ChangeEntry> changes;
  std::vector<std::string> definesUsed;
  std::map<std::string, long long> recomputedValues;
  std::map<std::string, std::string> keptDescriptions;
  std::vector<std::string> candidateModules;
  bool needsModuleChoice = false;
  OutputPaths outputs;
  std::string parserVersion;
  std::string inputFile;
  std::string generatedAt;
  std::string previousReadError;
  bool saved = false;
  int moduleCountFound = 0;
};
}  // namespace vpe
