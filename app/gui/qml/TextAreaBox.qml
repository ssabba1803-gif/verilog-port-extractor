import QtQuick

Rectangle {
  id: box
  property alias text: area.text
  signal edited(string value)

  Layout.fillWidth: true
  height: 70
  radius: 10
  color: "#14FFFFFF"
  border.width: 1
  border.color: "#2AFFFFFF"

  TextEdit {
    id: area
    anchors.fill: parent
    anchors.margins: 10
    color: Theme.textMain
    selectionColor: Theme.accent
    selectedTextColor: Theme.accentDark
    font.pixelSize: 13
    wrapMode: TextEdit.WrapAnywhere
    onTextChanged: box.edited(text)
  }
}
