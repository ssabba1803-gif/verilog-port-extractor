set(VPE_GUI_SOURCES
  "main.cpp"
  "backend/AppController.h"
  "backend/AppController.cpp"
  "backend/AppControllerSteps.cpp"
  "backend/AppControllerRun.cpp"
  "backend/AppControllerFlow.cpp"
  "backend/AppControllerFlowInfo.cpp"
  "backend/AppControllerExport.cpp"
  "backend/AppControllerLlm.cpp"
  "backend/AppControllerLlmResult.cpp"
  "backend/AppControllerLlmToggle.cpp"
  "backend/AppControllerOptions.cpp"
  "backend/AppControllerProfile.cpp"
  "backend/AppControllerSettings.cpp"
  "backend/PreviewModel.h"
  "backend/PreviewModel.cpp"
  "backend/SettingsStore.h"
  "backend/SettingsStore.cpp"
  "backend/ClipboardCopier.h"
  "backend/ClipboardCopier.cpp"
  "backend/Worker.h"
  "backend/Worker.cpp"
)

set(VPE_QML_FILES
  "qml/Theme.qml"
  "qml/Backdrop.qml"
  "qml/GlassPanel.qml"
  "qml/PillButton.qml"
  "qml/IconButton.qml"
  "qml/ToggleSwitch.qml"
  "qml/SearchField.qml"
  "qml/StatusBadge.qml"
  "qml/DropCard.qml"
  "qml/StepList.qml"
  "qml/ProgressScreen.qml"
  "qml/PortRow.qml"
  "qml/PortTable.qml"
  "qml/ResultActions.qml"
  "qml/ResultScreen.qml"
  "qml/LlmStatusBar.qml"
  "qml/TextAreaBox.qml"
  "qml/FieldBox.qml"
  "qml/ProfileFields.qml"
  "qml/SettingsAdvanced.qml"
  "qml/SettingsSaveRow.qml"
  "qml/SettingsDialog.qml"
  "qml/ModuleChoiceDialog.qml"
  "qml/Main.qml"
)

foreach(qml_file IN LISTS VPE_QML_FILES)
  get_filename_component(qml_name "${qml_file}" NAME)
  set_source_files_properties("${qml_file}"
    PROPERTIES QT_RESOURCE_ALIAS "${qml_name}")
endforeach()
set_source_files_properties("qml/Theme.qml"
  PROPERTIES QT_QML_SINGLETON_TYPE TRUE)

qt_add_executable(port_extractor_gui MANUAL_FINALIZATION ${VPE_GUI_SOURCES})
qt_add_qml_module(port_extractor_gui
  URI VpeApp
  VERSION 1.0
  QML_FILES ${VPE_QML_FILES}
)
target_link_libraries(port_extractor_gui PRIVATE
  vpe_core vpe_net Qt6::Core Qt6::Network Qt6::Quick)
if(TARGET Qt6::QuickControls2)
  target_link_libraries(port_extractor_gui PRIVATE Qt6::QuickControls2)
endif()
qt_finalize_executable(port_extractor_gui)
