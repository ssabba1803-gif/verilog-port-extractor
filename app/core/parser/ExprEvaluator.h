#pragma once
#include <map>
#include <string>
#include <vector>
#include "ExprResult.h"
#include "ExprToken.h"

namespace vpe {
bool isUnsupportedExprOp(const std::string& op);

class ExprEvaluator {
 public:
  ExprEvaluator(const std::vector<ExprToken>& toks,
                const std::map<std::string, long long>& vars);
  ExprResult run();

 private:
  const ExprToken& peek() const;
  bool isOp(const char* text) const;
  bool eatOp(const char* text);
  ExprResult parseAdd();
  ExprResult parseAddBody();
  ExprResult parseMul();
  ExprResult parseUnary();
  ExprResult parsePrimary();
  ExprResult parseParen();
  ExprResult parseIdent();
  ExprResult parseClog2();

  // 괄호 깊이 상한: 비정상 입력으로 스택이 넘치지 않게 미지원으로 멈춘다.
  static constexpr int kMaxDepth = 256;
  const std::vector<ExprToken>& toks_;
  const std::map<std::string, long long>& vars_;
  size_t pos_ = 0;
  int depth_ = 0;
};
}  // namespace vpe
