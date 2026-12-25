import QtQuick
import QtQuick.Layouts

RowLayout {
  id: actions
  property var ui: ({})
  property bool headerOn: true
  property int selectedCount: 0
  signal headerToggled(bool value)
  signal copyAll()
  signal copySelected()

  spacing: 10

  PillButton {
    text: "전체 복사"
    highlight: true
    onClicked: actions.copyAll()
  }
  PillButton {
    text: "선택 복사"
    enabled: actions.selectedCount > 0
    onClicked: actions.copySelected()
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
    visible: actions.ui.canSave === true
    text: actions.ui.saved === true ? "Excel 다시 저장" : "Excel 저장"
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
    text: "새 파일"
    onClicked: app.reset()
  }
}
