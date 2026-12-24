#include "SlangFrontend.h"
#include "SlangInternal.h"

#ifdef VPE_HAS_SLANG
#include <slang/driver/Driver.h>
#endif

namespace vpe {
#ifdef VPE_HAS_SLANG
namespace {
void applyOptions(const FrontendOptions& opts, slang::driver::Driver& d) {
  // 1) UTF-8로 통일한 임시 소스와 define, include 폴더를 넘긴다.
  for (const std::string& f : opts.utf8Files) {
    d.sourceLoader.addFiles(f);
  }
  for (const auto& kv : opts.defines) {
    const std::string def =
        kv.second.empty() ? kv.first : kv.first + "=" + kv.second;
    d.options.defines.push_back(def);
  }
  for (const std::string& inc : opts.includeDirs) {
    (void)d.sourceManager.addUserDirectories(inc);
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
