#include "ClipboardCopier.h"
#include <QClipboard>
#include <QGuiApplication>
#include <QMimeData>

void ClipboardCopier::copyText(const QString& text) {
  QClipboard* board = QGuiApplication::clipboard();
  if (board == nullptr) { return; }
  board->setText(text);
}

void ClipboardCopier::copyRichText(const QString& text, const QString& html) {
  QClipboard* board = QGuiApplication::clipboard();
  if (board == nullptr) { return; }
  QMimeData* mime = new QMimeData();
  mime->setText(text);
  mime->setHtml(html);
  board->setMimeData(mime);
}
