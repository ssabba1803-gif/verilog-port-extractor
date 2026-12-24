#pragma once
#include <QString>
#include <QThread>
#include "../../core/pipeline/ExtractPipeline.h"

class Worker : public QThread {
  Q_OBJECT
 public:
  Worker(QString path, vpe::ExtractConfig config, QString tempBase,
         bool autoSaveClean, QObject* parent = nullptr);
  vpe::ExtractResult result;
  bool saved = false;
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
  bool autoSaveClean_ = false;
};
