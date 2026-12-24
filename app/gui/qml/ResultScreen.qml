import QtQuick
import QtQuick.Layouts

ColumnLayout {
  id: screen
  property var ui: ({})
  property bool headerOn: true

  spacing: 12

  RowLayout {
    Layout.fillWidth: true
    spacing: 12
    Text {
      text: screen.ui.moduleLabel || "결과"
      color: Theme.textMain
      font.pixelSize: 20
      font.bold: true
      Layout.fillWidth: true
    }
    StatusBadge {
      visible: (screen.ui.warningText || "").length > 0
      kind: "warning"
      label: screen.ui.warningText || ""
    }
    StatusBadge {
      visible: (screen.ui.errorText || "").length > 0
      kind: "error"
      label: "오류"
    }
    Text {
      text: screen.ui.llmStatus || ""
      color: Theme.textBody
      font.pixelSize: 12
    }
    PillButton {
      visible: screen.ui.llmCancelable === true
      text: "점검 취소"
      onClicked: app.cancelLlm()
    }
  }

  PortTable {
    Layout.fillWidth: true
    Layout.fillHeight: true
    onSelectionChanged: function (rows) { app.selectRows(rows) }
  }

  ResultActions {
    Layout.fillWidth: true
    ui: screen.ui
    headerOn: screen.headerOn
    onHeaderToggled: function (v) { screen.headerOn = v }
  }

  Text {
    visible: (screen.ui.errorText || "").length > 0
    Layout.fillWidth: true
    text: screen.ui.errorText || ""
    color: Theme.danger
    font.pixelSize: 13
    wrapMode: Text.Wrap
  }
}
