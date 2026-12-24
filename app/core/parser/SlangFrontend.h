#pragma once
#include "Frontend.h"

namespace vpe {
class SlangFrontend : public Frontend {
 public:
  FrontendResult run(const FrontendOptions& opts) override;
};
}  // namespace vpe
