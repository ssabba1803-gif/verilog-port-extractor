#include "AppController.h"
#include <QDesktopServices>
#include <QFileInfo>
#include <QUrl>
#include "../../core/exporter/ClipboardEncoder.h"
#include "../../core/file_guard/TimeStamp.h"
#include "ClipboardCopier.h"
#include "LlmService.h"

void AppController::saveNow() {
  if (busy_ || result_.status == "error" || result_.modules.empty()) { return; }
  const bool resave = result_.saved;
  std::string err;
  bool ok = vpe::saveExtractOutputs(config_, result_, vpe::nowStamp(), err);
  if (!ok) {
    errorText_ = QString::fromStdString(err);
    appendLog(errorText_);
    pushUi();
    return;
  }
  canSave_ = true;
  errorText_.clear();
  excelPath_ = QString::fromStdString(result_.outputs.xlsx);
  folderPath_ = QFileInfo(inputPath_).absolutePath();
  setStep(5, "done");
  appendLog((resave ? "다시 저장 완료: " : "저장 완료: ") + excelPath_);
  pushUi();
  emit stepsChanged();
}

void AppController::selectRows(const QVariantList& rows) {
  selectedRows_.clear();
  for (const QVariant& v : rows) { selectedRows_.append(v.toInt()); }
}

void AppController::copyRows(bool includeHeader) {
  if (result_.modules.empty()) { return; }
  if (currentModule_ >= static_cast<int>(result_.modules.size())) { return; }
  std::vector<int> rows;
  for (int i : selectedRows_) { rows.push_back(i); }
  const vpe::ModuleInfo& m = result_.modules[currentModule_];
  const bool all = rows.empty();
  std::string tsv = vpe::encodePortsTsv(m, rows, includeHeader);
  std::string html = vpe::encodeHtmlTable(m, rows, includeHeader);
  ClipboardCopier::copyRichText(QString::fromStdString(tsv),
                                QString::fromStdString(html));
  appendLog(QString("%1 복사(표 서식 포함): %2행")
      .arg(all ? "전체" : "선택")
      .arg(all ? m.ports.size() : rows.size()));
  pushUi();
}

void AppController::openPath(const QString& kind) {
  QString target = kind == "excel" ? excelPath_ : folderPath_;
  if (target.isEmpty()) { return; }
  QDesktopServices::openUrl(QUrl::fromLocalFile(target));
}
