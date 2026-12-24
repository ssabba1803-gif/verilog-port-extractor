import QtQuick
import QtQuick.Layouts

Item {
  id: dialog
  anchors.fill: parent
  visible: false
  property var ui: ({})
  signal closed()

  Rectangle {
    anchors.fill: parent
    color: "#99000000"
    MouseArea { anchors.fill: parent; onClicked: dialog.closed() }
  }
  GlassPanel {
    anchors.centerIn: parent
    width: Math.min(parent.width - 80, 760)
    height: Math.min(parent.height - 80, 520)
    strong: true

    ColumnLayout {
      anchors.fill: parent
      anchors.margins: 24
      spacing: 10

      RowLayout {
        Layout.fillWidth: true
        Text {
          text: "고급 설정"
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
          }
        }
      }
    }
  }
}
