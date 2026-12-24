import QtQuick
import QtQuick.Layouts

RowLayout {
  id: actions
  property var ui: ({})
  property bool headerOn: true
  signal headerToggled(bool value)

  spacing: 10

  PillButton {
    visible: actions.ui.canSave === true
    text: "저장"
    primary: true
    onClicked: app.saveNow()
  }
  PillButton {
    text: "Excel 열기"
    enabled: actions.ui.saved === true
    onClicked: app.openPath("excel")
  }
  PillButton {
    text: "폴더 열기"
    onClicked: app.openPath("folder")
  }
  PillButton {
    text: "선택 복사"
    onClicked: app.copyRows(actions.headerOn)
  }
  PillButton {
    text: "전체 복사"
    onClicked: {
      app.selectRows([])
      app.copyRows(actions.headerOn)
    }
  }
  ToggleSwitch {
    checked: actions.headerOn
    onToggled: function (v) { actions.headerToggled(v) }
  }
  Text {
    text: "머리글 포함"
    color: Theme.textBody
    font.pixelSize: 12
  }
  Item { Layout.fillWidth: true }
  PillButton {
    text: "새 파일"
    onClicked: app.reset()
  }
}
