set(VPE_CORE_SOURCES
  "exporter/ClipboardEncoder.cpp"
  "exporter/ClipboardEncoder.h"
  "exporter/ClipboardHtml.cpp"
  "exporter/DiffEngine.cpp"
  "exporter/DiffEngine.h"
  "exporter/ExcelBook.h"
  "exporter/ExcelChangesSheet.cpp"
  "exporter/ExcelDetailsSheet.cpp"
  "exporter/ExcelPortsSheet.cpp"
  "exporter/ExcelReportSheet.cpp"
  "exporter/ExcelSheets.h"
  "exporter/ExcelWriter.cpp"
  "exporter/ExcelWriter.h"
  "exporter/FormulaGuard.cpp"
  "exporter/FormulaGuard.h"
  "exporter/PortsTable.cpp"
  "exporter/PortsTable.h"
  "exporter/PreviousDetails.cpp"
  "exporter/PreviousInternal.h"
  "exporter/PreviousReader.cpp"
  "exporter/PreviousReader.h"
  "exporter/ReportBuilder.cpp"
  "exporter/ReportBuilder.h"
  "exporter/SheetNames.cpp"
  "exporter/SheetNames.h"
  "exporter/TextReportWriter.cpp"
  "exporter/TextReportWriter.h"
  "file_guard/BackupPlanner.cpp"
  "file_guard/BackupPlanner.h"
  "file_guard/FileGuard.cpp"
  "file_guard/FileGuard.h"
  "file_guard/FileHash.cpp"
  "file_guard/FileHash.h"
  "file_guard/FileLockChecker.cpp"
  "file_guard/FileLockChecker.h"
  "file_guard/PathUtil.cpp"
  "file_guard/PathUtil.h"
  "file_guard/TempPaths.cpp"
  "file_guard/TempPaths.h"
  "file_guard/TextFile.cpp"
  "file_guard/TextFile.h"
  "file_guard/TimeStamp.cpp"
  "file_guard/TimeStamp.h"
  "json/JsonParser.h"
  "json/JsonParserArray.cpp"
  "json/JsonParserClass.h"
  "json/JsonParserCore.cpp"
  "json/JsonParserScalars.cpp"
  "json/JsonValue.cpp"
  "json/JsonValue.h"
  "parser/CommentMatcher.cpp"
  "parser/CommentMatcher.h"
  "parser/CommentMatcherLead.cpp"
  "parser/ExprArith.cpp"
  "parser/ExprArith.h"
  "parser/ExprEvaluator.h"
  "parser/ExprResult.h"
  "parser/ExprToken.h"
  "parser/ExprTokenizer.cpp"
  "parser/ExprTokenizer.h"
  "parser/ExpressionEval.cpp"
  "parser/ExpressionEval.h"
  "parser/ExpressionEvalAdd.cpp"
  "parser/ExpressionEvalMul.cpp"
  "parser/ExpressionEvalPrimary.cpp"
  "parser/Frontend.h"
  "parser/ModuleFinder.cpp"
  "parser/ModuleFinder.h"
  "parser/ModuleRanges.cpp"
  "parser/ModuleSelector.cpp"
  "parser/ModuleSelector.h"
  "parser/ModuleSelectorPick.cpp"
  "parser/PortExtractor.cpp"
  "parser/PortExtractor.h"
  "parser/RangeParser.cpp"
  "parser/RangeParser.h"
  "parser/RangeParserInner.cpp"
  "parser/SelectorInternal.h"
  "parser/SlangCollect.cpp"
  "parser/SlangCollectInternal.h"
  "parser/SlangCollectParts.cpp"
  "parser/SlangFrontend.cpp"
  "parser/SlangFrontend.h"
  "parser/SlangInternal.h"
  "parser/SlangPortFill.cpp"
  "parser/SlangPortSource.cpp"
  "parser/SlangPortSourceInternal.h"
  "parser/SlangPortSourceScan.cpp"
  "parser/SourceSnapshot.cpp"
  "parser/SourceSnapshot.h"
  "parser/SourceSanitizer.cpp"
  "parser/SourceSanitizer.h"
  "parser/VerilogKeywordRule.cpp"
  "parser/VerilogKeywordRule.h"
  "parser/VerilogKeywordRuleDecl.cpp"
  "parser/VerilogPreflight.cpp"
  "parser/VerilogPreflight.h"
  "parser/VerilogPreflightArray.cpp"
  "parser/VerilogPreflightKw.cpp"
  "parser/VerilogPreflightOps.cpp"
  "parser/VerilogPreflightPorts.cpp"
  "parser/WidthCalculator.cpp"
  "parser/WidthCalculator.h"
  "parser/WidthDetail.cpp"
  "parser/WidthDetail.h"
  "parser/WidthDimEval.cpp"
  "parser/WidthDimEval.h"
  "parser/WidthDimState.cpp"
  "parser/WidthDims.cpp"
  "parser/WidthInternal.h"
  "parser/WidthScalar.cpp"
  "parser/WidthSymbolic.cpp"
  "parser/WidthSymbolic.h"
  "parser/WidthSymbolicDim.cpp"
  "pipeline/ExtractPipeline.h"
  "pipeline/PipelineAnalyze.cpp"
  "pipeline/PipelineAnalyzeUtil.cpp"
  "pipeline/PipelineCommit.cpp"
  "pipeline/PipelineCommit.h"
  "pipeline/PipelineCommitPair.cpp"
  "pipeline/PipelineDiag.cpp"
  "pipeline/PipelineExtract.cpp"
  "pipeline/PipelineInternal.h"
  "pipeline/PipelineModules.cpp"
  "pipeline/PipelineSave.cpp"
  "pipeline/PipelineSaveUtil.cpp"
  "pipeline/PipelineUtil.cpp"
  "reader/Cp949Codec.cpp"
  "reader/Cp949Codec.h"
  "reader/EncodingDetector.cpp"
  "reader/EncodingDetector.h"
  "reader/EncodingKind.h"
  "reader/InputPreparer.cpp"
  "reader/InputPreparer.h"
  "reader/SourceReader.cpp"
  "reader/SourceReader.h"
  "types/ChangeEntry.h"
  "types/Diagnostic.h"
  "types/ExtractConfig.h"
  "types/ExtractResult.h"
  "types/ModuleInfo.h"
  "types/PortInfo.h"
  "types/PreviousPort.h"
  "types/RawModule.h"
  "types/RawPort.h"
  "types/Severity.h"
  "types/WidthState.h"
  "validator/DiagnosticMapper.cpp"
  "validator/DiagnosticMapper.h"
  "validator/DiagnosticTable.cpp"
  "validator/DiagnosticTable.h"
  "validator/StructureValidator.cpp"
  "validator/StructureValidator.h"
)

