# 의존성 버전 고정 표

착수 시점(2026-12-24) 기준 **권장 고정 버전**이다. 사내망 반입 시 태그를 확인하고,
실제 반입한 커밋·SHA-256을 이 표에 함께 기록한다. 빌드 중 다운로드는 금지한다.

| 라이브러리 | 용도 | 권장 버전(후보) | 라이선스 | 반입 위치 / CMake |
|---|---|---|---|---|
| slang | Verilog/SV 파서 (C++ 라이브러리) | v9.0.0 (또는 반입 시점 최신 안정 태그) | MIT | `third_party/slang`, target `slang` |
| libxlsxwriter | Excel 쓰기 | 1.2.2 | BSD-2-Clause | `third_party/libxlsxwriter`, target `xlsxwriter` |
| OpenXLSX | Excel 읽기/비교 | 1.1.5 | BSD-3-Clause | `third_party/OpenXLSX`, target `OpenXLSX` |
| GoogleTest | 단위/통합 테스트 | v1.15.2 | BSD-3-Clause | `third_party/googletest`, target `gtest_main` |
| Qt | GUI(Qt Quick), Network | 6.5 이상 (검증 기준 6.8.0 LTS, msvc2022_64) | LGPLv3 / 상용 | 설치본, `Qt6_DIR` |

## 기록란 (반입 시 채운다)

| 라이브러리 | 반입 태그/커밋 | SHA-256 | 반입일 | 반입자 |
|---|---|---|---|---|
| slang | | | | |
| libxlsxwriter | | | | |
| OpenXLSX | | | | |
| GoogleTest | | | | |
| Qt | | | | |

## 라이선스 주의

- Qt: LGPL 조건에 맞춰 DLL 동적 링크를 유지하고, Qt 소스 수정분은 공개한다.
- LLM 모델(Qwen, Claude)은 이 저장소에 포함하지 않는다. 배포 전 사내 절차로 확인한다.
- slang은 MIT, libxlsxwriter/OpenXLSX/GoogleTest는 BSD 계열이다.
