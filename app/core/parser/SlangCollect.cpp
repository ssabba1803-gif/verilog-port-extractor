#include <map>
#include "SlangCollectInternal.h"

#ifdef VPE_HAS_SLANG
#include <slang/diagnostics/AllDiags.h>

namespace vpe {
void collectFromCompilation(ast::Compilation& comp, FrontendResult& res) {
  using namespace slang;
  const SourceManager& sm = comp.getSourceManager();
  slangdetail::collectDiags(comp, sm, res);
  std::map<std::string, RawModule> byName;
  // 1) 최상위 인스턴스(사용하지 않는 모듈 포함)를 모은다.
  for (const ast::InstanceSymbol* top : comp.getRoot().topInstances) {
    const std::string name(top->getDefinition().name);
    if (byName.count(name) != 0) { continue; }
    RawModule m;
    m.name = name;
    m.sourceFile = std::string(sm.getFileName(top->location));
    m.sourceLine = static_cast<int>(sm.getLineNumber(top->location));
    m.instantiatedByOther = false;
    slangdetail::collectOne(*top, sm, m);
    byName[name] = m;
  }
  // 2) 다른 모듈이 인스턴스한 하위 모듈을 표시한다.
  for (const ast::InstanceSymbol* top : comp.getRoot().topInstances) {
    for (const ast::Symbol& member : top->body.members()) {
      if (member.kind != ast::SymbolKind::Instance) { continue; }
      const std::string name(
          member.as<ast::InstanceSymbol>().getDefinition().name);
      auto it = byName.find(name);
      if (it == byName.end()) { continue; }
      it->second.instantiatedByOther = true;
    }
  }
  for (auto& kv : byName) { res.modules.push_back(kv.second); }
}
}  // namespace vpe
#endif
