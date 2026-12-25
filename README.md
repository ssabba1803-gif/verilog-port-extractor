# Verilog-to-Excel 포트 추출기 (verilog-port-extractor)

Verilog(.v) 단일 소스 파일에서 최상위 모듈의 포트(방향·비트 폭·설명 주석)를 추출해
Excel 워크북과 텍스트 보고서로 정리하는 **완전 오프라인** 데스크톱 도구다.
C++20 / CMake / Qt 6 Quick(QML) 기반이며 Windows(MSVC 2022)와 Linux(GCC)에서 빌드한다.
외부로 전송하는 기능이나 원격 검사 계층은 포함하지 않는다.

설계 개념 문서: [docs/Verilog-Port-Extractor-Concept.pdf](docs/Verilog-Port-Extractor-Concept.pdf)

## 주요 기능

- **입력(단일 Verilog 파일)**: `.v` 파일 **하나만** 분석한다. 여러 파일, `.f` 파일 목록,
  `.sv`/`.svh`, include 폴더 검색은 받지 않고 명확한 오류로 실패한다.
  CP949/UTF-8(BOM) 인코딩은 UTF-8로 통일하고 CRLF/LF를 정규화한다.
  BOM 없는 UTF-8 파일은 임시 복사/임시 폴더 없이 원본 경로를 그대로 파싱한다.
- **Verilog-2005 전용 정책**: slang v9.0 파서는 `v1800_2017` 언어 버전으로 동작한다
  (slang v9.0의 `LanguageVersion`에는 1364-2005 값이 없고 Driver에 키워드 버전 지정 기능도
  없다). Verilog-2005 전용 규칙은 추출 전 `VerilogPreflight` 사전 검사가 담당한다.
  `` `include `` 지시문은 무시하지 않고 실패 처리한다. `logic`, `bit`, `int`, `interface`,
  `typedef`, `struct`, `enum`, `package`, `always_ff` 등 SystemVerilog 전용 키워드는
  대소문자를 구분해 판정하며, 포트·신호 이름으로 쓰인 `do`, `ref`, `sequence`, `property`처럼
  Verilog-2005에서 허용된 식별자는 사전 검사에서 거부하지 않는다. 다만 slang v9.0은
  1800-2017 키워드 셋으로 파싱하므로 이런 단어를 실제 식별자로 쓰면 slang 파싱 단계에서
  오류가 될 수 있다. 포트 선언부(모듈 헤더 포트 목록·`input`/`output`/`inout` 선언)의
  다차원 packed 범위(`[3:0][7:0]`)와 unpacked 배열 포트, `'0`/`'1` 리터럴, `::`/`+=`/`++`
  같은 전용 연산자는 오류로 거부한다(주석·문자열 안은 제외). 모듈 본문의
  `reg [7:0] m [0:1][0:1]`이나 `mem[a][7:0]` 같은 내부 배열·비트 선택은 허용한다.
- **지원 Verilog 문법 범위**: Verilog-1995/2001/2005 모듈 선언(비 ANSI·ANSI 포트 목록),
  `input`/`output`/`inout` + `wire`/`reg`/`signed`/`unsigned`/`integer`/`real`,
  단일 범위 `[msb:lsb]`, `parameter`/`localparam`, `` `define ``/`` `ifdef ``/`` `else ``,
  `generate`/`genvar`(모듈 경계를 바꾸지 않는 범위), `$clog2`, 인스턴스 계층.
  SystemVerilog 타입·인터페이스·패키지·다차원/배열 포트는 지원 대상이 아니다.
- **비트 폭 계산과 원래 식 보존**: 범위식은 괄호·연산자·식별자를 균형 있게 파싱하고
  `parameter`/`-D` define/`$clog2`를 반영해 계산한다. 계산 가능하면 숫자(`8`, `1`)를,
  정의되지 않은 식별자가 있으면 **기존 Bit Depth 열에 원래 식**을 기록한다.
  - `input [datawith-1:0] data_b;` → `datawith`
  - `input [WIDTH+OFFSET-1:0] data_c;` → `WIDTH+OFFSET`
  - `input [datawith*2-1:0] data_d;` → `datawith*2`
  - `input [7:UNKNOWN] data_e;` → `UNKNOWN`
  숫자 추측이나 `0`/`1` 대체는 하지 않는다. 내부적으로 정상(`Resolved`), 미정의 식별자
  (`Unresolved`), 문법 오류(`Invalid`), 미지원(`Unsupported`)을 구분하고 64비트 연산
  오버플로를 막는다. 범위식 평가가 실패하면 slang 계산 폭을 무조건 대입하지 않고
  확정된 유효 폭일 때만 인정하며, 아니면 원래 식을 보존한다.
  - **계산 제한사항**: 범위식 계산기는 10진 정수 리터럴, 식별자(`parameter`/`-D` define 값),
    `+ - * / %`, 단항 `+`/`-`, 괄호, `$clog2`만 계산한다. 삼항연산자(`?:`), 시프트
    (`<<`, `>>`), 기수 상수(`8'd7`, `4'hF` 등), 비트·논리·비교 연산자(`&`, `|`, `^`, `~`,
    `!`, `<`, `>`)나 함수 호출은 계산하지 못하므로 `Unsupported`로 처리하고, 해당 범위식
    원문을 대괄호까지 그대로 Bit Depth 열에 보존한다(예: `input [SEL?8'd7:8'd3]` →
    `[SEL?8'd7:8'd3]`). 문법 오류(`Invalid`, 예: `[3:]` → `[3:]`)도 숫자로 대체하지 않는다.
