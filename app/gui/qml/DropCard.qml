import QtQuick
import QtQuick.Layouts
import QtQuick.Dialogs

GlassPanel {
  id: card
  property string statusText: ""
  property string errorText: ""
  signal fileChosen(string path)

  strong: true

  FileDialog {
    id: dialog
    title: "Verilog/SystemVerilog 파일 선택"
    nameFilters: ["Verilog (*.v *.sv *.vh *.f)", "모든 파일 (*)"]
    onAccepted: card.fileChosen(selectedFile)
  }

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 32
    spacing: 16

    Text {
      text: "Verilog Port Extractor"
      color: Theme.textMain
      font.pixelSize: 30
      font.bold: true
      Layout.alignment: Qt.AlignHCenter
    }
    Text {
      text: "파일을 여기로 끌어다 놓으면 최상위 모듈의 포트를 "
            + "분석해 Excel로 저장합니다"
      color: Theme.textBody
      font.pixelSize: 15
      horizontalAlignment: Text.AlignHCenter
      Layout.fillWidth: true
    }
    PillButton {
      text: "파일 선택"
      primary: true
      Layout.alignment: Qt.AlignHCenter
      onClicked: dialog.open()
    }
    Text {
      text: card.statusText
      color: Theme.textDim
      font.pixelSize: 13
      Layout.alignment: Qt.AlignHCenter
    }
    StatusBadge {
      visible: card.errorText.length > 0
      kind: "error"
      label: card.errorText
      Layout.alignment: Qt.AlignHCenter
    }
  }

  DropArea {
    anchors.fill: parent
    onDropped: function (drop) {
      if (drop.hasUrls && drop.urls.length > 0) {
        card.fileChosen(drop.urls[0])
      }
    }
  }
}
