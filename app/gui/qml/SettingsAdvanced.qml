import QtQuick
import QtQuick.Layouts

ColumnLayout {
  id: adv
  property var ui: ({})

  spacing: 10
  Layout.fillWidth: true

  Text {
    text: "define 값 (이름=값; 줄바꿈/; 구분)"
    color: Theme.textDim; font.pixelSize: 12
  }
  TextAreaBox {
    text: adv.ui.definesText || ""
    onEdited: function (t) { app.setOption("definesText", t) }
  }
  Text {
    text: "parameter 덮어쓰기 ( 이름=값 )"
    color: Theme.textDim; font.pixelSize: 12
  }
  TextAreaBox {
    text: adv.ui.paramsText || ""
    onEdited: function (t) { app.setOption("paramsText", t) }
  }
  PillButton {
    text: "입력값으로 다시 계산"
    primary: true
    enabled: adv.ui.hasInput === true
    onClicked: app.recompute()
  }
}
