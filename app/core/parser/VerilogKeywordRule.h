#pragma once
#include <cstddef>
#include <string>
#include <vector>

namespace vpe {
// VerilogPreflightKw.cpp의 토큰(식별자/구두점 단위).
struct KwTok {
  std::string text;
  bool ident = false;
  size_t pos = 0;
};

// Verilog는 대소문자를 구분한다. SV 키워드 여부와, 그 단어가 Verilog-2005
// 식별자로 쓰인 것인지(포트·변수 이름, 식의 피연산자 등)를 판정한다.
bool isSvKeywordWord(const std::string& w);
bool isIdentifierUse(const std::vector<KwTok>& toks, size_t k);

namespace kwdetail {
bool namePosition(const std::vector<KwTok>& toks, size_t k);
bool operandPosition(const std::vector<KwTok>& toks, size_t k);
bool ambiguousIdentifier(const std::vector<KwTok>& toks, size_t k);
}  // namespace kwdetail
}  // namespace vpe
