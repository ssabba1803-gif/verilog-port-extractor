cmake_minimum_required(VERSION 3.24)
project(verilog_port_extractor VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

set(VPE_DEPS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party"
    CACHE PATH "Vendored offline dependency sources")
option(VPE_BUILD_TESTS "Build GoogleTest suites" ON)
option(VPE_BUILD_GUI "Build Qt Quick GUI" ON)
option(VPE_BUILD_CLI "Build port_extract CLI" ON)
# 회사 PC 기본값: 원격 LLM 프로필 로드와 원격 LLM 요청을 차단한다.
# 집 개인 PC 빌드는 -DVPE_COMPANY_PC=OFF 또는 msvc-home-release 프리셋을 쓴다.
option(VPE_COMPANY_PC "Disable remote LLM profiles and remote LLM requests" ON)
if(VPE_COMPANY_PC)
  add_compile_definitions(VPE_COMPANY_PC)
endif()

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Network)
if(VPE_BUILD_GUI)
  find_package(Qt6 6.5 REQUIRED COMPONENTS Quick)
  find_package(Qt6 6.5 QUIET COMPONENTS QuickControls2)
endif()

if(MSVC)
  add_compile_options(/utf-8 /W4 /permissive-)
else()
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_subdirectory(app/core)

# Qt Network 기반 LLM 전송 계층 (GUI와 CLI가 함께 사용)
add_library(vpe_net STATIC
  "app/gui/backend/QtLlmTransport.h"
  "app/gui/backend/QtLlmTransport.cpp"
  "app/gui/backend/QtLlmTransportSend.cpp"
  "app/gui/backend/LlmService.h"
  "app/gui/backend/LlmService.cpp"
  "app/gui/backend/LlmServiceMap.cpp"
  "app/gui/backend/LlmServiceRun.cpp"
  "app/gui/backend/AppPaths.h"
  "app/gui/backend/AppPaths.cpp"
  "app/gui/backend/ConfigText.h"
  "app/gui/backend/ConfigText.cpp"
)
target_link_libraries(vpe_net PUBLIC vpe_core Qt6::Core Qt6::Network)

if(VPE_BUILD_GUI)
  add_subdirectory(app/gui)
endif()
if(VPE_BUILD_CLI)
  add_subdirectory(app/cli)
endif()
if(VPE_BUILD_TESTS)
  enable_testing()
  add_subdirectory(app/tests)
endif()
