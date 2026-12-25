#include "DiagnosticTable.h"

namespace vpe {
// slang 진단 코드·메시지를 오류/경고 등급으로 대응시키는 단일 표.
const std::vector<DiagnosticRule>& diagnosticTable() {
  static const std::vector<DiagnosticRule> table = {
      {"syntax", Severity::Error,
       "구문 오류: 괄호·세미콜론·모듈 선언을 확인하세요"},
      {"expected", Severity::Error,
       "구문 오류: 빠진 토큰을 보충하세요"},
      {"unexpected", Severity::Error,
       "구문 오류: 불필요한 토큰을 확인하세요"},
      {"undeclared", Severity::Error,
       "선언 누락: define·parameter와 포트 선언을 확인하세요"},
      {"unknown module", Severity::Warning,
       "정의되지 않은 하위 모듈/IP는 무시하고 계속 진행합니다"},
      {"unknown", Severity::Error,
       "알 수 없는 식별자: define·parameter 값을 확인하세요"},
      {"duplicate", Severity::Error,
       "중복 선언: 포트·모듈 이름을 정리하세요"},
      {"not found", Severity::Error,
       "대상 모듈을 찾을 수 없음: 모듈 이름과 선언을 확인하세요"},
      {"cannot", Severity::Error,
       "파서가 처리할 수 없는 구문입니다"},
      {"recursive", Severity::Error,
       "재귀 인스턴스는 지원하지 않습니다"},
      {"unused", Severity::Warning,
       "사용되지 않는 선언: 계속 진행합니다"},
      {"implicit", Severity::Warning,
       "암묵적 선언: 계속 진행합니다"},
      {"warning", Severity::Warning,
       "경고: 포트와 무관할 수 있어 계속 진행합니다"},
  };
  return table;
}
}  // namespace vpe
