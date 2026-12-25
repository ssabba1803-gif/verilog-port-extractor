#include "VerilogKeywordRule.h"

namespace vpe {
bool isSvKeywordWord(const std::string& w) {
  static const std::string words =
      " logic bit byte shortint longint int shortreal chandle string "
      "interface endinterface modport typedef struct union enum class "
      "endclass package endpackage import export program endprogram "
      "clocking endclocking property endproperty sequence endsequence "
      "always_ff always_comb always_latch rand randc constraint void ref var "
      "const packed tagged virtual pure extern foreach inside unique priority "
      "final do return break continue assert assume cover covergroup "
      "coverpoint randcase randsequence checker endchecker timeunit "
      "timeprecision wait_order ";
  return words.find(" " + w + " ") != std::string::npos;
}

bool isIdentifierUse(const std::vector<KwTok>& toks, size_t k) {
  const std::string& w = toks[k].text;
  const bool ambiguous = w == "do" || w == "ref" || w == "sequence" ||
                         w == "property";
  if (ambiguous) { return kwdetail::ambiguousIdentifier(toks, k); }
  return kwdetail::namePosition(toks, k) ||
         kwdetail::operandPosition(toks, k);
}
}  // namespace vpe
