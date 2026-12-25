import QtQuick
import QtQuick.Layouts

ColumnLayout {
  id: screen
  property var ui: ({})
  property bool headerOn: true
  property int selectedCount: 0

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
  }

  Text {
    visible: screen.ui.saved === true
    Layout.fillWidth: true
    text: "저장됨: " + (screen.ui.excelPath || "")
          + "  ·  내용이 바뀌었으면 [Excel 다시 저장]으로 갱신하세요"
    color: Theme.textDim
    font.pixelSize: 12
    elide: Text.ElideMiddle
  }

  PortTable {
    id: table
    Layout.fillWidth: true
    Layout.fillHeight: true
    onSelectionChanged: function (rows) {
      screen.selectedCount = rows.length
      app.selectRows(rows)
    }
  }

  ResultActions {
    Layout.fillWidth: true
    ui: screen.ui
    headerOn: screen.headerOn
    selectedCount: screen.selectedCount
    onHeaderToggled: function (v) { screen.headerOn = v }
    onCopyAll: {
      table.clearSelection()
      app.copyRows(screen.headerOn)
    }
    onCopySelected: app.copyRows(screen.headerOn)
  }

  Text {
    visible: (screen.ui.copyNote || "").length > 0
    Layout.fillWidth: true
    text: screen.ui.copyNote || ""
    color: Theme.accent
    font.pixelSize: 12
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
