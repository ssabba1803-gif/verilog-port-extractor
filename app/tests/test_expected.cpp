#include <gtest/gtest.h>
#include <cstdio>
#include <filesystem>
#include "file_guard/TextFile.h"
#include "fixture_util.h"
#include "json/JsonParser.h"
#include "parser/SlangFrontend.h"
#include "pipeline/ExtractPipeline.h"

using namespace vpe;
namespace fs = std::filesystem;

TEST(ExpectedFixtures, MatchSlangPipeline) {
  std::string fxDir = VPE_FIXTURE_DIR;
  fs::path exDir(VPE_EXPECTED_DIR);
  int checked = 0;
  for (const auto& entry : fs::directory_iterator(exDir)) {
    if (entry.path().extension() != ".json") { continue; }
    std::string stem = entry.path().stem().string();
    std::string text;
    ASSERT_TRUE(readAllBytes(entry.path().string(), text)) << stem;
    auto doc = parseJson(text);
    ASSERT_TRUE(doc.has_value()) << stem;
    std::string fixture = fixtureutil::pickFixture(fxDir, stem);
    ASSERT_FALSE(fixture.empty()) << stem;
    ExtractConfig cfg;
    cfg.inputFiles = {fixture};
    const JsonValue* defs = doc->find("defines");
    if (defs != nullptr) {
      for (const auto& kv : defs->fields) {
        cfg.defines[kv.first] = kv.second.str();
      }
    }
    SlangFrontend fe;
    ExtractResult res = analyzeInputs(cfg, fe,
        (fs::temp_directory_path() / "vpe_expected_tmp").string());
    if (res.parserVersion.find("미연결") != std::string::npos) {
      GTEST_SKIP() << "slang 미연결 빌드: 반입 후 fixture 비교 실행";
    }
    ++checked;
    std::string sev = doc->find("severity")->str();
    if (sev == "error") {
      EXPECT_EQ(res.status, "error") << stem;
      EXPECT_TRUE(res.modules.empty()) << stem;
      continue;
    }
    if (sev == "warning") {
      EXPECT_NE(res.status, "error") << stem;
    } else {
      EXPECT_EQ(res.status, "ok") << stem;
    }
    if (doc->find("needsModuleChoice") != nullptr) {
      EXPECT_TRUE(res.needsModuleChoice) << stem;
      continue;
    }
    const ModuleInfo* mi =
        fixtureutil::findModule(res, doc->find("module")->str());
    ASSERT_NE(mi, nullptr) << stem;
    const JsonValue* rc = doc->find("reasonContains");
    if (rc != nullptr) {
      EXPECT_NE(mi->selectionReason.find(rc->str()), std::string::npos);
    }
    const JsonValue* skip = doc->find("skipComments");
    bool skipComments = skip != nullptr && skip->flag();
    fixtureutil::comparePorts(*mi, *doc->find("ports"), skipComments,
                              stem);
  }
  EXPECT_GT(checked, 0);
}
