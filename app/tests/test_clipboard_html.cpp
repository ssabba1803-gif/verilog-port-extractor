#include <gtest/gtest.h>
#include "exporter/ClipboardEncoder.h"

using namespace vpe;

TEST(ClipboardHtml, TableHasHeaderStylesAndEscaping) {
  ModuleInfo m;
  m.name = "top";
  PortInfo p1;
  p1.direction = "input";
  p1.name = "clk";
  p1.bitDepth = 1;
  p1.widthKnown = true;
  PortInfo p2;
  p2.direction = "output";
  p2.name = "y<z>&\"q\"";
  p2.bitDepth = 8;
  p2.widthKnown = true;
  PortInfo p3;
  p3.direction = "input";
  p3.name = "=cmd";
  p3.widthKnown = false;
  m.ports = {p1, p2, p3};
  std::string html = encodeHtmlTable(m, {}, true);
  EXPECT_NE(html.find("<table"), std::string::npos);
  EXPECT_NE(html.find("border-collapse:collapse"), std::string::npos);
  EXPECT_NE(html.find("font-weight:bold"), std::string::npos);
  EXPECT_NE(html.find("background-color:#E8E8E8"), std::string::npos);
  EXPECT_NE(html.find(">Direction<"), std::string::npos);
  EXPECT_NE(html.find(">Bit Depth<"), std::string::npos);
  EXPECT_NE(html.find(">Signal Name<"), std::string::npos);
  EXPECT_NE(html.find(">clk<"), std::string::npos);
  EXPECT_EQ(html.find("Description"), std::string::npos);
  EXPECT_NE(html.find("y&lt;z&gt;&amp;&quot;q&quot;"), std::string::npos);
  EXPECT_NE(html.find("&#39;=cmd"), std::string::npos);
  EXPECT_NE(html.find("text-align:right"), std::string::npos);
  std::string partial = encodeHtmlTable(m, {1}, false);
  EXPECT_EQ(partial.find("Direction"), std::string::npos);
  EXPECT_NE(partial.find(">y&lt;z&gt;"), std::string::npos);
  EXPECT_EQ(partial.find("clk"), std::string::npos);
}
