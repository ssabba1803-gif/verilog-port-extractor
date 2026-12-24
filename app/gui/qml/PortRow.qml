import QtQuick
import QtQuick.Layouts

Rectangle {
  id: row
  required property string direction
  required property string bitDepth
  required property string name
  required property string comment
  required property string status
  property bool selected: false
  signal toggled()

  height: 34
  radius: 8
  color: selected ? "#22FFFFFF" : "#0AFFFFFF"

  RowLayout {
    anchors.fill: parent
    anchors.leftMargin: 4
    spacing: 8
    Rectangle {
      width: 18
      height: 18
      radius: 5
      border.color: "#55FFFFFF"
      color: row.selected ? Theme.accent : "transparent"
      MouseArea {
        anchors.fill: parent
        onClicked: row.toggled()
      }
    }
    Text {
      text: row.direction; color: Theme.textBody; font.pixelSize: 13
      Layout.preferredWidth: 84; elide: Text.ElideRight
    }
    Text {
      text: row.bitDepth; font.pixelSize: 13
      color: row.bitDepth === "unknown" ? Theme.warn : Theme.textMain
      Layout.preferredWidth: 76
    }
    Text {
      text: row.name; color: Theme.textMain; font.pixelSize: 13
      Layout.preferredWidth: 190; elide: Text.ElideRight
    }
    Text {
      text: row.comment; color: Theme.textBody; font.pixelSize: 13
      Layout.fillWidth: true; elide: Text.ElideRight
    }
    Text {
      text: row.status.length > 0 ? "▲" : ""
      color: Theme.warn
      font.pixelSize: 13
      Layout.preferredWidth: 60
    }
  }
}
