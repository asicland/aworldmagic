import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import AL_Model 1.0

ToolBar {

    id: mainToolBar
    implicitWidth: 36

    signal signalManualReloadClicked()
    signal signalProjectConfigureClicked()
    signal signalGlobalLibraryConfigureClicked()
    signal signalDesignButtonChecked(int menuId, bool checked)
    signal signalDesignButtonClicked(int menuId)

    ColumnLayout {
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.bottom: parent.bottom
        anchors.leftMargin: 5
        anchors.rightMargin: 5
        spacing: 5
        
        /*
        ToolButtonDesignIcon {
            text: qsTr("Context Help")
            icon.source: "qrc:/icon/Resource/right_toolbar_system_help.png"
            menuId: EnumMainMenu.Design_Context_Help
            checkable: true
            enabled : true
            toolTipEnabled: false
        }
        */

        ToolButtonDesignIcon {
            text: qsTr("Component Instance Detail")
            icon.source: "qrc:/icon/Resource/right_toolbar_hw_component_edit.png"
            menuId: EnumMainMenu.Design_Component_Instance_Detail
            checkable: true
            toolTipEnabled: false
        }

        ToolButtonDesignIcon {
            text: qsTr("Ad-hoc port editor")
            icon.source: "qrc:/icon/Resource/right_toolbar_adhoc.png"
            menuId: EnumMainMenu.Design_Adhoc_Port_Editor
            checkable: true
            toolTipEnabled: false
        }

        ToolButtonDesignIcon {
            text: qsTr("Design Configuration Detail")
            icon.source: "qrc:/icon/Resource/right_toolbar_hierarchy_blue.png"
            menuId: EnumMainMenu.Design_Configuration_Detail
            checkable: true
            toolTipEnabled: false
        }

        ToolButtonDesignIcon {
            text: qsTr("Interface Editor")
            icon.source: "qrc:/icon/Resource/right_toolbar_tool_interface.png"
            menuId: EnumMainMenu.Design_Interface_Editor
            checkable: true
            toolTipEnabled: false
        }

        ToolButtonDesignIcon {
            text: qsTr("Connection Editor")
            icon.source: "qrc:/icon/Resource/right_toolbar_tool_interconnection.png"
            menuId: EnumMainMenu.Design_Connection_Editor
            checkable: true
            toolTipEnabled: false
        }
        
        ToolButtonDesignIcon {
            text: qsTr("Build TestCase")
            icon.source: "qrc:/icon/Resource/right_toolbar_compile_testcase.svg"
            menuId: EnumMainMenu.Simulation_Select_Build_TestCase
            checkable: true
            enabled : true
            toolTipEnabled: false
        }

        ToolButtonDesignIcon {
            text: qsTr("Make TestBench")
            icon.source: "qrc:/icon/Resource/right_toolbar_compile_testcase.svg"
            menuId: EnumMainMenu.Simulation_Make_TestBench
            checkable: true
            enabled : true
            toolTipEnabled: false
        }

        ToolButtonDesignIcon {
            text: qsTr("Regression TestCase")
            icon.source: "qrc:/icon/Resource/right_toolbar_compile_testcase.svg"
            menuId: EnumMainMenu.Simulation_Regression_Select_TestCase
            checkable: true
            enabled : true
            toolTipEnabled: false
        }

        // Spacer to fill remaining space and push buttons to the left
        Item {
            Layout.fillWidth: true
        }
        
    } // end of 'RowLayout'

} // end of 'ToolBar'