- **최상위 모듈 판별**: 다른 모듈에서 인스턴스화되지 않은 모듈을 최상위 후보로 본다.
  후보가 정확히 1개이면 추출한다. 후보가 2개 이상이면 임의로 고르지 않고 `--top` 명시
  또는 GUI 선택 라디오를 요구하며, 지정이 없으면 실패한다. 후보 0개(순환 인스턴스 등)나
  계층 분석을 막는 구문 오류가 있으면 실패한다. 하위 모듈의 포트 폭이 미확정이어도
  최상위 추출은 계속되고, 하위 모듈 포트가 최상위 결과에 섞이지 않는다.
- **주석 매칭**: 같은 줄 주석(`//`, 문자열·`/* */` 안의 `//` 제외), 바로 위 `//` 줄,
  `/* */` 블록 주석을 이어 붙여 포트 설명을 만든다(코드 뒤에 붙은 `/* ... */` 는 주석 본문만).
- **검증·이전 결과 비교**: 빈 파일, 방향 누락, 폭 계산 오류, 0 이하 폭, 중복 포트(1회 보고),
  폭 미정 경고. 같은 이름의 이전 Excel이 있으면 추가/삭제/방향·폭 변경과 사용자가 고쳐 쓴
  설명을 보존한다.
- **저장 안정성**: Excel과 TXT를 임시 파일 쌍으로 먼저 완성한 뒤 최종 교체한다.
  한쪽이라도 실패하면 다른 쪽을 기존 백업으로 복원하거나 새 파일을 삭제해 롤백하고,
  양쪽 최종 상태를 오류에 기록한 뒤 임시 파일을 정리한다. 저장 실패 시 성공 메시지를
  내보내지 않으며 기존 정상 파일을 보호한다. 기존 파일이 열려 있으면 `_<stamp>` 새 이름,
  기존 파일이 있으면 `_backup_<stamp>` 백업을 남긴다.
- **미리보기 우선 UX**: 파일을 끌어다 놓으면 자동 저장 없이 메모리 파싱 결과만 바로
  미리보기 표로 보여 준다.
  - **3열 표**: `Direction | Bit Depth | Signal Name` (설명 주석은 `Details` 시트에 유지,
    미확정 상태를 위한 별도 열을 추가하지 않는다).
  - **`[Excel 저장]` 버튼**을 눌러야만 `.xlsx`와 `_report.txt`를 저장한다. 이미 저장했으면
    `[Excel 다시 저장]`으로 최신 내용을 갱신한다.
  - **`[전체 복사]` / `[선택 복사]`**: 클립보드에 HTML 표(굵은 머리글·배경색·얇은 테두리·정렬·
    수식 방지)와 TSV 폴백을 함께 넣어 Excel/Word/Outlook/Notion에 표 디자인 그대로 붙여넣는다.
    `머리글 포함` 토글은 기본 ON이다. `[선택 복사]`는 행을 고른 뒤에 활성화되고, 복사 결과는
    표 아래에 "N행 복사됨"으로 표시된다. 검색으로 걸러낸 상태에서 고른 행도 원래 행으로
    정확히 매핑해 복사한다.
  - 후보가 여러 개면 라디오 선택으로 1개 모듈을 명시적으로 고른다.
  - 포트 행에 마우스를 올리면 포트 주석과 폭 미확정 사유를 툴팁으로 보여 주고, 검색
    결과가 없으면 빈 상태 안내를 띄운다. `Esc`는 검색어를 지우거나 설정 창을 닫는다.
- **경량 실행**: 원격 전송 계층과 관련 UI/설정을 모두 제거해 Qt Core와 Quick만 링크한다.
  불필요한 백그라운드 타이머나 전송 스레드가 없고, UTF-8 Verilog는 임시 파일을 만들지 않으며,
  미리보기 단계에서는 Excel 파일을 생성하지 않는다.
- **출력**: 모듈별 `Ports` 시트(3열: Direction / Bit Depth / Signal Name), `Details`(Source/
  Range/Array/Data Type/Parse Status/Warning/Comment 포함), `Report`, `Changes` 시트를 가진
  `.xlsx`, `_report.txt`, 클립보드 복사(수식 주입 방지).

## 배포 형태 — 포터블 `.zip`

설치 프로그램 없이 압축을 풀어 바로 실행하는 **포터블 `.zip`**으로 배포한다.

- 압축 파일 이름 예: `VPE-0.2.0-win64.zip`.
- 내용: `port_extractor_gui.exe`, `port_extract.exe`, Qt(Core/Gui/Qml/Quick)와 서드파티 DLL,
  `platforms`·`qml` 플러그인, `LICENSE`, `README.md`, `SECURITY.md` (소스와 `docs/`는 넣지 않는다).
