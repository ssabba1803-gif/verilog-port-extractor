import QtQuick
import QtQuick.Layouts

Item {
  id: dialog
  anchors.fill: parent
  visible: false
  property var ui: ({})
  property string apiKey: ""
  property bool confirmed: false
  signal closed()

  Rectangle {
    anchors.fill: parent
    color: "#99000000"
    MouseArea { anchors.fill: parent; onClicked: dialog.closed() }
  }
  GlassPanel {
    anchors.centerIn: parent
    width: Math.min(parent.width - 80, 760)
    height: Math.min(parent.height - 80, 660)
    strong: true

    ColumnLayout {
      anchors.fill: parent
      anchors.margins: 24
      spacing: 10

      RowLayout {
        Layout.fillWidth: true
        Text {
          text: "고급 설정 · LLM 프로필"
          color: Theme.textMain
          font.pixelSize: 20
          font.bold: true
          Layout.fillWidth: true
        }
        IconButton { glyph: "✕"; onClicked: dialog.closed() }
      }
      Flickable {
        Layout.fillWidth: true
        Layout.fillHeight: true
        contentHeight: form.implicitHeight
        clip: true
        ColumnLayout {
          id: form
          width: parent.width
          spacing: 12

          SettingsAdvanced {
            Layout.fillWidth: true
            ui: dialog.ui
            onKeyChanged: function (k) { dialog.apiKey = k }
          }
          SettingsSaveRow {
            Layout.fillWidth: true
            confirmed: dialog.confirmed
            onConfirmToggled: function (v) { dialog.confirmed = v }
            onTestClicked: app.testConnection(dialog.apiKey)
            onSaveClicked: app.saveProfile(dialog.apiKey, dialog.confirmed)
          }
          Text {
            visible: (dialog.ui.connectionStatus || "").length > 0
            text: dialog.ui.connectionStatus || ""
            color: Theme.textBody
            font.pixelSize: 12
            wrapMode: Text.Wrap
            Layout.fillWidth: true
          }
          Text {
            visible: dialog.ui.remoteProfile === true
            text: "PC 밖의 서버입니다. 저장하면 포트 선언이 이 서버로 전송됩니다."
            color: Theme.warn
            font.pixelSize: 12
            wrapMode: Text.Wrap
            Layout.fillWidth: true
          }
        }
      }
    }
  }
}
