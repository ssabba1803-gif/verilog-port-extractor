#pragma once
#include <map>
#include <string>
#include <vector>
#include "../types/Diagnostic.h"
#include "../types/ExtractConfig.h"
#include "SourceReader.h"

namespace vpe {
struct PreparedInputs {
  bool ok = true;
  std::vector<SourceText> sources;
  std::vector<std::string> utf8Files;
  std::map<std::string, std::string> defines;
  std::map<std::string, std::string> utf8ToOriginal;
  std::string tempDir;
  std::vector<Diagnostic> diagnostics;
};

PreparedInputs prepareInputs(const ExtractConfig& cfg,
                             const std::string& tempRoot);
void cleanupPrepared(const PreparedInputs& prep);
}  // namespace vpe
