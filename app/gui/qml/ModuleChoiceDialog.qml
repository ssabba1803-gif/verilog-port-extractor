import QtQuick
import QtQuick.Layouts

Rectangle {
  id: veil
  anchors.fill: parent
  visible: false
  color: "#99000000"

  GlassPanel {
    anchors.centerIn: parent
    width: 520
    height: Math.min(parent.height - 80, 120 + choices.count * 48)
    strong: true

    ColumnLayout {
      anchors.fill: parent
      anchors.margins: 24
      spacing: 10
      Text {
        text: "최상위 모듈을 선택하세요"
        color: Theme.textMain
        font.pixelSize: 18
        font.bold: true
      }
      ListView {
        id: choices
        Layout.fillWidth: true
        Layout.fillHeight: true
        model: app.ui.candidates || []
        spacing: 6
        clip: true
        delegate: PillButton {
          width: choices.width
          text: modelData
          onClicked: app.chooseModule(modelData)
        }
      }
    }
  }
}
