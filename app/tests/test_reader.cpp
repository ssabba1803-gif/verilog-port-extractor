#include <gtest/gtest.h>
#include <filesystem>
#include "file_guard/TextFile.h"
#include "reader/EncodingDetector.h"
#include "reader/FileListParser.h"
#include "reader/InputPreparer.h"

using namespace vpe;
namespace fs = std::filesystem;

TEST(EncodingDetector, Utf8AndBom) {
  EXPECT_EQ(detectEncoding("module top; endmodule\n"),
            EncodingKind::Utf8);
  std::string bom("\xEF\xBB\xBFmodule a;");
  EXPECT_EQ(detectEncoding(bom), EncodingKind::Utf8Bom);
  EXPECT_EQ(stripUtf8Bom(bom), "module a;");
}

TEST(EncodingDetector, Cp949) {
  std::string s = "// ";
  s.push_back(static_cast<char>(0xC7));
  s.push_back(static_cast<char>(0xD1));
  EXPECT_FALSE(isValidUtf8(s));
  EXPECT_TRUE(looksLikeCp949(s));
  EXPECT_EQ(detectEncoding(s), EncodingKind::Cp949);
}

TEST(EncodingDetector, UnknownBytes) {
  std::string s;
  s.push_back(static_cast<char>(0xFF));
  s.push_back(static_cast<char>(0xFE));
  s.push_back(static_cast<char>(0xC0));
  EXPECT_EQ(detectEncoding(s), EncodingKind::Unknown);
}

TEST(FileListParser, ParsesIncludeDefineAndFiles) {
  std::string text = "+incdir+inc+rtl/inc\n+define+WIDTH=16+SIM\n"
                     "./a.sv // main\n\"b file.sv\"\n";
  FileListResult r = parseFileList("/proj/src/list.f", text);
  ASSERT_EQ(r.includeDirs.size(), 2u);
  EXPECT_EQ(r.includeDirs[0], "/proj/src/inc");
  EXPECT_EQ(r.includeDirs[1], "/proj/src/rtl/inc");
  EXPECT_EQ(r.defines["WIDTH"], "16");
  EXPECT_EQ(r.defines["SIM"], "1");
  ASSERT_EQ(r.files.size(), 2u);
  EXPECT_EQ(r.files[0], "/proj/src/a.sv");
  EXPECT_EQ(r.files[1], "/proj/src/b file.sv");
}

TEST(FileListParser, HandlesCrlfAndQuotedDoubleSlash) {
  std::string text = "+incdir+inc\r\n+define+W=8\r\n"
                     "\"dir//a.sv\" // tail\r\n\"b c.sv\"\r\n";
  FileListResult r = parseFileList("/proj/src/list.f", text);
  ASSERT_EQ(r.defines.count("W"), 1u);
  EXPECT_EQ(r.defines["W"], "8");
  ASSERT_EQ(r.files.size(), 2u);
  EXPECT_EQ(r.files[0], "/proj/src/dir/a.sv");
  EXPECT_EQ(r.files[1], "/proj/src/b c.sv");
}

TEST(InputPreparer, RecognizesUppercaseFFileList) {
  fs::path dir = fs::temp_directory_path() / "vpe_f_list_test";
  fs::remove_all(dir);
  fs::create_directories(dir);
  writeAllBytes((dir / "top.sv").string(), "module top; endmodule\n");
  writeAllBytes((dir / "list.F").string(), "top.sv\r\n");
  ExtractConfig cfg;
  cfg.inputFiles = {(dir / "list.F").string()};
  PreparedInputs prep = prepareInputs(cfg, (dir / "tmp").string());
  EXPECT_TRUE(prep.ok);
  ASSERT_EQ(prep.sources.size(), 1u);
  EXPECT_NE(prep.sources[0].path.find("top.sv"), std::string::npos);
  cleanupPrepared(prep);
  fs::remove_all(dir);
}
