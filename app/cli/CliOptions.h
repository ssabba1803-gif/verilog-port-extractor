#pragma once
#include <string>
#include <vector>
#include "../core/types/ExtractConfig.h"

struct CliOptionsResult {
  bool help = false;
  bool ok = true;
  std::string error;
  std::string profileName;
  vpe::ExtractConfig config;
};

CliOptionsResult parseCli(int argc, char** argv);
void printCliUsage();
