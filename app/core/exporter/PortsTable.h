#pragma once
#include <string>
#include <vector>
#include "../types/ModuleInfo.h"

namespace vpe {
struct PortsRow {
  std::string direction;
  std::string bitDepth;
  std::string name;
};

struct DetailsRow {
  std::string moduleName;
  std::string sourceFile;
  std::string sourceLine;
  std::string direction;
  std::string bitDepth;
  std::string signalName;
  std::string declaration;
  std::string range;
  std::string array;
  std::string dataType;
  std::string parseStatus;
  std::string warning;
  std::string comment;
};

std::string bitDepthText(const PortInfo& p);
bool isNumericText(const std::string& s);
bool parseDoubleStrict(const std::string& s, double& out);
std::vector<PortsRow> buildPortsRows(const ModuleInfo& m);
std::vector<DetailsRow> buildDetailsRows(
    const std::vector<ModuleInfo>& modules);
}  // namespace vpe
