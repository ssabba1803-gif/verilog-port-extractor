#pragma once
#include <string>
#include <vector>
#include "../core/types/ExtractConfig.h"

struct CliOptionsResult {
  bool help = false;
  bool ok = true;
  std::string error;
  vpe::ExtractConfig config;
};

// args[0]는 프로그램 이름이다. Windows에서도 UTF-8 인자를 그대로 받는다.
CliOptionsResult parseCli(const std::vector<std::string>& args);
void printCliUsage();
