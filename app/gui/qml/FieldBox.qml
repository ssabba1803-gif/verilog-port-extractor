import QtQuick

Rectangle {
  id: box
  property string text: ""
  property bool secret: false
  signal edited(string value)

  Layout.fillWidth: true
  height: 36
  radius: 10
  color: "#14FFFFFF"
  border.width: 1
  border.color: "#2AFFFFFF"

  TextInput {
    id: input
    anchors.fill: parent
    anchors.leftMargin: 12
    anchors.rightMargin: 12
    verticalAlignment: TextInput.AlignVCenter
    text: box.text
    echoMode: box.secret ? TextInput.Password : TextInput.Normal
    color: Theme.textMain
    font.pixelSize: 13
    clip: true
    onTextEdited: box.edited(text)
  }
}
