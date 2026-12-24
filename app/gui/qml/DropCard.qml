import QtQuick
import QtQuick.Layouts
import QtQuick.Dialogs

GlassPanel {
  id: card
  property string statusText: ""
  property string errorText: ""
  property var ui: ({})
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
      text: "파일을 여기로 끌어다 놓으면 최상위 모듈의 포트를 분석해 "
            + "미리보기로 보여 줍니다. 필요할 때 [Excel 저장]을 누르세요"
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
    RowLayout {
      Layout.alignment: Qt.AlignHCenter
      spacing: 10
      ToggleSwitch {
        checked: card.ui.llmEnabled !== false
        onToggled: function (v) { app.setOption("llmEnabled", v) }
      }
      Text {
        text: "LLM 점검 (파싱 직후 백그라운드로 점검)"
        color: Theme.textBody
        font.pixelSize: 12
      }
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
