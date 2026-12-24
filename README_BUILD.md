# Verilog-to-Excel 포트 추출기 — 빌드 안내

C++20 / CMake / Qt 6 Quick(QML) 프로젝트. Windows(MSVC 2022)와 Linux(GCC/Clang)에서 같은 CMake로 빌드한다.

## 1. 폴더 구조

```
verilog-port-extractor/
  CMakeLists.txt / CMakePresets.json / README_BUILD.md
  README.md / SECURITY.md / LICENSE
  docs/Verilog-Port-Extractor-Concept.pdf
  deps/VERSIONS.md
  scripts/verify_code_rules.py
  app/
    core/       (GUI를 모르는 코어: types, reader, parser, validator,
                 exporter, file_guard, llm, pipeline)
    gui/        (main.cpp, backend/, qml/)
    cli/        (port_extract.exe)
    tests/      (fixtures/, expected/, test_*.cpp)
  third_party/  (오프라인 반입 의존성 소스 — 저장소에 포함하지 않음)
```

## 2. 0단계 — DRM 체크 (개발 전, 회사 PC)

문서 보안(DRM)으로 소스·Excel 파일이 암호화되어 있으면 `slang`, `libxlsxwriter`,
`OpenXLSX`가 파일을 읽지 못한다. 반입 전에 회사 PC에서 아래를 확인한다.

```powershell
# PowerShell: 파일 먼저 읽어보기 (암호문이면 첫 줄이 평문 module 이 아님)
$p = "C:\work\sample.sv"
$head = [System.IO.File]::ReadAllBytes($p)[0..63]
[System.Text.Encoding]::ASCII.GetString($head)
```

- `module ...` 같은 평문이 보이면 그대로 진행한다.
- 깨진 문자/알 수 없는 헤더면 DRM 적용 파일이다 → 보안 담당 부서와 형식·예외를 먼저 협의한다.
- 같은 방식으로 `.xlsx`(zip 헤더 `PK`)도 확인한다.
- Excel 파일이 열려 있을 때 이름 변경이 막히는 동작은 `FileLockChecker`가 처리하며,
  이때는 `_YYYYMMDD_HHMMSS` 이름으로 새로 저장한다.

## 3. 의존성 오프라인 반입 (third_party/)

`deps/VERSIONS.md`의 버전·라이선스 표대로 인터넷이 되는 PC에서 받아 복사한다.
**빌드 중 다운로드는 하지 않는다.**

```
third_party/
  slang/            (MIT,  CMake 프로젝트, target: slang / slang::slang)
  libxlsxwriter/    (BSD,  CMake 프로젝트, target: xlsxwriter)
  OpenXLSX/         (BSD,  CMake 프로젝트, target: OpenXLSX::OpenXLSX)
  googletest/       (BSD,  CMake 프로젝트, target: gtest_main)
```

- 의존성이 일부 없으면 해당 어댑터만 컴파일 스텁으로 빌드된다
  (`VPE_HAS_SLANG`, `VPE_HAS_XLSXWRITER`, `VPE_HAS_OPENXLSX` 미정의).
  순수 로직 단위 테스트는 의존성 없이도 실행된다. 실제 실행에는 세 라이브러리가 모두 필요하다.
- Qt 6.5 이상(테스트는 6.8.0 LTS 기준)을 설치하고 `Qt6_DIR`를 지정한다.
  LGPL 조건에 맞춰 DLL 동적 링크를 유지한다.

## 4. Windows MSVC 2022 빌드

```powershell
# 1) Qt 6 (msvc2022_64) 설치 후 경로 지정 (필요 시)
$env:Qt6_DIR = "C:\Qt\6.8.0\msvc2022_64\lib\cmake\Qt6"

# 2) 구성
cmake --preset msvc-release
#   (Qt 경로가 다르면: -DQt6_DIR=... 를 덧붙인다)

# 3) 빌드
cmake --build --preset msvc-release

# 4) 테스트 (slang을 반입하면 fixture 정답 비교 포함)
ctest --preset msvc-release --output-on-failure

# 5) 실행 파일
build\msvc-release\app\gui\Release\port_extractor_gui.exe
build\msvc-release\app\cli\Release\port_extract.exe
```

