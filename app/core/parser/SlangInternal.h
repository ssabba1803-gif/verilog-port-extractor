#pragma once
#include "Frontend.h"

#ifdef VPE_HAS_SLANG
namespace slang::ast { class Compilation; }

namespace vpe {
void collectFromCompilation(slang::ast::Compilation& comp,
                            FrontendResult& res);
}  // namespace vpe
#endif
