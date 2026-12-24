#pragma once
#include <functional>
#include <string>
#include "../parser/Frontend.h"
#include "../types/ExtractConfig.h"
#include "../types/ExtractResult.h"

namespace vpe {
using ProgressFn = std::function<void(int step, const std::string& state)>;

ExtractResult analyzeInputs(const ExtractConfig& config,
                            Frontend& frontend,
                            const std::string& tempBase,
                            const ProgressFn& progress = nullptr);
bool saveExtractOutputs(const ExtractConfig& config, ExtractResult& result,
                        const std::string& stamp, std::string& error);
bool rewriteAfterLlm(const ExtractConfig& config, ExtractResult& result,
                     const std::string& stamp, std::string& note);
}  // namespace vpe
