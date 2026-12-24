import QtQuick
import QtQuick.Layouts

RowLayout {
  id: row
  property bool confirmed: false
  signal confirmToggled(bool value)
  signal testClicked()
  signal saveClicked()

  spacing: 10

  ToggleSwitch {
    checked: row.confirmed
    onToggled: function (v) { row.confirmToggled(v) }
  }
  Text { text: "원격 전송 확인"; color: Theme.textBody; font.pixelSize: 12 }
  PillButton { text: "연결 테스트"; onClicked: row.testClicked() }
  PillButton { text: "프로필 저장"; onClicked: row.saveClicked() }
}
