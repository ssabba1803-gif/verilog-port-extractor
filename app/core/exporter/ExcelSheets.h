#pragma once
#include <string>
#include "ExcelBook.h"

#ifdef VPE_HAS_XLSXWRITER
#include <xlsxwriter.h>

namespace vpe {
lxw_error writePortsSheet(lxw_workbook* wb, const std::string& name,
                          const ModuleInfo& module);
lxw_error writeDetailsSheet(lxw_workbook* wb, const ExcelBook& book);
lxw_error writeReportSheet(lxw_workbook* wb, const ExcelBook& book);
lxw_error writeChangesSheet(lxw_workbook* wb, const ExcelBook& book);
}  // namespace vpe
#endif
