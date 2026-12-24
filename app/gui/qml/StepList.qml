import QtQuick
import QtQuick.Layouts

ColumnLayout {
  id: list
  property var steps: []
  spacing: 8

  Repeater {
    model: list.steps
    RowLayout {
      spacing: 10
      required property var modelData
      Text {
        text: list.iconFor(modelData.state)
        color: list.colorFor(modelData.state)
        font.pixelSize: 14
      }
      Text {
        text: modelData.name
        color: modelData.state === "waiting" ? Theme.textDim
                                             : Theme.textBody
        font.pixelSize: 14
      }
      Text {
        text: list.labelFor(modelData.state)
        color: list.colorFor(modelData.state)
        font.pixelSize: 12
      }
    }
  }

  function iconFor(state) {
    if (state === "done") { return "✔" }
    if (state === "warning") { return "▲" }
    if (state === "error") { return "⛔" }
    if (state === "progress") { return "●" }
    if (state === "skipped") { return "–" }
    return "○"
  }
  function colorFor(state) {
    if (state === "error") { return Theme.danger }
    if (state === "warning") { return Theme.warn }
    if (state === "done" || state === "progress") { return Theme.accent }
    return Theme.textDim
  }
  function labelFor(state) {
    if (state === "done") { return "완료" }
    if (state === "warning") { return "경고" }
    if (state === "error") { return "오류" }
    if (state === "progress") { return "진행 중" }
    if (state === "skipped") { return "건너뜀" }
    return "대기"
  }
}
