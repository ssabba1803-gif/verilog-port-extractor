#pragma once
#include <QString>
#include <QThread>
#include "../../core/pipeline/ExtractPipeline.h"

class Worker : public QThread {
  Q_OBJECT
 public:
  // 분석만 수행한다. Excel 저장은 사용자가 [Excel 저장]을 누를 때만 한다.
  Worker(QString path, vpe::ExtractConfig config, QString tempBase,
         QObject* parent = nullptr);
  vpe::ExtractResult result;
  int exitCode = 0;  // 0 성공, 1 경고, 2 오류
  QString errorText;

 signals:
  void step(int index, const QString& state);
  void done();

 protected:
  void run() override;

 private:
  QString path_;
  vpe::ExtractConfig config_;
  QString tempBase_;
};
