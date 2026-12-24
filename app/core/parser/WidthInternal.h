#pragma once
#include <map>
#include <string>
#include "../types/RawPort.h"
#include "RangeParser.h"
#include "WidthCalculator.h"

namespace vpe {
namespace widthdetail {
WidthResult makeResolved(long long value, const std::string& detail,
                         const std::string& original);
WidthResult unresolvedWidth(const std::string& why,
                            const std::string& expr);
WidthResult invalidWidth(const std::string& why, const std::string& expr);
WidthResult unsupportedWidth(const std::string& why,
                             const std::string& expr);
bool isBuiltinScalar(const std::string& t);
WidthResult scalarOrType(const RawPort& p);
WidthResult interfaceResult(const RawPort& p);
std::string combineOriginal(const RangeParseResult& rr,
                            const RangeParseResult& ar);
WidthResult evalRangeDims(const RangeParseResult& rr,
    const RangeParseResult& ar,
    const std::map<std::string, long long>& vars);
}  // namespace widthdetail
}  // namespace vpe
