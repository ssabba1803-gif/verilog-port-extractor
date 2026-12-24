#include "PipelineCommit.h"
#include <string>
#include "../file_guard/FileGuard.h"

namespace vpe {
namespace pipeline {
CommitOutcome commitOutput(const OutputPlan& plan) {
  CommitOutcome out;
  std::string err;
  const bool hadBackup = !plan.backupPath.empty();
  if (hadBackup && !moveExclusive(plan.finalPath, plan.backupPath, err)) {
    out.error = "기존 파일 백업 실패: " + plan.finalPath + " (" + err + ")";
    out.state = "기존 파일 유지, 임시 파일 정리";
    removeFile(plan.tempPath);
    return out;
  }
  if (moveExclusive(plan.tempPath, plan.finalPath, err)) {
    out.ok = true;
    out.state = "저장됨";
    return out;
  }
  out.error = "최종 파일 교체 실패: " + plan.finalPath + " (" + err + ")";
  bool restored = false;
  if (hadBackup) {
    restored = moveExclusive(plan.backupPath, plan.finalPath, err);
  } else {
    restored = !fileExists(plan.finalPath) || removeFile(plan.finalPath);
  }
  removeFile(plan.tempPath);
  if (restored) {
    out.state = hadBackup ? "이전 파일 복원됨" : "새 파일 없음(기존 상태 유지)";
  } else {
    out.state = hadBackup
        ? "백업 복원 실패(백업: " + plan.backupPath + ")"
        : "새 파일 삭제 실패(파일 남아 있음)";
  }
  return out;
}

bool rollbackOutput(const OutputPlan& plan, std::string& state) {
  std::string err;
  const bool hadBackup = !plan.backupPath.empty();
  bool ok = false;
  if (hadBackup) {
    const bool removed = !fileExists(plan.finalPath) ||
                         removeFile(plan.finalPath);
    ok = removed && moveExclusive(plan.backupPath, plan.finalPath, err);
  } else {
    ok = !fileExists(plan.finalPath) || removeFile(plan.finalPath);
  }
  if (ok) {
    state = hadBackup ? "이전 파일 복원됨: " + plan.finalPath
                      : "새 파일 삭제됨: " + plan.finalPath;
    return true;
  }
  state = hadBackup
      ? "백업 복원 실패: " + plan.finalPath + " (백업 " +
        plan.backupPath + ", " + err + ")"
      : "새 파일 삭제 실패: " + plan.finalPath + " (파일 남아 있음)";
  return false;
}
}  // namespace pipeline
}  // namespace vpe
