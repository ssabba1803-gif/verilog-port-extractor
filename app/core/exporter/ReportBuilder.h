#pragma once
#include <string>
#include <vector>
#include "../types/ExtractConfig.h"
#include "../types/ExtractResult.h"

namespace vpe {
struct ReportRow {
  std::string item;
  std::string value;
};

std::vector<ReportRow> buildReportRows(const ExtractResult& result,
                                       const ExtractConfig& config,
                                       const std::string& generatedAt);
}  // namespace vpe