- 디버그 빌드: `cmake --preset msvc-debug`, `cmake --build --preset msvc-debug`
- `VPE_COMPANY_PC`는 루트 `CMakeLists.txt`에서 기본 `ON`이다(회사 PC 기준).
  - 회사 PC: `cmake --preset msvc-company-release`, `cmake --build --preset msvc-company-release`
    (`VPE_COMPANY_PC=ON` — 원격 프로필 로드·저장과 GUI·CLI 원격 LLM 호출을 모두 차단)
  - 집 개인 PC: `cmake --preset msvc-home-release`, `cmake --build --preset msvc-home-release`
    (`VPE_COMPANY_PC=OFF` — 원격 프로필을 사용자가 확인 후 허용)
  - 수동 지정: `-DVPE_COMPANY_PC=ON` 또는 `-DVPE_COMPANY_PC=OFF`
  `third_party/`와 `build/`는 `.gitignore`에 들어 있다.

## 5. 포터블 `.zip` 패키징 (오프라인 PC 배포)

배포는 설치 파일이 아니라 **포터블 `.zip`**이다. 회사용(`company`)과 집용(`home`) 두 zip을 만든다.

| 배포본 | 프리셋 | `VPE_COMPANY_PC` |
|---|---|---|
| `VPE-<ver>-win64-company.zip` | `msvc-company-release` | `ON` (원격 LLM 프로필·호출 차단) |
| `VPE-<ver>-win64-home.zip` | `msvc-home-release` | `OFF` (사용자가 확인한 원격 프로필 허용) |

```powershell
# 1) 해당 프리셋으로 구성·빌드
cmake --preset msvc-company-release
cmake --build --preset msvc-company-release

# 2) GUI 폴더에 Qt 런타임 배치
cd build\msvc-company-release\app\gui\Release
windeployqt.exe --qmldir ..\..\..\..\..\app\gui\qml --release port_extractor_gui.exe

# 3) CLI와 라이선스 문서를 같은 폴더에 복사
Copy-Item ..\..\cli\Release\port_extract.exe .
Copy-Item ..\..\..\..\..\LICENSE, ..\..\..\..\..\README.md, `
          ..\..\..\..\..\SECURITY.md .

# 4) 폴더를 zip으로 묶기 (7-Zip 예)
7z a ..\..\..\..\..\VPE-1.0.0-win64-company.zip .\*
```

- 같은 절차를 `msvc-home-release` 프리셋으로 반복하면 `...-home.zip`이 열린다.
- `third_party` 라이브러리가 DLL로 빌드되면 해당 DLL도 같은 폴더에 복사한다.
- zip에는 소스(`app/`), `docs/`, `third_party/`, `build/`를 넣지 않는다.
- 배포 전 라이선스(Qt LGPL, slang MIT, libxlsxwriter/OpenXLSX/GoogleTest BSD)를 사내 절차로 확인한다.
- 인터넷이 끊긴 PC에서 압축을 풀고 `port_extractor_gui.exe`를 실행해 동작하는지 확인한다.
- 사용자 설정은 레지스트리(`HKCU\Software\SolSol\VerilogPortExtractor`)와
  `%APPDATA%\SolSol\VerilogPortExtractor\profiles.json`에, API 키는 Windows Credential Manager에만
  저장되며 zip에는 들어가지 않는다.
- CLI만 배포할 때는 `port_extract.exe`와 Qt Core/Network DLL, MSVC 런타임을 같은 폴더에 둔다.

## 6. Linux GCC/Clang 빌드 (개발·검증용)

```bash
# Ubuntu 예시: Qt6 개발 패키지, ninja, g++
sudo apt install build-essential ninja-build qt6-base-dev qt6-declarative-dev \
     libqt6network6 libgtest-dev

