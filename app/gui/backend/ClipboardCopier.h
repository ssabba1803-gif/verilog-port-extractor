#pragma once
#include <QString>

class ClipboardCopier {
 public:
  static void copyRichText(const QString& text, const QString& html);
};
