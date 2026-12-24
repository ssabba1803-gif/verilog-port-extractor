#pragma once
#include <string>
#include <vector>
#include "ReportBuilder.h"

namespace vpe {
bool writeReportText(const std::string& path,
                     const std::vector<ReportRow>& rows);
}  // namespace vpe
