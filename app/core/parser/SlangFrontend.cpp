#include "SlangFrontend.h"
#include "SlangInternal.h"

#ifdef VPE_HAS_SLANG
#include <slang/driver/Driver.h>
#endif

namespace vpe {
#ifdef VPE_HAS_SLANG
namespace {
void applyOptions(const FrontendOptions& opts, slang::driver::Driver& d) {
  // 1) UTF-8로 통일한 단일 소스와 사용자가 명시한 define만 넘긴다.
  //    include 폴더·다른 파일 연결은 단일 파일 정책상 사용하지 않는다.
  for (const std::string& f : opts.utf8Files) {
    d.sourceLoader.addFiles(f);
  }
  for (const auto& kv : opts.defines) {
    const std::string def =
        kv.second.empty() ? kv.first : kv.first + "=" + kv.second;
    d.options.defines.push_back(def);
  }
}

std::string versionText() {
#ifdef SLANG_VERSION_STRING
  return std::string("slang ") + SLANG_VERSION_STRING;
#else
  return "slang";
#endif
}
}  // namespace

FrontendResult SlangFrontend::run(const FrontendOptions& opts) {
  FrontendResult res;
  res.slangLinked = true;
  res.parserVersion = versionText();
  slang::driver::Driver driver;
  driver.addStandardArgs();
  // Verilog-2005 모드로 제한한다. SV 전용 키워드는 사전 검사에서 따로 막는다.
  driver.languageVersion = slang::LanguageVersion::v1364_2005;
  applyOptions(opts, driver);
  if (!driver.parseAllSources()) {
    res.fatalError = "slang 소스 로드 실패";
    return res;
  }
  auto compilation = driver.createCompilation();
  if (compilation == nullptr) {
    res.fatalError = "slang 컴파일 생성 실패";
    return res;
  }
  // 2) 모듈·포트·진단을 중립 구조체로 옮긴다.
  collectFromCompilation(*compilation, res);
  res.ok = res.fatalError.empty();
  return res;
}
#else
FrontendResult SlangFrontend::run(const FrontendOptions& opts) {
  (void)opts;
  FrontendResult res;
  res.slangLinked = false;
  res.parserVersion = "slang (미연결)";
  res.fatalError =
      "slang 라이브러리가 연결되지 않았습니다. "
      "third_party/slang 반입 후 다시 빌드하세요.";
  RawDiagnostic d;
  d.code = "vpe-no-slang";
  d.message = res.fatalError;
  res.diagnostics.push_back(d);
  return res;
}
#endif
}  // namespace vpe
