#pragma once
#include "../types/RawPort.h"
#include "WidthCalculator.h"

namespace vpe {
namespace widthdetail {
WidthResult unknownResult(const std::string& why);
WidthResult fromSlang(const RawPort& p, const std::string& why);
bool isBuiltinScalar(const std::string& t);
WidthResult scalarOrType(const RawPort& p);
}  // namespace widthdetail
}  // namespace vpe
