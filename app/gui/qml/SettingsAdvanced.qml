import QtQuick
import QtQuick.Layouts

ColumnLayout {
  id: adv
  property var ui: ({})
  signal keyChanged(string key)

  spacing: 10
  Layout.fillWidth: true

  Text {
    text: "include 폴더 (한 줄에 하나)"
    color: Theme.textDim; font.pixelSize: 12
  }
  TextAreaBox {
    text: adv.ui.includeDirs || ""
    onEdited: function (t) { app.setOption("includeDirs", t) }
  }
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
    onClicked: app.recompute()
  }
  RowLayout {
    spacing: 8
    Text {
      text: "프로필"
      color: Theme.textDim; font.pixelSize: 12
    }
    Repeater {
      model: adv.ui.profileNames || []
      PillButton {
        text: modelData
        primary: index === (adv.ui.profileIndex || 0)
        onClicked: app.setProfileIndex(index)
      }
    }
  }
  ProfileFields {
    ui: adv.ui
    onKeyChanged: function (k) { adv.keyChanged(k) }
  }
}
