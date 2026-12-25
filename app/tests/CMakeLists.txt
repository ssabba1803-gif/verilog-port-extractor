set(VPE_TEST_SOURCES
  "test_reader.cpp"
  "test_input_preparer.cpp"
  "test_expr_width.cpp"
  "test_width_columns.cpp"
  "test_width_symbolic.cpp"
  "test_verilog_policy.cpp"
  "test_preflight_ports.cpp"
  "test_comments_selector.cpp"
  "test_validator.cpp"
  "test_diff.cpp"
  "test_export_text.cpp"
  "test_clipboard_html.cpp"
  "test_file_guard.cpp"
  "test_pipeline.cpp"
  "test_pipeline_children.cpp"
  "test_save.cpp"
  "test_save_new.cpp"
  "test_expected.cpp"
  "test_cli_options.cpp"
  "test_source_scan.cpp"
  "../cli/CliOptions.cpp"
  "fixture_util.h"
  "fake_frontend.h"
)

find_package(GTest QUIET)
if(NOT GTest_FOUND AND EXISTS "${VPE_DEPS_DIR}/googletest/CMakeLists.txt")
  set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
  add_subdirectory("${VPE_DEPS_DIR}/googletest"
                   "${CMAKE_BINARY_DIR}/deps/googletest" EXCLUDE_FROM_ALL)
  set(VPE_GTEST_TARGETS gtest gtest_main)
elseif(GTest_FOUND)
  set(VPE_GTEST_TARGETS GTest::gtest GTest::gtest_main)
else()
  message(WARNING "GoogleTest 없음: app/tests 빌드를 생략합니다")
  return()
endif()

add_executable(vpe_tests ${VPE_TEST_SOURCES})
target_link_libraries(vpe_tests PRIVATE vpe_core ${VPE_GTEST_TARGETS})
target_compile_definitions(vpe_tests PRIVATE
  VPE_FIXTURE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/fixtures"
  VPE_EXPECTED_DIR="${CMAKE_CURRENT_SOURCE_DIR}/expected"
  VPE_SOURCE_DIR="${CMAKE_SOURCE_DIR}"
)
add_test(NAME vpe_tests COMMAND vpe_tests)
