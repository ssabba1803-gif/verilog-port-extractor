#include "DiffEngine.h"
#include <map>
#include <unordered_map>
#include <unordered_set>
#include "PortsTable.h"
#include "../parser/RangeParser.h"
namespace vpe { namespace {
struct PreviousIndex {
  const std::vector<PreviousPort>& rows;
  std::unordered_map<std::string, size_t> exact, wildcard;
};
PreviousIndex indexPrevious(const std::vector<PreviousPort>& rows) {
  PreviousIndex out{rows, {}, {}};
  for (size_t i = 0; i < rows.size(); ++i) {
    const PreviousPort& q = rows[i];
    auto& index = q.moduleName.empty() ? out.wildcard : out.exact;
    index.emplace(q.moduleName.empty() ? q.name :
        portKey(q.moduleName, q.name), i);
  }
  return out;
}
const PreviousPort* findPrev(const PreviousIndex& index,
                             const ModuleInfo& m, const PortInfo& p) {
  auto exact = index.exact.find(portKey(m.name, p.name));
  auto wildcard = index.wildcard.find(p.name);
  size_t selected = index.rows.size();
  if (exact != index.exact.end()) { selected = exact->second; }
  if (wildcard != index.wildcard.end() && wildcard->second < selected)
    selected = wildcard->second;
  return selected == index.rows.size() ? nullptr : &index.rows[selected];
}
void diffOne(const ModuleInfo& m, const PortInfo& p,
             const PreviousPort* q, DiffOutput& out) {
  if (q == nullptr) {
    out.changes.push_back({m.name, ChangeKind::Added, p.name, "",
        bitDepthText(p), ""});
    return;
  }
  if (trimText(q->direction) != trimText(p.direction)) {
    out.changes.push_back({m.name, ChangeKind::DirectionChanged, p.name,
        q->direction, p.direction, ""});
  }
  if (trimText(q->bitDepth) != bitDepthText(p)) {
    out.changes.push_back({m.name, ChangeKind::WidthChanged, p.name,
        q->bitDepth, bitDepthText(p), ""});
  }
  if (!q->description.empty() &&
      trimText(q->description) != trimText(q->comment)) {
    out.keptDescriptions[portKey(m.name, p.name)] = q->description;
  }
}
}  // namespace
DiffOutput diffAgainstPrevious(const std::vector<PreviousPort>& previous,
                               const std::vector<ModuleInfo>& now) {
  DiffOutput out;
  PreviousIndex index = indexPrevious(previous);
  std::unordered_set<std::string> currentPorts;
  std::unordered_set<std::string> currentNames;
  for (const ModuleInfo& m : now) {
    for (const PortInfo& p : m.ports) {
      currentPorts.insert(portKey(m.name, p.name));
      currentNames.insert(p.name);
      diffOne(m, p, findPrev(index, m, p), out);
    }
  }
  for (const PreviousPort& q : previous) {
    bool stillThere = q.moduleName.empty() ? currentNames.count(q.name) != 0 :
        currentPorts.count(portKey(q.moduleName, q.name)) != 0;
    if (stillThere) { continue; }
    ChangeEntry e;
    e.moduleName = q.moduleName;
    e.kind = ChangeKind::Removed;
    e.portName = q.name;
    e.before = q.direction + " / " + q.bitDepth;
    e.removedDescription = q.description;
    out.changes.push_back(e);
  }
  return out; }
void applyKeptDescriptions(std::vector<ModuleInfo>& modules,
                           const std::map<std::string, std::string>& kept) {
  for (ModuleInfo& m : modules) {
    for (PortInfo& p : m.ports) {
      auto it = kept.find(portKey(m.name, p.name));
      if (it != kept.end()) { p.comment = it->second; }
    }
  }
}
}  // namespace vpe
