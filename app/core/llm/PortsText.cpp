#include "PortsText.h"
#include <string>

namespace vpe {
std::string portLine(const PortInfo& p) {
  std::string w = p.widthKnown ? std::to_string(p.bitDepth) : "unknown";
  return p.direction + "|" + w + "|" + p.name + "|" + p.comment;
}

std::string portsAsLines(const std::vector<PortInfo>& ports) {
  std::string out;
  for (const PortInfo& p : ports) { out += portLine(p) + "\n"; }
  return out;
}
}  // namespace vpe
