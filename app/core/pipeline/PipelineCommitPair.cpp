#include "PipelineCommit.h"
#include <string>
#include "../file_guard/FileGuard.h"

namespace vpe {
namespace pipeline {
std::string describeOutputState(const OutputPlan& plan) {
  std::string s = fileExists(plan.finalPath) ? "최종 있음" : "최종 없음";
  if (!plan.backupPath.empty() && fileExists(plan.backupPath)) {
    s += ", 백업 있음";
  }
  if (fileExists(plan.tempPath)) { s += ", 임시 있음"; }
  return s;
}

void cleanupTemps(const OutputPlan& xp, const OutputPlan& tp) {
  removeFile(xp.tempPath);
  removeFile(tp.tempPath);
}

bool commitPairOutputs(const OutputPlan& xp, const OutputPlan& tp,
                       std::string& error) {
  CommitOutcome xo = commitOutput(xp);
  if (!xo.ok) {
    cleanupTemps(xp, tp);
    error = "Excel 저장 실패: " + xo.error + " / Excel 상태: " + xo.state +
            " / TXT 상태: " + describeOutputState(tp);
    return false;
  }
  CommitOutcome to = commitOutput(tp);
  if (to.ok) { return true; }
  std::string xState;
  const bool restored = rollbackOutput(xp, xState);
  cleanupTemps(xp, tp);
  error = "TXT 저장 실패: " + to.error + " / TXT 상태: " + to.state +
          " / Excel 롤백: " + xState;
  if (!restored) { error += " — 양쪽 파일 상태 확인 필요"; }
  error += " / 최종 상태 Excel(" + describeOutputState(xp) + "), TXT(" +
           describeOutputState(tp) + ")";
  return false;
}
}  // namespace pipeline
}  // namespace vpe
