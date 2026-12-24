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
      "사용법: port_extract input.sv [--top NAME]... [-I dir]... "
      "[-D NAME=VAL]... [--profile NAME]\n"
      "종료 코드: 0 성공, 1 경고 있는 성공, 2 오류\n");
}

CliOptionsResult parseCli(int argc, char** argv) {
  CliOptionsResult res;
  for (int i = 1; i < argc; ++i) {
    std::string a = argv[i];
    if (a == "--help" || a == "-h") { res.help = true; continue; }
    if (a == "--top" && i + 1 < argc) {
      res.config.topModules.push_back(argv[++i]);
      continue;
    }
    if (startsWith(a, "--top=")) {
      res.config.topModules.push_back(a.substr(6));
      continue;
    }
    if (a == "-I" && i + 1 < argc) {
      res.config.includeDirs.push_back(argv[++i]);
      continue;
    }
    if (startsWith(a, "-I") && a.size() > 2) {
      res.config.includeDirs.push_back(a.substr(2));
      continue;
    }
    if (a == "-D" && i + 1 < argc) {
      addDefine(res.config, argv[++i]);
      continue;
    }
    if (startsWith(a, "-D") && a.size() > 2) {
      addDefine(res.config, a.substr(2));
      continue;
    }
    if (a == "--profile" && i + 1 < argc) {
      res.profileName = argv[++i];
      continue;
    }
    if (startsWith(a, "--profile=")) {
      res.profileName = a.substr(10);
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
    res.error = "입력 파일이 필요합니다";
    return res;
  }
  res.config.profileName = res.profileName;
  res.config.llmEnabled = !res.profileName.empty();
  return res;
}
