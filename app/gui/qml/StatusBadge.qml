import QtQuick

Row {
  id: badge
  property string kind: "warning"
  property string label: ""
  spacing: 6

  Text {
    anchors.verticalCenter: parent.verticalCenter
    text: badge.kind === "error" ? "⛔" : (badge.kind === "ok" ? "✔" : "▲")
    color: badge.kind === "error" ? Theme.danger
        : (badge.kind === "ok" ? Theme.accent : Theme.warn)
    font.pixelSize: 14
  }
  Text {
    anchors.verticalCenter: parent.verticalCenter
    text: badge.label
    color: badge.kind === "error" ? Theme.danger
        : (badge.kind === "ok" ? Theme.accent : Theme.warn)
    font.pixelSize: 13
  }
}
