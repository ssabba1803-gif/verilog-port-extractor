#include "ClipboardEncoder.h"
#include "FormulaGuard.h"
#include "PortsTable.h"

namespace vpe {
namespace {
std::string escapeHtml(const std::string& s) {
  std::string out;
  for (char c : s) {
    if (c == '&') { out += "&amp;"; continue; }
    if (c == '<') { out += "&lt;"; continue; }
    if (c == '>') { out += "&gt;"; continue; }
    if (c == '"') { out += "&quot;"; continue; }
    if (c == '\'') { out += "&#39;"; continue; }
    if (c == '\n' || c == '\r' || c == '\t') { out += " "; continue; }
    out.push_back(c);
  }
  return out;
}

std::string cellHtml(const std::string& text, bool numeric) {
  std::string align = numeric ? "right" : "left";
  std::string css = "border:1px solid #999999;padding:4px 8px;"
      "vertical-align:middle;text-align:" + align + ";";
  return "<td style=\"" + css + "\">" +
         escapeHtml(guardFormula(text)) + "</td>";
}

std::string headHtml(const char* text) {
  std::string css = "border:1px solid #999999;padding:4px 8px;"
      "background-color:#E8E8E8;font-weight:bold;text-align:center;"
      "white-space:nowrap;";
  return "<td style=\"" + css + "\">" + text + "</td>";
}
}  // namespace

std::string encodeHtmlTable(const ModuleInfo& m,
                            const std::vector<int>& rowIndices,
                            bool includeHeader) {
  std::string out = "<html><head><meta charset=\"utf-8\"></head><body>";
  out += "<table border=\"1\" cellspacing=\"0\" cellpadding=\"4\" "
         "style=\"border-collapse:collapse;font-family:'Malgun Gothic',"
         "Arial,sans-serif;font-size:11pt;\">";
  if (includeHeader) {
    out += "<tr>" + headHtml("Direction") + headHtml("Bit Depth") +
           headHtml("Signal Name") + "</tr>";
  }
  auto rows = buildPortsRows(m);
  for (size_t i = 0; i < rows.size(); ++i) {
    bool take = rowIndices.empty();
    for (int idx : rowIndices) {
      if (idx >= 0 && static_cast<size_t>(idx) == i) { take = true; }
    }
    if (!take) { continue; }
    const PortsRow& r = rows[i];
    const bool numeric = isNumericText(r.bitDepth);
    out += "<tr>" + cellHtml(r.direction, false) +
           cellHtml(r.bitDepth, numeric) + cellHtml(r.name, false) + "</tr>";
  }
  out += "</table></body></html>";
  return out;
}
}  // namespace vpe
