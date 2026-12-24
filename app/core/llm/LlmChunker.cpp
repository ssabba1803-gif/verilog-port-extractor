#include "LlmChunker.h"
#include "PortsText.h"

namespace vpe {
std::vector<std::vector<PortInfo>> splitPortChunks(
    const std::vector<PortInfo>& ports, size_t maxChars) {
  std::vector<std::vector<PortInfo>> chunks;
  if (ports.empty()) { return chunks; }
  std::vector<PortInfo> cur;
  size_t used = 0;
  for (const PortInfo& p : ports) {
    size_t len = portLine(p).size() + 1;
    if (!cur.empty() && used + len > maxChars) {
      chunks.push_back(cur);
      cur.clear();
      used = 0;
    }
    cur.push_back(p);
    used += len;
  }
  chunks.push_back(cur);
  return chunks;
}
}  // namespace vpe
