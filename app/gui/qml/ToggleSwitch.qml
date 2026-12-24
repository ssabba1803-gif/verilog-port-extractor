import QtQuick

Rectangle {
  id: sw
  property bool checked: false
  signal toggled(bool value)

  width: 46
  height: 26
  radius: 13
  color: checked ? Theme.accent : "#26FFFFFF"

  Rectangle {
    width: 20
    height: 20
    radius: 10
    y: 3
    x: sw.checked ? sw.width - width - 3 : 3
    color: sw.checked ? Theme.accentDark : Theme.textMain
    Behavior on x { NumberAnimation { duration: 120 } }
  }
  MouseArea {
    anchors.fill: parent
    cursorShape: Qt.PointingHandCursor
    onClicked: {
      sw.checked = !sw.checked
      sw.toggled(sw.checked)
    }
  }
}
