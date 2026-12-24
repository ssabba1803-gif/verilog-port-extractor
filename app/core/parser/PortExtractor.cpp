#include "PortExtractor.h"
#include <map>
#include <string>
#include "CommentMatcher.h"
#include "WidthCalculator.h"

namespace vpe {
namespace {
void applyWidth(PortInfo& p, const WidthResult& w, const RawPort& rp) {
  p.widthState = w.state;
  p.widthKnown = (w.state == WidthState::Resolved);
  if (p.widthKnown) {
    p.bitDepth = static_cast<int>(w.value);
    p.parseStatus = "ok";
    return;
  }
  p.bitDepth = 0;
  p.widthExpr = w.widthText;
  p.warning = w.reason;
  if (rp.isInterface) {
    p.direction = "interface";
    p.dataType = rp.interfaceName;
  }
  if (!rp.evalNote.empty()) { p.warning += " (" + rp.evalNote + ")"; }
  if (w.state == WidthState::Invalid) {
    p.parseStatus = "error";
    return;
  }
  p.parseStatus = "unknown";
}
}  // namespace

ModuleInfo extractModulePorts(const RawModule& raw,
    const std::string& sourceText,
    const std::map<std::string, long long>& parameterOverrides,
    const std::map<std::string, long long>& defineInts,
    const std::string& selectionReason) {
  ModuleInfo info;
  info.name = raw.name;
  info.sourceFile = raw.sourceFile;
  info.sourceLine = raw.sourceLine;
  info.selectionReason = selectionReason;
  std::map<std::string, long long> params = raw.parameters;
  for (const auto& kv : parameterOverrides) { params[kv.first] = kv.second; }
  for (const RawPort& rp : raw.ports) {
    PortInfo p;
    p.moduleName = raw.name;
    p.name = rp.name;
    p.direction = rp.direction;
    p.sourceFile = raw.sourceFile;
    p.sourceLine = rp.sourceLine;
    p.declaration = rp.declaration;
    p.range = rp.rangeText;
    p.array = rp.arrayText;
    p.dataType = rp.dataType;
    p.comment = commentForLine(sourceText, rp.sourceLine);
    WidthResult w = computeWidth(rp, params, defineInts);
    applyWidth(p, w, rp);
    info.ports.push_back(p);
  }
  return info;
}
}  // namespace vpe
