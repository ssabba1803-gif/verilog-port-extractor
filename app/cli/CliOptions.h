#pragma once
#include <string>
#include "../core/types/ExtractConfig.h"

struct CliOptionsResult {
  bool help = false;
  bool ok = true;
  std::string error;
  vpe::ExtractConfig config;
};

CliOptionsResult parseCli(int argc, char** argv);
void printCliUsage();
