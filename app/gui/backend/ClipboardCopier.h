#pragma once
#include <QString>

class ClipboardCopier {
 public:
  static void copyText(const QString& text);
  static void copyRichText(const QString& text, const QString& html);
};
