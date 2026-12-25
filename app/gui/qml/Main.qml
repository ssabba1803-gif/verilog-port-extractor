import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ApplicationWindow {
  id: win
  width: 1180
  height: 780
  minimumWidth: 900
  minimumHeight: 600
  visible: true
  title: "Verilog Port Extractor"
  color: Theme.bg
  property var ui: app.ui
  property var steps: app.steps
  property bool settingsOpen: false

  Backdrop { anchors.fill: parent }

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 24
    spacing: 16

    RowLayout {
      Layout.fillWidth: true
      Text {
        text: "Verilog → Excel"
        color: Theme.textMain
        font.pixelSize: 18
        font.bold: true
        Layout.fillWidth: true
      }
      IconButton { glyph: "⚙"; onClicked: win.settingsOpen = true }
    }

    Item {
      Layout.fillWidth: true
      Layout.fillHeight: true

      DropCard {
        anchors.centerIn: parent
        width: Math.min(parent.width - 40, 720)
        height: Math.min(parent.height - 40, 420)
        visible: (win.ui.screen || "drop") === "drop"
        statusText: win.ui.statusText || ""
        errorText: win.ui.errorText || ""
        ui: win.ui
        onFileChosen: function (path) { app.startPath(path) }
      }
      ProgressScreen {
        anchors.fill: parent
        visible: (win.ui.screen || "drop") === "progress"
        ui: win.ui
        steps: win.steps
      }
      ResultScreen {
        anchors.fill: parent
        visible: (win.ui.screen || "drop") === "result"
        ui: win.ui
      }
    }
  }

  ModuleChoiceDialog { visible: win.ui.moduleChoiceOpen === true }
  SettingsDialog {
    visible: win.settingsOpen
    ui: win.ui
    onClosed: win.settingsOpen = false
  }
  Shortcut {
    sequence: "Esc"
    enabled: win.settingsOpen
    onActivated: win.settingsOpen = false
  }
}