add_library(vpe_core STATIC ${VPE_CORE_SOURCES})
target_include_directories(vpe_core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")

# --- 오프라인 반입 의존성 연결 (없으면 해당 어댑터만 스텁으로 빌드) ---
if(EXISTS "${VPE_DEPS_DIR}/slang/CMakeLists.txt")
  add_subdirectory("${VPE_DEPS_DIR}/slang"
                   "${CMAKE_BINARY_DIR}/deps/slang" EXCLUDE_FROM_ALL)
  target_compile_definitions(vpe_core PUBLIC VPE_HAS_SLANG)
  if(TARGET slang::slang)
    target_link_libraries(vpe_core PUBLIC slang::slang)
  else()
    target_link_libraries(vpe_core PUBLIC slang)
  endif()
else()
  message(STATUS "slang 미반입: SlangFrontend 스텁으로 빌드")
endif()

if(EXISTS "${VPE_DEPS_DIR}/libxlsxwriter/CMakeLists.txt")
  add_subdirectory("${VPE_DEPS_DIR}/libxlsxwriter"
                   "${CMAKE_BINARY_DIR}/deps/libxlsxwriter" EXCLUDE_FROM_ALL)
  target_compile_definitions(vpe_core PUBLIC VPE_HAS_XLSXWRITER)
  target_link_libraries(vpe_core PRIVATE xlsxwriter)
else()
  message(STATUS "libxlsxwriter 미반입: Excel 쓰기 스텁으로 빌드")
endif()

if(EXISTS "${VPE_DEPS_DIR}/OpenXLSX/CMakeLists.txt")
  add_subdirectory("${VPE_DEPS_DIR}/OpenXLSX"
                   "${CMAKE_BINARY_DIR}/deps/OpenXLSX" EXCLUDE_FROM_ALL)
  # OpenXLSX v0.3.2는 GCC 13/Clang에서 <cstdint> 누락으로 컴파일되지 않는다.
  if(TARGET OpenXLSX AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(OpenXLSX PRIVATE -include cstdint)
  endif()
  target_compile_definitions(vpe_core PRIVATE VPE_HAS_OPENXLSX)
  if(TARGET OpenXLSX::OpenXLSX)
    target_link_libraries(vpe_core PRIVATE OpenXLSX::OpenXLSX)
  else()
    target_link_libraries(vpe_core PRIVATE OpenXLSX)
  endif()
else()
  message(STATUS "OpenXLSX 미반입: 이전 Excel 읽기 스텁으로 빌드")
endif()
