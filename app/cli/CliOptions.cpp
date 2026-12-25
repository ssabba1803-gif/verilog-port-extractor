#include "CliOptions.h"
#include <cstdio>
#include <cstring>

namespace {
void addDefine(vpe::ExtractConfig& cfg, const std::string& item) {
  size_t eq = item.find('=');
  if (eq == std::string::npos) {
    cfg.defines[item] = "1";
    return;
  }
  cfg.defines[item.substr(0, eq)] = item.substr(eq + 1);
}

bool startsWith(const std::string& s, const char* p) {
  return s.rfind(p, 0) == 0;
}
}  // namespace

void printCliUsage() {
  std::printf(
      "사용법: port_extract input.v [--top NAME] [-D NAME=VAL]...\n"
      "  단일 Verilog(.v) 파일만 지원합니다.\n"
      "  종료 코드: 0 성공, 1 경고 있는 성공, 2 오류\n");
}

CliOptionsResult parseCli(const std::vector<std::string>& args) {
  CliOptionsResult res;
  for (size_t i = 1; i < args.size(); ++i) {
    const std::string& a = args[i];
    if (a == "--help" || a == "-h") { res.help = true; continue; }
    if (a == "--top" && i + 1 < args.size()) {
      res.config.topModules.push_back(args[++i]);
      continue;
    }
    if (startsWith(a, "--top=")) {
      res.config.topModules.push_back(a.substr(6));
      continue;
    }
    if (a == "-D" && i + 1 < args.size()) {
      addDefine(res.config, args[++i]);
      continue;
    }
    if (startsWith(a, "-D") && a.size() > 2) {
      addDefine(res.config, a.substr(2));
      continue;
    }
    if (startsWith(a, "-")) {
      res.ok = false;
      res.error = "알 수 없는 옵션: " + a;
      return res;
    }
    res.config.inputFiles.push_back(a);
  }
  if (res.help) { return res; }
  if (res.config.inputFiles.empty()) {
    res.ok = false;
    res.error = "입력 파일(.v)이 필요합니다";
    return res;
  }
  if (res.config.inputFiles.size() > 1) {
    res.ok = false;
    res.error = "단일 Verilog(.v) 파일 하나만 지정하세요";
    return res;
  }
  return res;
}
