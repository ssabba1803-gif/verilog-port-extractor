import QtQuick

Rectangle {
  id: btn
  property string text: ""
  property bool primary: false
  signal clicked()

  implicitHeight: 40
  implicitWidth: label.implicitWidth + 40
  radius: Theme.pill
  color: !enabled ? "#18FFFFFF"
      : (primary ? Theme.accent : "#18FFFFFF")
  border.width: primary ? 0 : 1
  border.color: "#30FFFFFF"
  opacity: enabled ? 1.0 : 0.45

  Text {
    id: label
    anchors.centerIn: parent
    text: btn.text
    color: btn.primary ? Theme.accentDark : Theme.textMain
    font.pixelSize: 14
    font.bold: btn.primary
  }
  MouseArea {
    anchors.fill: parent
    enabled: btn.enabled
    cursorShape: Qt.PointingHandCursor
    onClicked: btn.clicked()
  }
}
