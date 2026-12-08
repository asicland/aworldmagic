import QtQuick
import QtQuick.Controls

// Added: 19.10.2026 — Shared leaf submenu for Design, Project Library, and Global Library.
Menu {
    id: copyMenu

    title: qsTr("Copy to Clipboard")

    // kind: vlnv, name, xmlPath, folderPath, projectPath.
    // projectPath is shown only when showProjectPath is true.
    property bool showProjectPath: false

    signal signalCopyRequested(string kind)

    MenuItem {
        text: qsTr("VLNV")
        onTriggered: copyMenu.signalCopyRequested("vlnv")
    }

    MenuItem {
        text: qsTr("Name")
        onTriggered: copyMenu.signalCopyRequested("name")
    }

    MenuItem {
        text: qsTr("XML Path")
        onTriggered: copyMenu.signalCopyRequested("xmlPath")
    }

    MenuItem {
        text: qsTr("Folder Path")
        onTriggered: copyMenu.signalCopyRequested("folderPath")
    }

    MenuItem {
        text: qsTr("Project Path")
        visible: copyMenu.showProjectPath
        onTriggered: copyMenu.signalCopyRequested("projectPath")
    }
}
