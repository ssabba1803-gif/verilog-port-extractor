#pragma once
#include <vector>
#include "../types/ChangeEntry.h"
#include "../types/ModuleInfo.h"
#include "ReportBuilder.h"

namespace vpe {
struct ExcelBook {
  std::vector<ModuleInfo> modules;
  std::vector<ChangeEntry> changes;
  std::vector<ReportRow> reportRows;
};
}  // namespace vpe
