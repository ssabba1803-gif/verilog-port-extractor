import QtQuick
import QtQuick.Layouts

RowLayout {
  id: bar
  property var ui: ({})
  spacing: 10

  ToggleSwitch {
    checked: bar.ui.llmEnabled !== false
    onToggled: function (v) { app.setOption("llmEnabled", v) }
  }
  Text {
    text: "LLM 점검"
    color: Theme.textBody
    font.pixelSize: 12
  }
  StatusBadge {
    visible: (bar.ui.llmBadge || "").length > 0
    kind: bar.ui.llmBadgeKind || "warning"
    label: bar.ui.llmBadge || ""
  }
  Text {
    Layout.fillWidth: true
    text: bar.ui.llmSummary || bar.ui.llmStatus || ""
    color: Theme.textBody
    font.pixelSize: 12
    elide: Text.ElideRight
  }
  PillButton {
    visible: bar.ui.llmCancelable === true
    text: "점검 취소"
    onClicked: app.cancelLlm()
  }
}
