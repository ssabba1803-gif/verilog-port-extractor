#pragma once
#include "SlangInternal.h"

#ifdef VPE_HAS_SLANG
#include <slang/ast/Compilation.h>
#include <slang/ast/symbols/InstanceSymbols.h>
#include <slang/ast/symbols/PortSymbols.h>
#include <slang/ast/types/Type.h>
#include <slang/text/SourceManager.h>

namespace vpe {
namespace slangdetail {
std::string dirText(slang::ast::ArgumentDirection dir);
void fillPort(const slang::ast::PortSymbol& p,
              const slang::SourceManager& sm, RawPort& out);
void fillSourceRanges(const slang::ast::PortSymbol& p,
                      const slang::SourceManager& sm, RawPort& out);
void fillInterfacePort(const slang::ast::InterfacePortSymbol& p,
                       const slang::SourceManager& sm, RawPort& out);
void collectDiags(slang::ast::Compilation& comp,
                  const slang::SourceManager& sm, FrontendResult& res);
void collectOne(const slang::ast::InstanceSymbol& inst,
                const slang::SourceManager& sm, RawModule& m);
}  // namespace slangdetail
}  // namespace vpe
#endif
