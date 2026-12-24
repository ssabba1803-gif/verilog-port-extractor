import QtQuick
import QtQuick.Layouts

GlassPanel {
  id: table
  property var selectedRows: []
  signal selectionChanged(var rows)

  strong: true

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 14
    spacing: 8

    SearchField {
      Layout.fillWidth: true
      onEdited: function (value) { app.searchPorts(value) }
    }
    RowLayout {
      Layout.fillWidth: true
      spacing: 8
      Item { Layout.preferredWidth: 22; height: 1 }
      Text {
        text: "Direction"; color: Theme.textDim; font.pixelSize: 12
        Layout.preferredWidth: 84
      }
      Text {
        text: "Bit Depth"; color: Theme.textDim; font.pixelSize: 12
        Layout.preferredWidth: 76
      }
      Text {
        text: "Signal Name"; color: Theme.textDim; font.pixelSize: 12
        Layout.preferredWidth: 190
      }
      Text {
        text: "Description"; color: Theme.textDim; font.pixelSize: 12
        Layout.fillWidth: true
      }
      Text {
        text: "상태"; color: Theme.textDim; font.pixelSize: 12
        Layout.preferredWidth: 60
      }
    }
    ListView {
      id: list
      Layout.fillWidth: true
      Layout.fillHeight: true
      clip: true
      model: app.portsModel
      spacing: 2
      delegate: PortRow {
        width: list.width
        selected: table.selectedRows.indexOf(index) >= 0
        onToggled: table.toggleRow(index)
      }
    }
  }

  function toggleRow(idx) {
    var copy = selectedRows.slice()
    var pos = copy.indexOf(idx)
    if (pos >= 0) { copy.splice(pos, 1) } else { copy.push(idx) }
    selectedRows = copy
    selectionChanged(copy)
  }
}
