#pragma once
#include <string>
#include "EncodingKind.h"

namespace vpe {
EncodingKind detectEncoding(const std::string& bytes);
bool isValidUtf8(const std::string& text);
bool looksLikeCp949(const std::string& bytes);
std::string stripUtf8Bom(const std::string& bytes);
int utf8ExtraBytes(unsigned char lead);
}  // namespace vpe
