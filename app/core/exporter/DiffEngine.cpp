#include "DiffEngine.h"
#include <map>
#include <string>
#include <vector>
#include "PortsTable.h"
#include "../parser/RangeParser.h"

namespace vpe {
namespace {
const PreviousPort* findPrev(const std::vector<PreviousPort>& prev,
                             const ModuleInfo& m, const PortInfo& p) {
  for (const PreviousPort& q : prev) {
    if (q.name != p.name) { continue; }
    bool sameModule = q.moduleName == m.name;
    bool wildcard = q.moduleName.empty();
    if (sameModule || wildcard) { return &q; }
  }
  return nullptr;
}

bool wasEdited(const PreviousPort& q) {
  if (q.description.empty()) { return false; }
  return trimText(q.description) != trimText(q.comment);
}

void diffOne(const ModuleInfo& m, const PortInfo& p,
             const PreviousPort* q, DiffOutput& out) {
  if (q == nullptr) {
    out.changes.push_back({m.name, ChangeKind::Added, p.name, "", 
        bitDepthText(p), ""});
    return;
  }
  if (trimText(q.direction) != trimText(p.direction)) {
    out.changes.push_back({m.name, ChangeKind::DirectionChanged, p.name,
        q.direction, p.direction, ""});
  }
  std::string w = bitDepthText(p);
  if (trimText(q.bitDepth) != w) {
    out.changes.push_back({m.name, ChangeKind::WidthChanged, p.name,
        q.bitDepth, w, ""});
  }
  if (!wasEdited(*q)) { return; }
  out.keptDescriptions[portKey(m.name, p.name)] = q.description;
}
}  // namespace

DiffOutput diffAgainstPrevious(
    const std::vector<PreviousPort>& previous,
    const std::vector<ModuleInfo>& now) {
  DiffOutput out;
  for (const ModuleInfo& m : now) {
    for (const PortInfo& p : m.ports) {
      diffOne(m, p, findPrev(previous, m, p), out);
    }
  }
  for (const PreviousPort& q : previous) {
    bool stillThere = false;
    for (const ModuleInfo& m : now) {
      for (const PortInfo& p : m.ports) {
        if (p.name == q.name && (q.moduleName.empty() ||
                                 q.moduleName == m.name)) {
          stillThere = true;
        }
      }
    }
    if (stillThere) { continue; }
    ChangeEntry e;
    e.moduleName = q.moduleName;
    e.kind = ChangeKind::Removed;
    e.portName = q.name;
    e.before = q.direction + " / " + q.bitDepth;
    e.removedDescription = q.description;
    out.changes.push_back(e);
  }
  return out;
}

void applyKeptDescriptions(
    std::vector<ModuleInfo>& modules,
    const std::map<std::string, std::string>& kept) {
  for (ModuleInfo& m : modules) {
    for (PortInfo& p : m.ports) {
      auto it = kept.find(portKey(m.name, p.name));
      if (it == kept.end()) { continue; }
      p.comment = it->second;
    }
  }
}
}  // namespace vpe
