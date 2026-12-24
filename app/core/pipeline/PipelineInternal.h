#pragma once
#include <map>
#include <string>
#include <vector>
#include "../reader/InputPreparer.h"
#include "../file_guard/BackupPlanner.h"
#include "../types/ExtractResult.h"

namespace vpe {
namespace pipeline {
std::string mapToOriginal(const PreparedInputs& prep,
                          const std::string& tempFile);
std::string sourceTextFor(const PreparedInputs& prep,
                          const std::string& origPath,
                          const std::string& tempPath);
std::map<std::string, long long> defineInts(
    const std::map<std::string, std::string>& defines);
std::vector<std::string> collectUsedDefines(
    const std::map<std::string, std::string>& defines,
    const PreparedInputs& prep);
void addError(ExtractResult& res, const std::string& stage,
              const std::string& file, const std::string& msg,
              const std::string& hint = "");
bool hasErrors(const ExtractResult& res);
void finishStatus(ExtractResult& res);
void fillModules(const ExtractConfig& cfg, const PreparedInputs& prep,
                 FrontendResult& fr, ExtractResult& res);
void extractSelected(const ExtractConfig& cfg, const PreparedInputs& prep,
                     FrontendResult& fr, ExtractResult& res);
void validateAndDiff(const ExtractConfig& cfg,
                     const PreparedInputs& prep, ExtractResult& res);
std::string outDirOf(const ExtractConfig& cfg, const std::string& input);
bool commitPlan(const OutputPlan& plan, std::string& error);
std::string rollbackExcel(const OutputPlan& xp, bool& restored);
bool writePair(const std::string& xlsxTemp, const std::string& txtTemp,
               const ExtractConfig& cfg, const ExtractResult& res,
               std::string& error);
}  // namespace pipeline
}  // namespace vpe
