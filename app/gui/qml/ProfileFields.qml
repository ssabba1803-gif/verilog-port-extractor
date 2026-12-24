import QtQuick
import QtQuick.Layouts

ColumnLayout {
  id: fields
  property var ui: ({})
  property alias apiKey: keyInput.text
  signal keyChanged(string key)

  spacing: 8
  Layout.fillWidth: true

  GridLayout {
    Layout.fillWidth: true
    columns: 2
    columnSpacing: 10
    rowSpacing: 8

    Text { text: "서버 주소"; color: Theme.textDim; font.pixelSize: 12 }
    FieldBox {
      text: fields.ui.serverUrl || ""
      onEdited: function (t) { app.setOption("serverUrl", t) }
    }
    Text { text: "모델 이름"; color: Theme.textDim; font.pixelSize: 12 }
    FieldBox {
      text: fields.ui.modelName || ""
      onEdited: function (t) { app.setOption("modelName", t) }
    }
    Text { text: "API 키"; color: Theme.textDim; font.pixelSize: 12 }
    FieldBox {
      id: keyInput
      secret: true
      onEdited: function (t) { fields.keyChanged(t) }
    }
    Text { text: "시간 제한(초)"; color: Theme.textDim; font.pixelSize: 12 }
    FieldBox {
      text: String(fields.ui.timeoutSec || 300)
      onEdited: function (t) {
        app.setOption("timeoutSec", parseInt(t) || 300)
      }
    }
  }
}