# 의존성 반입(선택): third_party/ 아래에 slang, libxlsxwriter, OpenXLSX, googletest
cmake --preset linux-gcc-release
cmake --build --preset linux-gcc-release
ctest --preset linux-gcc-release --output-on-failure
```

- Linux에서는 `#ifdef _WIN32` 아닌 경로로 동작한다.
  - CP949 변환: `iconv` 의존을 두지 않아 ASCII 외 CP949는 `?`로 대체된다
    (`Cp949Codec.cpp`의 `#else`). 한글 주석이 필요한 PC에서는 Windows 빌드를 쓴다.
  - 자격 증명: Windows Credential Manager 대신 세션 메모리에만 보관한다
    (`CredentialStorePosix.cpp`). 설정 파일에 API 키를 쓰지 않는 원칙은 같다.
  - 파일 열림 감지: POSIX `flock` 사용(`FileLockChecker.cpp`).
- Qt `Quick` 모듈이 없는 환경에서는 `-DVPE_BUILD_GUI=OFF`로 GUI 없이 CLI·테스트만 빌드할 수 있다.
  이때도 LLM 전송 계층(`vpe_net`)과 CLI(`port_extract`)가 `Qt6::Core`, `Qt6::Network`를
  링크하므로 Qt 6.5 이상 Core/Network는 여전히 필요하다. Qt에 의존하지 않는 것은 `vpe_core`
  (파서·검증·Excel·파일 보호·LLM 코어)뿐이며, 최상위 `CMakeLists.txt`가 항상 Qt Core/Network를
  `find_package`하므로 Qt 없이 빌드하려면 `vpe_core`를 따로 구성해야 한다.
- `scripts/verify_code_rules.py`는 의존성 없이 실행된다.

## 7. 정적 검증

```bash
python3 scripts/verify_code_rules.py
```

줄 수 분포, 80칸 초과, `if` 중첩 의심, expected JSON, CMake 소스 등록 일치를 검사하고
모두 통과하면 `PASS`로 끝난다.

## 8. slang 연동 확인 지점 (버전별 API 차이)

`SlangFrontend.cpp`, `SlangCollect.cpp`, `SlangCollectParts.cpp`, `SlangPortFill.cpp`는
slang 공개 API(Driver, Compilation, RootSymbol::topInstances, InstanceSymbol,
PortSymbol, Type, SourceManager)를 사용한다. slang 버전에 따라 아래를 확인·조정한다.

- `Driver::sourceLoader.addFiles(...)`, `Driver::preprocessorOptions.defines` /
  `additionalIncludePaths`의 필드 모양
- `Diagnostic::formattedMessage`(없으면 `DiagnosticEngine` 포맷터로 대체)
- `InstanceBodySymbol::members()`, `ParameterSymbol::getValue().integer()`
- `PortSymbol::isInterface()`, `Type::getBitWidth()`, `Type::getCanonicalType()`
- 버전 문자열 매크로 `SLANG_VERSION_STRING`

## 9. 컴파일 확인이 필요한 기타 어댑터

- `Excel*.cpp`: libxlsxwriter C API 시그니처(`workbook_new_opt`, `worksheet_write_*`,
  `worksheet_freeze_panes`, `worksheet_autofilter`, `worksheet_set_column`)와 반환 `lxw_error`
  처리(`LXW_NO_ERROR`/`LXW_ERROR_PARAMETER_VALIDATION`/`LXW_ERROR_MEMORY_MALLOC_FAILED`).
- `PreviousReader.cpp`/`PreviousDetails.cpp`: OpenXLSX `XLDocument`, `workbook()`,
  `worksheet()`, `rowCount()`, `cell(XLCellReference)`.
- `CredentialStoreWin.cpp`: `CredWriteW/CredReadW/CredDeleteW` (Advapi32 링크).
- QML: `MultiEffect`(QtQuick.Effects), `qt_add_qml_module`의 `QT_RESOURCE_ALIAS` 등록.