- 원격 전송 계층을 링크하지 않으므로 해당 런타임 DLL은 배포본에 없다.
- 사용자 설정은 zip에 들어가지 않는다. 설정은 실행 PC의
  `HKCU\Software\SolSol\VerilogPortExtractor` 레지스트리에만 저장된다.
- 만드는 절차는 [README_BUILD.md](README_BUILD.md)의 “포터블 `.zip` 패키징” 절을 본다.

## 예제 19종 (fixtures / expected)

`app/tests/fixtures`와 `app/tests/expected`의 정답 비교 테스트(slang 반입 시 실행):

| 예제 | 내용 |
|---|---|
| `basic1995.v` | Verilog-1995 스타일 본문 방향 선언·주석 매칭 |
| `ansi2001.v` | Verilog-2001 ANSI 포트 목록과 주석 |
| `multi_module.v` | 하위 모듈을 인스턴스화한 유일한 최상위 선택 |
| `top_name.v` | 최상위 후보가 둘 이상이라 선택 팝업 필요(임의 선택 금지) |
| `file_match.v` | 하위 모듈을 품은 유일한 최상위 모듈 선택 |
| `tie_candidates.v` | 후보가 둘 이상이라 선택 팝업 필요 |
| `sv_types.v` | SystemVerilog 타입 문법 거부 오류 |
| `multidim.v` | SystemVerilog 다차원/배열 포트 문법 거부 오류 |
| `inherit_decl.v` | `wire`/`reg`/`signed` 다중 선언·상속 폭 처리 |
| `ifdef_test.v` | `` `ifdef ``/`` `define `` 조건부 포트 |
| `clog2_macro.v` | `$clog2`와 define을 이용한 폭 계산 |
| `comment_trap.v` | 주석·문자열 안 가짜 포트 무시, 주석 매칭 |
| `source_span.v` | 여러 줄에 걸친 포트 선언의 범위 추출 |
| `dup_port.v` | 중복 포트 오류 검출(1회 보고) |
| `paren_error.v` | 괄호 누락 구문 오류 진단 |
| `missing_sub.v` | 없는 하위 모듈 참조 시 경고 후 계속 |
| `bad_encoding.v` | UTF-8/CP949로 판별 불가한 파일 오류 |
| `cp949_sample.v` | CP949 한글 주석 인코딩 변환 |
| `empty.v` | 빈 파일 오류 |

## CLI (`port_extract.exe`)

```powershell
port_extract.exe input.v [--top MODULE] [-D NAME=VALUE]...
```

- 입력 파일 옆에 `<이름>_ports.xlsx`와 `<이름>_ports_report.txt`를 저장한다(저장 실패 시
  종료 코드 2). 종료 코드: 0 성공, 1 경고 있는 성공, 2 오류.
- 최상위 후보가 여러 개면 `--top`으로 모듈을 지정한다. Windows에서도 UTF-8 인자(한글
  경로)와 UTF-8 콘솔 출력을 사용한다.

## Windows 빌드 요약

자세한 절차와 오프라인 의존성 반입은 [README_BUILD.md](README_BUILD.md),
버전 고정표는 [deps/VERSIONS.md](deps/VERSIONS.md)를 본다.

```powershell
cmake --preset msvc-release
cmake --build --preset msvc-release
ctest --preset msvc-release --output-on-failure
```

- 필요 환경: CMake 3.24+, Visual Studio 17 2022(x64), Qt 6.8.0 `msvc2022_64`
  (Core 항상, GUI 빌드는 Quick. 네트워크 모듈은 사용하지 않는다).
- 의존성: slang v9.0, libxlsxwriter v1.2.2, OpenXLSX v0.3.2, GoogleTest v1.15.2를
  인터넷 PC에서 받아 `third_party/`에 둔다. **빌드 중 다운로드는 하지 않는다.**
- 정적 검증: `python3 scripts/verify_code_rules.py` (줄 수 ≤90, ≤80칸, `if` 중첩 0,
  expected JSON, CMake 소스 등록 일치 검사).

## CI

`.github/workflows/quality.yml`은 `main`에 push하거나 pull request를 만들 때
소스 줄 수·줄 길이·중첩 조건·expected JSON·CMake 소스 등록 일치를 검사한다.
slang, Excel 라이브러리, Qt는 저장소에 포함하지 않는 오프라인 반입 의존성이므로
전체 Windows 빌드와 `ctest`는 [README_BUILD.md](README_BUILD.md)의 준비된 PC에서
실행한다. 의존성 반입 아카이브를 CI에 제공할 수 있게 되면 Windows Debug/Release와
`ctest`를 추가한다.

## 라이선스·보안

- 라이선스: [LICENSE](LICENSE) (MIT). 서드파티 라이선스는 [deps/VERSIONS.md](deps/VERSIONS.md).
- 보안 원칙과 취약점 제보: [SECURITY.md](SECURITY.md).
