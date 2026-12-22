import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import AL_Model 1.0

ToolBar {

    id: mainToolBar
    implicitHeight: 36

    signal signalNormalButtonClicked(int menuId)
    signal signalDesignButtonChecked(int menuId, bool checked)
    signal signalDesignButtonClicked(int menuId)

    RowLayout {
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.bottom: parent.bottom
        anchors.leftMargin: 5
        anchors.rightMargin: 5
        spacing: 5
        
        ToolButtonMain {
            text: qsTr("Manual Reload")
            icon.source: "qrc:/icon/Resource/main_toolbar_manual_reload.svg"
            icon.name: "view-refresh"
            onClicked: {
                signalNormalButtonClicked(EnumMainMenu.File_Manual_Reload)
            }
        }

        ToolSeparator { }
        
        ToolButtonMain {
            text: qsTr("Save")
            icon.source: "qrc:/icon/Resource/main_toolbar_save.svg"
            icon.name: "save"
            Layout.fillWidth: false
            onClicked: {
                signalNormalButtonClicked(EnumMainMenu.File_Save_Current)
            }
        }

        ToolButtonMain {
            text: qsTr("Save All")
            icon.source: "qrc:/icon/Resource/main_toolbar_save_all.svg"
            icon.name: "save-all"
            Layout.fillWidth: false
            onClicked: {
                signalNormalButtonClicked(EnumMainMenu.File_Save_All)
            }
        }

        ToolSeparator { }

        // ToolButtonDesignIcon {
        //     text: qsTr("Verlilg Generator")
        //     icon.source: "qrc:/icon/Resource/design_toolbar_verilogGenerator.png"
        //     menuId: EnumMainMenu.Design_Verilog_Generator
        // }

        ToolButtonDesignIcon {
            text: qsTr("Tool Select")
            icon.source: "qrc:/icon/Resource/design_toolbar_tool_select.png"
            menuId: EnumMainMenu.Design_Tool_Select
            checkable: true
        }

        ToolButtonDesignIcon {
            text: qsTr("Interconnection Tool")
            icon.source: "qrc:/icon/Resource/design_toolbar_tool_interconnection.png"
            menuId: EnumMainMenu.Design_Interconnection_Tool
            checkable: true
        }

        ToolButtonDesignIcon {
            text: qsTr("Interface Tool")
            icon.source: "qrc:/icon/Resource/design_toolbar_tool_interface.png"
            menuId: EnumMainMenu.Design_Interface_Tool
            checkable: true
        }

        ToolButtonDesignIcon {
            text: qsTr("Drafting Tool")
            icon.source: "qrc:/icon/Resource/design_toolbar_tool_drafting.png"
            menuId: EnumMainMenu.Design_Drafting_Tool
            checkable: true
        }

        ToolButtonDesignIcon {
            text: qsTr("Toggle Off-Page Tool")
            icon.source: "qrc:/icon/Resource/design_toolbar_tool_toggle_offpage.png"
            menuId: EnumMainMenu.Design_Toggle_Off_Page_Tool
            checkable: true
        }
        
        ToolButtonDesignIcon {
            text: qsTr("Label")
            icon.source: "qrc:/icon/Resource/design_toolbar_balloon.png"
            menuId: EnumMainMenu.Design_Label
            checkable: true
        }

        ToolButtonDesignIcon {
            text: qsTr("Add Column")
            icon.source: "qrc:/icon/Resource/design_toolbar_diagram_add_column.png"
            menuId: EnumMainMenu.Design_Add_Column
        }

        ToolButtonDesignIcon {
            text: qsTr("Zoom In")
            icon.source: "qrc:/icon/Resource/design_toolbar_view_zoom_in.png"
            menuId: EnumMainMenu.Design_Zoom_In
        }

        ToolButtonDesignIcon {
            text: qsTr("Zoom Out")
            icon.source: "qrc:/icon/Resource/design_toolbar_view_zoom_out.png"
            menuId: EnumMainMenu.Design_Zoom_Out
        }

        ToolButtonDesignIcon {
            text: qsTr("Original 1:1 Zoom")
            icon.source: "qrc:/icon/Resource/design_toolbar_view_zoom_original.png"
            menuId: EnumMainMenu.Design_Zoom_Original
        }

        ToolButtonDesignIcon {
            text: qsTr("Fit Document to View")
            icon.source: "qrc:/icon/Resource/design_toolbar_view_fit_best.png"
            menuId: EnumMainMenu.Design_Fit_Document_to_View
        }
        // Spacer to fill remaining space and push buttons to the left
        Item {
            Layout.fillWidth: true
        }
        
    } // end of 'RowLayout'

} // end of 'ToolBar'


