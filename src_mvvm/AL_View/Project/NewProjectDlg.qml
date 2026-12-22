import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: root
    color: "#f0f0f0"
    
    anchors.fill: parent

    signal closeDialog()
    signal accepted()
    signal rejected()
    // Changed: 25.08.2026 — Add socName for V1 layout prefix ({socName}_awm, etc.).
    signal createProject(string projectName, string socName, string vendor, string version, string cpuType, int projectVersion)
    
    property string errorMessage: ""
    
    function onAccepted() {
        console.log("Dialog accepted from C++")
        accepted()
    }
    
    function onRejected() {
        console.log("Dialog rejected from C++")
        rejected()
    }
    
    function trimString(str) {
        return str.replace(/^\s+|\s+$/g, '')
    }

    // CM0=0, CM3=1, RISC-V=2, Custom=3 — use index; currentText can lag onCurrentIndexChanged
    // Changed: 22.09.2026 — Drop CA53 from combo.
    function isCpuTypeRequiringVer0() {
        var idx = cpuTypeComboBox.currentIndex
        return idx === 0 || idx === 2
    }

    // Changed: 22.09.2026 — No CPU type locks Ver1 (CA53 removed).
    function isCpuTypeRequiringVer1() {
        return false
    }

    function isProjectVersionVer1() {
        if (isCpuTypeRequiringVer1())
            return true
        if (isCpuTypeRequiringVer0())
            return false
        return projectVersionComboBox.currentIndex === 1
    }

    function applyProjectVersionForCpuType() {
        if (isCpuTypeRequiringVer0()) {
            projectVersionComboBox.enabled = true
            projectVersionComboBox.currentIndex = 0
            projectVersionComboBox.enabled = false
        } else if (isCpuTypeRequiringVer1()) {
            // Changed: 25.08.2026 — Force Ver1 and lock combo when Custom is selected.
            projectVersionComboBox.enabled = true
            projectVersionComboBox.currentIndex = 1
            projectVersionComboBox.enabled = false
        } else {
            projectVersionComboBox.enabled = true
        }
        applySocNameEnabled()
    }

    // Changed: 25.08.2026 — SOC Name is only editable for Project Version Ver1.
    function applySocNameEnabled() {
        var ver1 = isProjectVersionVer1()
        socNameTextField.enabled = ver1
        if (!ver1)
            socNameTextField.text = ""
    }
    
    function validateAndCreate() {
        // Clear previous error
        errorMessage = ""
        
        var projectName = trimString(nameTextField.text)
        var socName = trimString(socNameTextField.text)
        var vendor = trimString(vendorTextField.text)
        var version = trimString(versionTextField.text)
        
        // Validate Project Name
        if (projectName === "") {
            errorMessage = qsTr("Project name field must be filled")
            nameTextField.focus = true
            return false
        }

        // Changed: 25.08.2026 — SOC Name required when Project Version is Ver1.
        var projectVersion = projectVersionComboBox.currentIndex
        if (isCpuTypeRequiringVer0())
            projectVersion = 0
        else if (isCpuTypeRequiringVer1())
            projectVersion = 1

        if (projectVersion === 1 && socName === "") {
            errorMessage = qsTr("SOC name field must be filled for Project Version Ver1")
            socNameTextField.focus = true
            return false
        }
        
        // Validate Design Vendor
        if (vendor === "") {
            errorMessage = qsTr("Design vendor field must be filled")
            vendorTextField.focus = true
            return false
        }
        
        // Validate Design Version
        if (version === "") {
            errorMessage = qsTr("Design version field must be filled")
            versionTextField.focus = true
            return false
        }
        
        // All validations passed, emit create signal
        var cpuType = cpuTypeComboBox.currentText

        createProject(projectName, socName, vendor, version, cpuType, projectVersion)
        accepted()
        closeDialog()
        return true
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 20
        spacing: 15
        
        // Form Layout
        GridLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            columns: 2
            columnSpacing: 10
            rowSpacing: 15

            // Project Name
            Label {
                text: qsTr("Project Name:")
                Layout.alignment: Qt.AlignRight | Qt.AlignVCenter
            }
            
            TextField {
                id: nameTextField
                Layout.fillWidth: true
                Layout.preferredWidth: 300
                placeholderText: qsTr("Enter project name")
                focus: true
                Keys.onReturnPressed: socNameTextField.enabled ? socNameTextField.focus = true : vendorTextField.focus = true
                Keys.onEnterPressed: socNameTextField.enabled ? socNameTextField.focus = true : vendorTextField.focus = true
            }

            // Changed: 25.08.2026 — SOC Name used as V1 top-level folder prefix.
            Label {
                text: qsTr("SOC Name:")
                Layout.alignment: Qt.AlignRight | Qt.AlignVCenter
            }

            TextField {
                id: socNameTextField
                Layout.fillWidth: true
                Layout.preferredWidth: 300
                placeholderText: qsTr("Enter SOC name")
                enabled: true
                Keys.onReturnPressed: vendorTextField.focus = true
                Keys.onEnterPressed: vendorTextField.focus = true
            }

            // Design Vendor
            Label {
                text: qsTr("Design Vendor:")
                Layout.alignment: Qt.AlignRight | Qt.AlignVCenter
            }
            
            TextField {
                id: vendorTextField
                Layout.fillWidth: true
                Layout.preferredWidth: 300
                placeholderText: qsTr("Enter design vendor")
                Keys.onReturnPressed: versionTextField.focus = true
                Keys.onEnterPressed: versionTextField.focus = true
            }

            // Design Version
            Label {
                text: qsTr("Design Version:")
                Layout.alignment: Qt.AlignRight | Qt.AlignVCenter
            }
            
            TextField {
                id: versionTextField
                Layout.fillWidth: true
                Layout.preferredWidth: 300
                placeholderText: qsTr("Enter design version")
                Keys.onReturnPressed: createButton.clicked()
                Keys.onEnterPressed: createButton.clicked()
            }

            // CPU Type
            Label {
                text: qsTr("CPU Type:")
                Layout.alignment: Qt.AlignRight | Qt.AlignVCenter
            }
            
            ComboBox {
                id: cpuTypeComboBox
                Layout.fillWidth: true
                Layout.preferredWidth: 300
                // Changed: 22.09.2026 — Drop CA53; combo is CM0, CM3, RISC-V, Custom.
                model: ["CM0", "CM3", "RISC-V", "Custom"]
                currentIndex: 1
                onActivated: root.applyProjectVersionForCpuType()
                onCurrentIndexChanged: root.applyProjectVersionForCpuType()
            }

            // Project Version
            Label {
                text: qsTr("Project Version:")
                Layout.alignment: Qt.AlignRight | Qt.AlignVCenter
            }
            
            ComboBox {
                id: projectVersionComboBox
                Layout.fillWidth: true
                Layout.preferredWidth: 300
                model: ["Ver0", "Ver1"]
                currentIndex: 1
                // Changed: 25.08.2026 — Toggle SOC Name enable when Version changes.
                onCurrentIndexChanged: root.applySocNameEnabled()
            }
        }
        
        // Error Message
        Text {
            id: errorText
            Layout.fillWidth: true
            text: root.errorMessage
            color: "red"
            font.pixelSize: 12
            visible: root.errorMessage !== ""
            wrapMode: Text.Wrap
        }

        // Buttons
        RowLayout {
            Layout.fillWidth: true
            Layout.alignment: Qt.AlignRight
            spacing: 10

            Button {
                id: createButton
                text: qsTr("Create")
                Layout.preferredWidth: 100
                onClicked: {
                    root.validateAndCreate()
                }
            }

            Button {
                id: cancelButton
                text: qsTr("Cancel")
                Layout.preferredWidth: 100
                onClicked: {
                    root.rejected()
                    root.closeDialog()
                }
            }

            
        }
    }

    Component.onCompleted: {
        root.applyProjectVersionForCpuType()
    }
}
