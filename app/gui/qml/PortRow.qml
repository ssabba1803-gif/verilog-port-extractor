import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
  id: row
  required property string direction
  required property string bitDepth
  required property string name
  required property string comment
  required property string status
  required property bool widthKnown
  property bool selected: false
  signal toggled()

  height: 34
  radius: 8
  color: selected ? "#22FFFFFF" : "#0AFFFFFF"

  MouseArea {
    id: hover
    anchors.fill: parent
    acceptedButtons: Qt.NoButton
    hoverEnabled: true
  }
  // 폭 미확정 사유(status)와 포트 설명 주석을 마우스 올림으로 보여 준다.
  ToolTip.visible: hover.containsMouse &&
                    (row.comment.length > 0 || row.status.length > 0)
  ToolTip.delay: 350
  ToolTip.text: row.status.length > 0
      ? (row.comment.length > 0 ? row.status + "\n" + row.comment : row.status)
      : row.comment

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
      Layout.preferredWidth: 110; elide: Text.ElideRight
    }
    Text {
      text: row.bitDepth; font.pixelSize: 13
      color: row.widthKnown ? Theme.textMain : Theme.warn
      Layout.preferredWidth: 96
    }
    Text {
      text: row.name; color: Theme.textMain; font.pixelSize: 13
      Layout.fillWidth: true; elide: Text.ElideRight
    }
    Text {
      text: row.status.length > 0 ? "▲" : ""
      color: Theme.warn
      font.pixelSize: 13
      Layout.preferredWidth: 22
    }
  }
}
