#include "ClipboardCopier.h"
#include <QClipboard>
#include <QGuiApplication>

void ClipboardCopier::copyText(const QString& text) {
  QClipboard* board = QGuiApplication::clipboard();
  if (board == nullptr) { return; }
  board->setText(text);
}
