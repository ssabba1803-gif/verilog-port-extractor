#include "ClipboardEncoder.h"
#include "FormulaGuard.h"
#include "PortsTable.h"

namespace vpe {
namespace {
std::string cleanCell(const std::string& s) {
  std::string out;
  for (char c : s) {
    if (c == '\t' || c == '\n' || c == '\r') { out.push_back(' '); continue; }
    out.push_back(c);
  }
  return out;
}
}  // namespace

std::string encodePortsTsv(const ModuleInfo& m,
                           const std::vector<int>& rowIndices,
                           bool includeHeader) {
  std::string out;
  if (includeHeader) {
    out += "Direction\tBit Depth\tSignal Name\tDescription\n";
  }
  auto rows = buildPortsRows(m);
  for (size_t i = 0; i < rows.size(); ++i) {
    bool take = rowIndices.empty();
    for (int idx : rowIndices) {
      if (idx >= 0 && static_cast<size_t>(idx) == i) { take = true; }
    }
    if (!take) { continue; }
    const PortsRow& r = rows[i];
    out += cleanCell(r.direction) + "\t" + r.bitDepth + "\t" +
           cleanCell(r.name) + "\t" +
           cleanCell(guardFormula(r.description)) + "\n";
  }
  return out;
}
}  // namespace vpe
