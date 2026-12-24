# Verilog-to-Excel 포트 추출기 (verilog-port-extractor)

Verilog/SystemVerilog RTL 소스에서 모듈의 포트(방향·비트 폭·설명 주석)를 추출해
Excel 워크북과 텍스트 보고서로 정리하는 오프라인 데스크톱 도구다.
C++20 / CMake / Qt 6 Quick(QML) 기반이며 Windows(MSVC 2022)와 Linux(GCC)에서 빌드한다.

설계 개념 문서: [docs/Verilog-Port-Extractor-Concept.pdf](docs/Verilog-Port-Extractor-Concept.pdf)

## 주요 기능

- **입력**: `.v`, `.sv`, `.vh`, `.svh`, `.f`/`.F` 파일 목록 지원. CP949/UTF-8(BOM) 인코딩을
  판별해 UTF-8로 통일하고 CRLF/LF를 정규화한다. `.f`의 `+incdir+`, `+define+`, 따옴표 경로,
  따옴표 안 `//`를 처리한다.
- **파싱·폭 계산**: slang v9.0 프론트엔드로 AST를 수집하고, 범위 `[msb:lsb]`, 다차원·배열,
  parameter/define, `$clog2`, SystemVerilog 타입(struct/enum/interface) 폭을 계산한다.
  slang이 없으면 스텁으로 빌드된다.
- **최상위 모듈 선택(5단계)**: 사용자 지정 `--top` → 이름이 `top` → 파일명과 일치 →
  다른 모듈이 인스턴스하지 않는 유일 모듈 → 후보 선택 팝업.
- **주석 매칭**: 같은 줄 주석(`//`, 문자열 안 `//` 제외), 바로 위 `//` 줄, `/* */` 블록 주석을
  이어 붙여 포트 설명을 만든다.
- **검증·이전 결과 비교**: 빈 파일, 방향 누락, 0 이하 폭, 중복 포트(1회 보고), unknown 폭 경고.
  같은 이름의 이전 Excel이 있으면 추가/삭제/방향·폭 변경과 사용자가 고쳐 쓴 설명을 보존한다.
- **저장 안전장치**: 임시 파일에 쓴 뒤 교체, 기존 파일 백업(`_backup_<stamp>`), 파일이 열려
  있으면 `_<stamp>` 새 이름 저장, 점검 사이 사용자가 수정/열었으면 `_checked` 이름 저장.
  임시 작업 폴더는 `vpe_<날짜>_<시각>_<ms>_<PID>_<랜덤hex>`로 고유하게 만든다.
- **출력**: 모듈별 `Ports_*` 시트(방향/Bit Depth/Signal Name/Description), `Details`, `Report`,
  `Changes` 시트를 가진 `.xlsx`, `_report.txt`, 클립보드용 TSV 복사(수식 주입 방지).
- **LLM 점검(선택)**: OpenAI 호환 `/chat/completions`로 포트 추출 결과를 교차 점검하고
  `일치/불일치/실패/건너뜀`을 기록한다. 취소 시 즉시 중단하고 남은 모듈을 건너뜀으로 남긴다.
  HTTP 2xx 상태를 명시 검증하고 오류 본문은 노출하지 않는다. timeout은 1~3600초로 제한한다.
  원격 여부는 URL 파서(RFC 3986 authority 분리)로 판정해 `127.0.0.1.evil.example`,
  `localhost.evil.example`, `127.0.0.1@evil.example` 같은 우회를 모두 원격으로 차단한다.
- **회사 PC 보호(`VPE_COMPANY_PC`, 기본 ON)**: 원격 LLM 프로필 로드·저장과 GUI·CLI 원격 호출을
  모두 막는다. 집 개인 PC는 `VPE_COMPANY_PC=OFF`(`msvc-home-release`)로 명시해야 한다.

## 예제 18종 (fixtures / expected)

`app/tests/fixtures`와 `app/tests/expected`의 정답 비교 테스트(slang 반입 시 실행):

| 예제 | 내용 |
|---|---|
| `basic1995.v` | Verilog-1995 스타일 본문 방향 선언·주석 매칭 |
| `ansi2001.sv` | ANSI 스타일 포트 목록과 주석 |
| `multi_module.sv` | 여러 모듈 중 최상위 선택 |
| `top_name.sv` | 이름이 `top`인 모듈 우선 선택 |
| `file_match.v` | 파일명과 같은 이름의 모듈 선택 |
| `tie_candidates.v` | 후보가 둘 이상이라 선택 팝업 필요 |
| `sv_types.sv` | package struct/enum 포트 폭 계산 |
| `multidim.sv` | 다차원 packed / unpacked 배열 폭 계산 |
| `inherit_decl.v` | `wire`/`reg`/`signed` 다중 선언·상속 폭 처리 |
| `ifdef_test.sv` | `` `ifdef ``/`` `define `` 조건부 포트 |
| `clog2_macro.json` | `$clog2`와 define을 이용한 폭 계산 |
| `comment_trap.sv` | 주석·문자열 안 가짜 포트 무시, 주석 매칭 |
| `dup_port.sv` | 중복 포트 오류 검출(1회 보고) |
| `paren_error.sv` | 괄호 누락 구문 오류 진단 |
| `missing_sub.sv` | 없는 하위 모듈 참조 시 경고 후 계속 |
| `bad_encoding.v` | UTF-8/CP949로 판별 불가한 파일 오류 |
| `cp949_sample.v` | CP949 한글 주석 인코딩 변환 |
| `empty.v` | 빈 파일 오류 |

## Windows 빌드 요약

자세한 절차와 오프라인 의존성 반입은 [README_BUILD.md](README_BUILD.md),
버전 고정표는 [deps/VERSIONS.md](deps/VERSIONS.md)를 본다.

```powershell
# 회사 PC (VPE_COMPANY_PC=ON 기본값)
cmake --preset msvc-company-release
cmake --build --preset msvc-company-release
ctest --preset msvc-company-release --output-on-failure

# 집 개인 PC (원격 LLM 프로필 허용)
cmake --preset msvc-home-release
cmake --build --preset msvc-home-release
```

- 필요 환경: CMake 3.24+, Visual Studio 17 2022(x64), Qt 6.8.0 `msvc2022_64`
  (Core/Network 항상, GUI 빌드는 Quick).
- 의존성: slang v9.0, libxlsxwriter v1.2.2, OpenXLSX v0.3.2, GoogleTest v1.15.2를
  인터넷 PC에서 받아 `third_party/`에 둔다. **빌드 중 다운로드는 하지 않는다.**
- 정적 검증: `python3 scripts/verify_code_rules.py` (줄 수 ≤90, ≤80칸, `if` 중첩 0,
  expected JSON, CMake 소스 등록 일치 검사).

## CI

`.github/workflows/windows-build.yml`은 GitHub Actions `windows-2022`에서
Qt 6.8.0(`win64_msvc2022_64`), GoogleTest v1.15.2, slang v9.0, libxlsxwriter v1.2.2,
OpenXLSX v0.3.2로 Debug/Release 빌드와 `ctest`를 수행한다.
현재 저장소 토큰 권한(`workflows` 없음) 때문에 이 워크플로 파일은 `main`이 아닌
별도 브랜치 `ci/windows-build-workflow`에 보관한다.

## 라이선스·보안

- 라이선스: [LICENSE](LICENSE) (MIT). 서드파티 라이선스는 [deps/VERSIONS.md](deps/VERSIONS.md).
- 보안 원칙과 취약점 제보: [SECURITY.md](SECURITY.md).
