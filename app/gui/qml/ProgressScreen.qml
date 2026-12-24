import QtQuick
import QtQuick.Layouts

GlassPanel {
  id: screen
  property var ui: ({})
  property var steps: []
  property bool logOpen: false

  strong: true

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 28
    spacing: 16

    Text {
      text: "분석 중…"
      color: Theme.textMain
      font.pixelSize: 24
      font.bold: true
    }
    Rectangle {
      Layout.fillWidth: true
      height: 10
      radius: 5
      color: "#1FFFFFFF"
      Rectangle {
        width: parent.width * (screen.ui.progressPercent || 0) / 100
        height: parent.height
        radius: 5
        color: Theme.accent
        Behavior on width { NumberAnimation { duration: 180 } }
      }
    }
    StepList { steps: screen.steps; Layout.fillWidth: true }

    PillButton {
      text: screen.logOpen ? "로그 접기" : "로그 보기"
      onClicked: screen.logOpen = !screen.logOpen
    }
    Rectangle {
      visible: screen.logOpen
      Layout.fillWidth: true
      Layout.fillHeight: true
      radius: 10
      color: "#0A000000"
      Flickable {
        anchors.fill: parent
        anchors.margins: 10
        contentHeight: logText.implicitHeight
        clip: true
        Text {
          id: logText
          width: parent.width
          text: screen.ui.logText || ""
          color: Theme.textBody
          font.family: "monospace"
          font.pixelSize: 12
          wrapMode: Text.WrapAnywhere
        }
      }
    }
  }
}
