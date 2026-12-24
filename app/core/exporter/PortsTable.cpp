#include "PortsTable.h"
#include <exception>
#include <string>

namespace vpe {
std::string bitDepthText(const PortInfo& p) {
  if (p.widthKnown) { return std::to_string(p.bitDepth); }
  if (!p.widthExpr.empty()) { return p.widthExpr; }
  return "unknown";
}

bool parseDoubleStrict(const std::string& s, double& out) {
  try {
    size_t used = 0;
    const double v = std::stod(s, &used);
    if (used != s.size()) { return false; }
    out = v;
    return true;
  } catch (const std::exception&) {
    return false;
  }
}

bool isNumericText(const std::string& s) {
  if (s.empty()) { return false; }
  size_t i = (s[0] == '-') ? 1 : 0;
  if (i >= s.size()) { return false; }
  for (; i < s.size(); ++i) {
    if (s[i] < '0' || s[i] > '9') { return false; }
  }
  return true;
}

std::vector<PortsRow> buildPortsRows(const ModuleInfo& m) {
  std::vector<PortsRow> out;
  for (const PortInfo& p : m.ports) {
    PortsRow r;
    r.direction = p.direction;
    r.bitDepth = bitDepthText(p);
    r.name = p.name;
    out.push_back(r);
  }
  return out;
}

std::vector<DetailsRow> buildDetailsRows(
    const std::vector<ModuleInfo>& modules) {
  std::vector<DetailsRow> out;
  for (const ModuleInfo& m : modules) {
    for (const PortInfo& p : m.ports) {
      DetailsRow r;
      r.moduleName = p.moduleName;
      r.sourceFile = p.sourceFile;
      r.sourceLine = std::to_string(p.sourceLine);
      r.direction = p.direction;
      r.bitDepth = bitDepthText(p);
      r.signalName = p.name;
      r.declaration = p.declaration;
      r.range = p.range;
      r.array = p.array;
      r.dataType = p.dataType;
      r.parseStatus = p.parseStatus;
      r.warning = p.warning;
      r.comment = p.comment;
      out.push_back(r);
    }
  }
  return out;
}
}  // namespace vpe
