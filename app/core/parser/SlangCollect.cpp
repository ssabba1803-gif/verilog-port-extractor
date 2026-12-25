#include <map>
#include <set>
#include "SlangCollectInternal.h"

#ifdef VPE_HAS_SLANG
#include <slang/ast/ASTVisitor.h>
#include <slang/diagnostics/AllDiags.h>

namespace vpe {
namespace {
using namespace slang;

struct InstanceCollector
    : public ast::ASTVisitor<InstanceCollector, false, false> {
  const SourceManager& sm;
  std::map<std::string, RawModule>& byName;
  std::set<std::string> visited;
  bool asChild = false;

  InstanceCollector(const SourceManager& sm_,
                    std::map<std::string, RawModule>& byName_)
      : sm(sm_), byName(byName_) {}

  void handle(const ast::InstanceSymbol& inst) {
    const std::string name(inst.getDefinition().name);
    const bool fresh = byName.count(name) == 0;
    if (fresh) {
      RawModule m;
      m.name = name;
      m.sourceFile = std::string(sm.getFileName(inst.location));
      m.sourceLine = static_cast<int>(sm.getLineNumber(inst.location));
      m.instantiatedByOther = false;
      slangdetail::collectOne(inst, sm, m);
      byName[name] = m;
    }
    if (asChild) { byName[name].instantiatedByOther = true; }
    if (!visited.insert(name).second) { return; }
    const bool prev = asChild;
    asChild = true;
    visitDefault(inst);
    asChild = prev;
  }
};
}  // namespace

void collectFromCompilation(slang::ast::Compilation& comp,
                            FrontendResult& res) {
  using namespace slang;
  const SourceManager* smPtr = comp.getSourceManager();
  if (smPtr == nullptr) { return; }
  const SourceManager& sm = *smPtr;
  slangdetail::collectDiags(comp, sm, res);
  std::map<std::string, RawModule> byName;
  InstanceCollector collector(sm, byName);
  for (const ast::InstanceSymbol* top : comp.getRoot().topInstances) {
    collector.asChild = false;
    collector.visit(*top);
  }
  for (auto& kv : byName) { res.modules.push_back(kv.second); }
}
}  // namespace vpe
#endif
