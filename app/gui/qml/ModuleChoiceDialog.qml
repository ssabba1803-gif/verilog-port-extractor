import QtQuick
import QtQuick.Layouts

Rectangle {
  id: veil
  anchors.fill: parent
  visible: false
  color: "#99000000"
  property int selected: 0
  readonly property var choices: app.ui.candidates || []

  onVisibleChanged: function (v) { if (v) { veil.selected = 0 } }

  GlassPanel {
    anchors.centerIn: parent
    width: 560
    height: Math.min(parent.height - 80, 170 + choices.length * 48)
    strong: true

    ColumnLayout {
      anchors.fill: parent
      anchors.margins: 24
      spacing: 10
      Text {
        text: "최상위 모듈을 하나 선택하세요"
        color: Theme.textMain
        font.pixelSize: 18
        font.bold: true
      }
      ListView {
        id: list
        Layout.fillWidth: true
        Layout.fillHeight: true
        model: veil.choices
        spacing: 6
        clip: true
        delegate: Rectangle {
          width: list.width
          height: 40
          radius: 10
          color: index === veil.selected ? "#22BFFF4A" : "#0AFFFFFF"
          RowLayout {
            anchors.fill: parent
            anchors.leftMargin: 12
            spacing: 10
            Rectangle {
              width: 18
              height: 18
              radius: 9
              border.color: "#66FFFFFF"
              color: "transparent"
              Rectangle {
                anchors.centerIn: parent
                width: 10
                height: 10
                radius: 5
                color: Theme.accent
                visible: index === veil.selected
              }
            }
            Text {
              text: modelData
              color: Theme.textMain
              font.pixelSize: 14
              Layout.fillWidth: true
            }
          }
          MouseArea {
            anchors.fill: parent
            cursorShape: Qt.PointingHandCursor
            onClicked: veil.selected = index
          }
        }
      }
      RowLayout {
        Layout.fillWidth: true
        Item { Layout.fillWidth: true }
        PillButton {
          text: "이 모듈로 계속"
          primary: true
          enabled: veil.choices.length > 0
          onClicked: app.chooseModule(veil.choices[veil.selected] || "")
        }
      }
    }
  }
}
