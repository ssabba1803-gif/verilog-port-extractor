#pragma once
#include <string>
#include <vector>
#include "../types/ModuleInfo.h"

namespace vpe {
// 3열(방향·비트 폭·신호 이름) TSV. rowIndices가 비면 전체 행을 내보낸다.
std::string encodePortsTsv(const ModuleInfo& m,
                           const std::vector<int>& rowIndices,
                           bool includeHeader);
// 같은 3열을 인라인 CSS 표 HTML로 내보낸다(Excel/Word/Outlook/Notion 붙여넣기).
std::string encodeHtmlTable(const ModuleInfo& m,
                            const std::vector<int>& rowIndices,
                            bool includeHeader);
}  // namespace vpe
