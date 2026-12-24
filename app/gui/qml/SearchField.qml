import QtQuick

Rectangle {
  id: field
  property alias text: input.text
  property string placeholder: "포트 검색"
  signal edited(string value)

  height: 38
  radius: Theme.pill
  color: "#14FFFFFF"
  border.width: 1
  border.color: "#2AFFFFFF"

  TextInput {
    id: input
    anchors.fill: parent
    anchors.leftMargin: 16
    anchors.rightMargin: 16
    verticalAlignment: TextInput.AlignVCenter
    color: Theme.textMain
    selectionColor: Theme.accent
    selectedTextColor: Theme.accentDark
    font.pixelSize: 14
    clip: true
    onTextChanged: field.edited(text)
  }
  Text {
    anchors.left: parent.left
    anchors.leftMargin: 16
    anchors.verticalCenter: parent.verticalCenter
    visible: input.text.length === 0
    text: field.placeholder
    color: Theme.textDim
    font.pixelSize: 14
  }
}
