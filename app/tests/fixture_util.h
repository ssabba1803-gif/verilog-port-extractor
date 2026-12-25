#pragma once
#include <gtest/gtest.h>
#include <cstdio>
#include <string>
#include <vector>
#include "exporter/PortsTable.h"
#include "json/JsonParser.h"
#include "types/ExtractResult.h"
#include "types/ModuleInfo.h"

namespace fixtureutil {
inline std::string pickFixture(const std::string& fxDir,
                               const std::string& stem) {
  for (const char* ext : {".v", ".sv"}) {
    std::string p = fxDir + "/" + stem + ext;
    FILE* f = std::fopen(p.c_str(), "rb");
    if (f != nullptr) {
      std::fclose(f);
      return p;
    }
  }
  return "";
}

inline bool widthMatches(const vpe::PortInfo& p, const vpe::JsonValue& w) {
  if (w.type == vpe::JsonType::String) {
    return !p.widthKnown && vpe::bitDepthText(p) == w.str();
  }
  return p.widthKnown && p.bitDepth == static_cast<int>(w.number);
}

inline const vpe::ModuleInfo* findModule(const vpe::ExtractResult& res,
                                         const std::string& name) {
  for (const vpe::ModuleInfo& m : res.modules) {
    if (m.name == name) { return &m; }
  }
  return nullptr;
}

inline void comparePorts(const vpe::ModuleInfo& m,
                         const vpe::JsonValue& ports,
                         bool skipComments, const std::string& stem) {
  ASSERT_EQ(m.ports.size(), ports.items.size()) << stem;
  for (size_t i = 0; i < ports.items.size(); ++i) {
    const vpe::JsonValue& ep = ports.items[i];
    const vpe::PortInfo& p = m.ports[i];
    EXPECT_EQ(p.name, ep.find("name")->str()) << stem;
    EXPECT_EQ(p.direction, ep.find("direction")->str()) << stem;
    EXPECT_TRUE(widthMatches(p, *ep.find("width"))) << stem << ":" << p.name;
    EXPECT_EQ(p.parseStatus, ep.find("status")->str()) << stem;
    if (skipComments) { continue; }
    const vpe::JsonValue* c = ep.find("comment");
    if (c != nullptr) { EXPECT_EQ(p.comment, c->str()) << stem; }
  }
}
}  // namespace fixtureutil
