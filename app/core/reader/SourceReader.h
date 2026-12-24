#pragma once
#include <string>
#include "EncodingKind.h"

namespace vpe {
struct SourceText {
  std::string path;
  std::string text;
  EncodingKind encoding = EncodingKind::Unknown;
  bool ok = false;
  std::string error;
};

SourceText readSourceText(const std::string& path);
}  // namespace vpe
