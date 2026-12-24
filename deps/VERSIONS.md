# 의존성 버전 고정 표

착수 시점(2026-12-24) 기준 **권장 고정 버전**이다. 빌드 중 다운로드는 금지하며,
인터넷이 되는 PC에서 아래 태그/커밋으로 받아 `third_party/`에 복사해 반입한다.
**오프라인 재현성 원칙**: 태그만 적지 말고 실제 반입한 커밋 SHA와 내려받은 파일의
SHA-256, 반입일, 반입자, 실제 빌드에 쓴 Qt/MSVC 버전을 기록란에 함께 남긴다.
아직 확인하지 않은 실제 SHA는 추측하지 말고 `반입 시 기입`으로 표기한다.

| 라이브러리 | 용도 | 고정 버전(권장) | 라이선스 | 반입 위치 / CMake |
|---|---|---|---|---|
| slang | Verilog/SV 파서 (C++ 라이브러리) | **v9.0** (태그명 `v9.0`) | MIT | `third_party/slang`, target `slang` |
| libxlsxwriter | Excel 쓰기 | **v1.2.2** (ZLIB 1.2.8+ 필요) | BSD-2-Clause | `third_party/libxlsxwriter`, target `xlsxwriter` |
| OpenXLSX | Excel 읽기/비교 | **v0.3.2** (구버전 `1.1.5` 기재 오류 정정) | BSD-3-Clause | `third_party/OpenXLSX`, target `OpenXLSX` |
| GoogleTest | 단위/통합 테스트 | **v1.15.2** (태그 확인됨) | BSD-3-Clause | `third_party/googletest`, target `gtest_main` |
| Qt | GUI(Qt Quick), Core/Network | 6.5 이상 (검증 기준 **6.8.0 LTS**, `msvc2022_64`) | LGPLv3 / 상용 | 설치본, `Qt6_DIR` |
| MSVC / GCC | 컴파일러 | MSVC 2022 (VS 17, x64) / Linux GCC 13 | — | `CMakePresets.json` |

## 반입 기록란 (반입 시 채운다)

| 라이브러리 | 반입 태그/커밋 SHA | SHA-256 | 반입일 | 반입자 | 실제 Qt/MSVC(또는 GCC) 버전 |
|---|---|---|---|---|---|
| slang | 반입 시 기입 (`v9.0` 기준) | 반입 시 기입 | 반입 시 기입 | | 반입 시 기입 |
| libxlsxwriter | 반입 시 기입 (`v1.2.2` 기준) | 반입 시 기입 | 반입 시 기입 | | 반입 시 기입 |
| OpenXLSX | 반입 시 기입 (`v0.3.2` 기준) | 반입 시 기입 | 반입 시 기입 | | 반입 시 기입 |
| GoogleTest | 반입 시 기입 (`v1.15.2` 기준) | 반입 시 기입 | 반입 시 기입 | | 반입 시 기입 |
| Qt | 반입 시 기입 (`6.8.0` 기준) | 반입 시 기입 | 반입 시 기입 | | 반입 시 기입 |

## 전이 의존성 (오프라인 추가 반입 대상)

아래 라이브러리는 `third_party/`에 직접 넣지 않아도 되지만, 구성 단계에서
네트워크로 내려받지 않도록 미리 받아 두거나 시스템 패키지/vcpkg로 준비해야 한다.

- **slang v9.0**: CMake 구성 시 FetchContent로 **fmt 11.2.0**과
  **mimalloc v2.2.3**을 내려받는다. 오프라인 PC에서는 두 소스를 미리 받아
  `FETCHCONTENT_SOURCE_DIR_FMT`, `FETCHCONTENT_SOURCE_DIR_MIMALLOC` 등으로 경로를
  지정하거나 `third_party/`에 함께 복사해 둔다.
- **libxlsxwriter v1.2.2**: **ZLIB 1.2.8 이상**이 필요하다. Windows는 별도로
  ZLIB를 반입해야 한다(예: vcpkg `zlib:x64-windows`). Linux는 `zlib1g-dev`.
- **OpenXLSX v0.3.2**: pugixml / zippy / nowide가 소스에 내장되어 있어 오프라인 반입에
  유리하다. **v0.5.1**은 구성 시 네트워크 fetch(의존성 다운로드)가 발생하므로 쓰지 않는다.
- **GoogleTest v1.15.2**: 추가 전이 의존성 없음(자체 완결).
- **Qt 6.8.0**: Core/Network는 항상 필요, GUI 빌드(`VPE_BUILD_GUI=ON`)면 Quick 모듈도 필요.

## 라이선스 주의

- Qt: LGPL 조건에 맞춰 DLL 동적 링크를 유지하고, Qt 소스 수정분은 공개한다.
- LLM 모델(Qwen, Claude)은 이 저장소에 포함하지 않는다. 배포 전 사내 절차로 확인한다.
- slang은 MIT, libxlsxwriter/OpenXLSX/GoogleTest는 BSD 계열이다.
