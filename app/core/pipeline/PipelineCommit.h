#pragma once
#include <string>
#include "../file_guard/BackupPlanner.h"

namespace vpe {
namespace pipeline {
struct CommitOutcome {
  bool ok = false;
  std::string error;
  std::string state;
};

CommitOutcome commitOutput(const OutputPlan& plan);
bool rollbackOutput(const OutputPlan& plan, std::string& state);
std::string describeOutputState(const OutputPlan& plan);
void cleanupTemps(const OutputPlan& xp, const OutputPlan& tp);
bool commitPairOutputs(const OutputPlan& xp, const OutputPlan& tp,
                       std::string& error);
}  // namespace pipeline
}  // namespace vpe
