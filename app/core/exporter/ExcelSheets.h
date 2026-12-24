#pragma once
#include <string>
#include "ExcelBook.h"

#ifdef VPE_HAS_XLSXWRITER
#include <xlsxwriter.h>

namespace vpe {
void writePortsSheet(lxw_workbook* wb, const std::string& name,
                     const ModuleInfo& module);
void writeDetailsSheet(lxw_workbook* wb, const ExcelBook& book);
void writeReportSheet(lxw_workbook* wb, const ExcelBook& book);
void writeChangesSheet(lxw_workbook* wb, const ExcelBook& book);
}  // namespace vpe
#endif
