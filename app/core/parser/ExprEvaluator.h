#pragma once
#include <map>
#include <optional>
#include <string>
#include <vector>
#include "ExprToken.h"

namespace vpe {
class ExprEvaluator {
 public:
  ExprEvaluator(const std::vector<ExprToken>& toks,
                const std::map<std::string, long long>& vars);
  std::optional<long long> run();

 private:
  const ExprToken& peek() const;
  bool isOp(const char* text) const;
  bool eatOp(const char* text);
  std::optional<long long> parseAdd();
  std::optional<long long> parseMul();
  std::optional<long long> parseUnary();
  std::optional<long long> parsePrimary();
  std::optional<long long> parseIdent();
  std::optional<long long> parseClog2();
  static long long clog2(long long n);

  const std::vector<ExprToken>& toks_;
  const std::map<std::string, long long>& vars_;
  size_t pos_ = 0;
};
}  // namespace vpe
