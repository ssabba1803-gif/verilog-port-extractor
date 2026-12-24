# 보안 정책 (SECURITY)

이 프로젝트는 사내 RTL 소스와 포트 정보를 다루므로 **오프라인 기본 원칙**으로 동작한다.

## 기본 원칙

1. **빌드 중 네트워크 다운로드 금지**: 의존성은 인터넷이 되는 PC에서 받아
   `third_party/`에 고정 버전으로 반입한다(`deps/VERSIONS.md`). 빌드 스크립트는
   외부에서 소스를 가져오지 않는다.
2. **오프라인 기본 동작**: 포트 추출·Excel 저장·검증·보고서 생성은 네트워크 없이 완료된다.
   유일한 네트워크 기능은 사용자가 명시적으로 켠 LLM 점검뿐이다.
3. **로컬 LLM 기본값**: 기본 프로필은 `http://127.0.0.1:11434/v1`(로컬 서버)이다.
   원격 서버는 사용자가 확인(전송 확인 체크) 후에만 저장·호출된다.

## `VPE_COMPANY_PC` 회사 PC 차단 모드

루트 `CMakeLists.txt`의 `VPE_COMPANY_PC` 옵션은 **기본값 `ON`**이다. 켜지면:

- `loadProfiles()`가 `allowRemote=true` 프로필을 불러오지 않는다.
- GUI `saveProfile()` / `testConnection()`이 원격 프로필 저장·연결을 거부한다.
- GUI `startLlm()`과 CLI `runLlmCli`가 `allowRemote` 또는 `isRemote()` 프로필의 원격 호출을 거부한다.

원격 여부 판정은 단순 문자열 접두사 비교가 아니라 RFC 3986 authority 파서
(`app/core/llm/UrlHost.cpp`)로 host를 추출해 정확히 `localhost`, `127.0.0.1`, `::1`일 때만
로컬로 본다. 다음은 모두 **원격**으로 차단된다:

- `http://127.0.0.1.evil.example/v1`
- `http://localhost.evil.example/v1`
- `http://127.0.0.1@evil.example/v1` (userinfo 뒤 host가 evil.example)
- `http://[::1].evil.example/v1`, `http://evil.example/127.0.0.1`
- 사설망 IP, 외부 도메인, 비(http/https) 스킴, 파싱 실패 URL

집 개인 PC에서 원격 LLM을 쓰려면 `-DVPE_COMPANY_PC=OFF` 또는 `msvc-home-release`
프리셋으로 빌드하고, 프로필 저장 시 원격 전송 확인을 통과해야 한다.

## API 키 보관

- API 키는 설정 파일(`profiles.json`)에 평문으로 저장하지 않는다.
- Windows: **Windows 자격 증명 관리자**(`CredWriteW`/`CredReadW`, target `VPE_LLM_<key>`)에
  보관한다(`CredentialStoreWin.cpp`). 자격 증명 관리자에는 해당 Windows 사용자 권한으로만 접근한다.
  저장 값은 `CRED_MAX_CREDENTIAL_BLOB_SIZE`(2560바이트)를 넘으면 거부하고, UTF-8 변환 실패 시
  빈 문자열을 반환해 잘못된 크기로 쓰지 않는다.
- Linux: 세션 메모리에만 보관하고 디스크에 쓰지 않는다(`CredentialStorePosix.cpp`).
- 로그·보고서·Excel에 API 키를 기록하지 않는다.

## LLM 전송 안전장치

- 요청은 `/chat/completions` JSON만 전송하며, HTTP 상태 코드는 `reply->error()==NoError`
  여부와 무관하게 2xx 범위를 명시 검증한다. 실패 시 `HTTP 오류: <code>`만 표시하고
  응답 본문은 사용자 화면에 노출하지 않는다.
- timeout은 1~3600초 범위로 강제한다(`clampTimeoutSec`).
- HTTP 리다이렉트를 따르지 않는다(`QNetworkRequest::ManualRedirectPolicy`). 로컬 주소가
  외부나 다른 호스트로 302 리다이렉트되는 우회를 막기 위해서다.
- 응답 본문 크기는 4 MiB로 제한하고, 넘으면 즉시 중단하고 `응답 크기 초과`로 기록한다.
- 사용자가 취소하면 진행 중 요청을 중단하고 남은 모듈을 `건너뜀(사용자 취소)`으로 남긴다.

## Excel·파일 안전

- 포트 설명·이름·방향은 수식 주입(`=`, `+`, `-`, `@`)을 피하도록 클립보드 내보내기에서
  접두사 `'`를 붙인다. 클립보드에는 HTML 표(수식 방지·HTML 이스케이프 적용)와 TSV를 함께 넣는다.
- Excel 셀 쓰기·자동 필터 반환값(`lxw_error`)을 확인해 실패를 상위로 전달하고, 숫자로 보일 수
  있는 문자열 변환(`std::stod`) 실패 시 예외로 중단하지 않고 문자열 셀로 기록한다.
- 저장 시 임시 파일 교체, 백업, 파일 잠금 감지, 저장 후 변경 감지(`_checked`)로
  사용자 파일 덮어쓰기를 최소화한다. Excel과 txt 보고서 중 뒤쪽 커밋이 실패하면 Excel을
  백업 복원(또는 새 파일 삭제)으로 롤백하고, 복구 실패 시 두 파일의 상태를 오류에 기록한다.
- 임시 작업 디렉터리는 매 실행 고유 이름으로 만들고 생성에 성공한 경우에만 사용·정리한다.

## 취약점 제보

보안 문제(예: 원격 차단 우회, 자격 증명 노출, 수식 주입, 경로 순회)는 공개 이슈에
민감한 정보를 남기지 말고 저장소 관리자에게 비공개로 제보한다. 제보 시 다음을 포함한다:

- 영향받는 버전/커밋과 `VPE_COMPANY_PC` 설정 값
- 재현 절차와 입력 파일(민감 사내 소스는 마스킹)
- 기대 동작과 실제 동작, 가능하면 로그(API 키 제거)

확인 후 수정·기여자 안내를 회신한다.
