#include "SlangCollectInternal.h"
#include <string>

#ifdef VPE_HAS_SLANG
#include <slang/ast/symbols/CompilationUnitSymbols.h>

namespace vpe {
namespace slangdetail {
using namespace slang;

std::string dirText(ast::ArgumentDirection dir) {
  switch (dir) {
    case ast::ArgumentDirection::In: return "input";
    case ast::ArgumentDirection::Out: return "output";
    case ast::ArgumentDirection::InOut: return "inout";
    case ast::ArgumentDirection::Ref: return "ref";
  }
  return "";
}

void collectDiags(ast::Compilation& comp, const SourceManager& sm,
                  FrontendResult& res) {
  for (const Diagnostic& d : comp.getAllDiagnostics()) {
    RawDiagnostic rd;
    rd.code = "slang:" + std::to_string(static_cast<int>(d.code));
    rd.isWarning = !d.isError();
    rd.line = static_cast<int>(sm.getLineNumber(d.location));
    rd.column = static_cast<int>(sm.getColumnNumber(d.location));
    rd.file = std::string(sm.getFileName(d.location));
    rd.message = d.formattedMessage;
    res.diagnostics.push_back(rd);
  }
}

void fillInterfacePort(const ast::InterfacePortSymbol& p,
                       const SourceManager& sm, RawPort& out) {
  const std::string iface =
      p.interfaceDef ? std::string(p.interfaceDef->name) : "interface";
  out.name = std::string(p.name);
  out.direction = "interface";
  out.isInterface = true;
  out.interfaceName = iface;
  out.dataType = iface;
  out.sourceLine = static_cast<int>(sm.getLineNumber(p.location));
  out.sourceColumn = static_cast<int>(sm.getColumnNumber(p.location));
  out.typeText = iface;
  if (!p.modport.empty()) { out.typeText += "." + std::string(p.modport); }
  out.declaration = out.typeText + " " + out.name;
}

void collectOne(const ast::InstanceSymbol& inst, const SourceManager& sm,
                RawModule& m) {
  for (const ast::Symbol* sym : inst.body.getPortList()) {
    RawPort rp;
    if (sym->kind == ast::SymbolKind::Port) {
      fillPort(sym->as<ast::PortSymbol>(), sm, rp);
      m.ports.push_back(rp);
      continue;
    }
    if (sym->kind == ast::SymbolKind::InterfacePort) {
      fillInterfacePort(sym->as<ast::InterfacePortSymbol>(), sm, rp);
      m.ports.push_back(rp);
    }
  }
  for (const ast::Symbol& member : inst.body.members()) {
    if (member.kind != ast::SymbolKind::Parameter) { continue; }
    const auto& param = member.as<ast::ParameterSymbol>();
    auto value = param.getValue();
    if (!value.isInteger()) { continue; }
    m.parameters[param.name] = value.integer().value_or(0);
  }
}
}  // namespace slangdetail
}  // namespace vpe
#endif
