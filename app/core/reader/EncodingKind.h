#pragma once
namespace vpe {
enum class EncodingKind { Utf8, Utf8Bom, Cp949, Unknown };

inline const char* encodingName(EncodingKind k) {
  if (k == EncodingKind::Utf8) { return "UTF-8"; }
  if (k == EncodingKind::Utf8Bom) { return "UTF-8 BOM"; }
  if (k == EncodingKind::Cp949) { return "CP949"; }
  return "Unknown";
}
}  // namespace vpe
