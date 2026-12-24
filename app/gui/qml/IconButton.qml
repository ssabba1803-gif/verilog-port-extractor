import QtQuick

Rectangle {
  id: btn
  property string glyph: "?"
  signal clicked()

  width: 40
  height: 40
  radius: 20
  color: "#1AFFFFFF"
  border.width: 1
  border.color: "#28FFFFFF"

  Text {
    anchors.centerIn: parent
    text: btn.glyph
    color: Theme.textMain
    font.pixelSize: 16
  }
  MouseArea {
    anchors.fill: parent
    cursorShape: Qt.PointingHandCursor
    onClicked: btn.clicked()
  }
}
