import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import AL_Model 1.0



// ListView + virtualization for large log volume and fast scrolling.
// ModelData is LogFilter proxy; clear() forwards to LogData source model.
Item {
    id: logFastRoot

    signal logLineDoubleClicked(int workType, int logType, string message)

    anchors.fill: parent
    anchors.margins: 2
    focus: true

    // Background: #00001e (dark blue). All text colors must contrast clearly.
    readonly property string colorApp: "#0066CC"
    readonly property string colorError: "#FF0000"
    readonly property string colorWarning: "#3399FF"
    readonly property string colorGlobalLibraryInfo: colorApp
    readonly property string colorGlobalLibraryError: colorError
    readonly property string colorGlobalLibraryWarning: colorWarning
    readonly property string colorGlobalLibraryException: colorError
    readonly property string colorUndefined: "#999999"
    readonly property string colorTime: "#aaaaaa"
    readonly property string colorMessage: "#e0e0e0"
    
    property bool toggleStateException: true
    property bool toggleStateError: true
    property bool toggleStateWarning: true
    property bool toggleStateInfo: true

    property int selStartRow: -1
    property int selEndRow: -1
    property int anchorRow: -1
    property bool selecting: false

    property real mouseY: 0

    property int lastDoubleClickEmitRow: -1
    property real lastDoubleClickEmitMs: 0

    function getWorkLabel(workType) {
        if (workType === EnumWorkType.App) return "App"
        if (workType === EnumWorkType.Python) return "Python"
        
        if (workType === EnumWorkType.Simulation_TestCaseBuild) return "SIM Build TC"
        if (workType === EnumWorkType.Simulation_MakeTestBench) return "SIM Make TB"
        if (workType === EnumWorkType.Simulation_SyncRemoteProject) return "SIM SyncRemotePrj"
        if (workType === EnumWorkType.Simulation_TestCaseRegression) return "SIM Regression"
        
        if (workType === EnumWorkType.Synthesis_Analyze) return "Syn Analyze"
        if (workType === EnumWorkType.Synthesis_Elaborate) return "Syn Elaborate"
        if (workType === EnumWorkType.Synthesis_Compile) return "Syn Compile"
        if (workType === EnumWorkType.Synthesis_make_syn) return "make syn"
        if (workType === EnumWorkType.Synthesis_generate_syn_list_f) return "generate syn_list_f"

        if (workType === EnumWorkType.GlobalLibrary_NewBus) return "GLib/NewBus"
        if (workType === EnumWorkType.GlobalLibrary_NewComponent) return "GLib/NewComponent"
        if (workType === EnumWorkType.Design_GlobalLibaray) return "Design/GlobalLib"
        if (workType === EnumWorkType.Design_ProjectLibaray) return "Design/ProjectLib"
        if (workType === EnumWorkType.Design_ProjectDesign) return "Design/ProjectDesign"
        if (workType === EnumWorkType.Project_Create) return "PRJ Create"

        if (workType === EnumWorkType.Validator_PortMap_GlobalLibrary) return "Validator/PortMap/GLib"
        if (workType === EnumWorkType.Validator_PortMap_ProjectLibrary) return "Validator/PortMap/PrjLib"
        if (workType === EnumWorkType.Validator_AbstractionType_GlobalLibrary) return "Validator/AbstractionType/GLib"
        if (workType === EnumWorkType.Validator_AbstractionType_ProjectLibrary) return "Validator/AbstractionType/PrjLib"
        if (workType === EnumWorkType.Validator_AbstractionDefinition_GlobalLibrary) return "Validator/AbstractionDef/GLib"
        if (workType === EnumWorkType.Validator_AbstractionDefinition_ProjectLibrary) return "Validator/AbstractionDef/PrjLib"
        if (workType === EnumWorkType.Validator_PortMap_ProjectDesign) return "Validator/PortMap/PrjDesign"
        if (workType === EnumWorkType.Validator_AbstractionType_ProjectDesign) return "Validator/AbstractionType/PrjDesign"
        if (workType === EnumWorkType.Validator_AbstractionDefinition_ProjectDesign) return "Validator/AbstractionDef/PrjDesign"

        return "App"
    }

    function getLogSuffix(logType) {
        if (logType === EnumLogType.Error) return "ERROR"
        if (logType === EnumLogType.Warning) return "Warn"
        if (logType === EnumLogType.Exception) return "Exception"
        if (logType === EnumLogType.Undefined) return ""
        return ""
    }

    function getMessageTag(workType, logType) {

        if (logType === EnumLogType.Seperator) {
            return ""
        }

        var workLabel = logFastRoot.getWorkLabel(workType);
        var logSuffix = logFastRoot.getLogSuffix(logType);
        return logSuffix.length > 0 ? "[" + workLabel + "] [" + logSuffix + "]" : "[" + workLabel + "]";
    }

    function getTextColor(logType, workType) {
        if (logType === EnumLogType.Error || logType === EnumLogType.Exception) return colorError
        if (logType === EnumLogType.Warning) return colorWarning
        if (logType === EnumLogType.Undefined) return colorUndefined
        if (workType === EnumWorkType.App) return colorApp
        if (workType === EnumWorkType.Python) return "#7FFF00"
        if (workType === EnumWorkType.GlobalLibrary_NewBus || workType === EnumWorkType.GlobalLibrary_NewComponent) return colorGlobalLibraryInfo
        if (workType === EnumWorkType.Design_GlobalLibaray || workType === EnumWorkType.Design_ProjectLibaray || workType === EnumWorkType.Design_ProjectDesign) return colorApp
        return "#7FFF00"
    }

    function rowMessageText(dataMsg) {
        if (dataMsg === undefined || dataMsg === null) return ""
        if (typeof dataMsg === "string") return dataMsg
        if (Array.isArray(dataMsg)) return dataMsg.join("\n")
        return String(dataMsg)
    }

    function clearLogScreen() {
        if (ModelData && typeof ModelData.clear === "function") {
            ModelData.clear()
            selStartRow = -1
            selEndRow = -1
            anchorRow = -1
            selecting = false
        }
    }

    function emitLogLineDoubleClickedForRow(rowIdx) {
        if (!ModelData || rowIdx < 0) {
            return
        }

        var nowMs = Date.now()
        if (lastDoubleClickEmitRow === rowIdx && (nowMs - lastDoubleClickEmitMs) < 400) {
            return
        }
        lastDoubleClickEmitRow = rowIdx
        lastDoubleClickEmitMs = nowMs

        var idx0 = ModelData.index(rowIdx, 0)
        var idx1 = ModelData.index(rowIdx, 1)
        var idx3 = ModelData.index(rowIdx, 3)
        if (!idx0 || !idx1 || !idx3) {
            return
        }

        var workType = ModelData.data(idx0)
        var logType = ModelData.data(idx1)
        var dataMsg = ModelData.data(idx3)

        logLineDoubleClicked(workType, logType, rowMessageText(dataMsg))
    }

    function formatTime(dataDateTime) {
        if (!dataDateTime) return ""
        if (typeof dataDateTime === "string") return dataDateTime
        if (typeof dataDateTime.toString === "function") return dataDateTime.toString("hh:mm:ss")
        return ""
    }

    function copyFullLogToClipboard() {
        if (!ModelData || typeof ClipboardHelper === "undefined") return
        var rowCount = ModelData.rowCount ? ModelData.rowCount() : 0
        var lines = []
        for (var r = 0; r < rowCount; r++) {
            var idx0 = ModelData.index(r, 0)
            var idx1 = ModelData.index(r, 1)
            var idx2 = ModelData.index(r, 2)
            var idx3 = ModelData.index(r, 3)
            if (!idx0 || !idx1 || !idx2 || !idx3) continue
            var workType = ModelData.data(idx0)
            var logType = ModelData.data(idx1)
            var dataDateTime = ModelData.data(idx2)
            var dataMsg = ModelData.data(idx3)
            var timeStr = formatTime(dataDateTime) || new Date().toLocaleTimeString()
            var workLabel = getWorkLabel(workType)
            var logSuffix = getLogSuffix(logType)
            var prefix = workLabel +" " +logSuffix
            var msg = (dataMsg !== undefined && dataMsg !== null) ? dataMsg : ""
            lines.push("[" + timeStr + "] [" + prefix + "] " + msg)
        }
        ClipboardHelper.setText(lines.join("\n"))
    }

    function copySelectedLines() {
        selecting = false
        listView.interactive = true
        
        if (!ModelData) return

        var start = Math.min(selStartRow, selEndRow)
        var end = Math.max(selStartRow, selEndRow)

        var lines = []

        for (var r = start; r <= end; r++) {
            var idx0 = ModelData.index(r, 0)
            var idx1 = ModelData.index(r, 1)
            var idx2 = ModelData.index(r, 2)
            var idx3 = ModelData.index(r, 3)

            var workType = ModelData.data(idx0)
            var logType = ModelData.data(idx1)
            var dataDateTime = ModelData.data(idx2)
            var dataMsg = ModelData.data(idx3)

            var timeStr = formatTime(dataDateTime)
            var tag = getMessageTag(workType, logType)

            lines.push("[" + timeStr + "] " + tag + " " + dataMsg)
        }

        ClipboardHelper.setText(lines.join("\n"))
    }

    ColumnLayout {
        anchors.fill: parent
/*
        Item {
            id: logToolBar
            
            Layout.fillWidth: true
            Layout.preferredHeight: 25
            
            RowLayout {
                anchors.fill: parent
                
                //Spacer
                Item {
                    Layout.fillWidth: true
                }

                Button {
                    id: toggleException
            
                    Layout.preferredWidth: 25
                    Layout.preferredHeight: 25
                    
                    checkable: true
                    checked: true

                    Image {
                        source: "qrc:/resources/Res/exception.png"
                        anchors.fill: parent
                    }

                    onCheckedChanged: {
                        ViewModel.ModelFilter.setStatusException(checked)
                    }
                }

                Button {
                    id: toggleError
            
                    Layout.preferredWidth: 25
                    Layout.preferredHeight: 25
                    
                    checkable: true
                    checked: true

                    Image {
                        source: "qrc:/resources/Res/error.png"
                        anchors.fill: parent
                    }

                    onCheckedChanged: {
                        ViewModel.ModelFilter.setStatusError(checked)
                    }
                }

                Button {
                    id: toggleWarning
            
                    Layout.preferredWidth: 25
                    Layout.preferredHeight: 25
                    
                    checkable: true
                    checked: true

                    Image {
                        source: "qrc:/resources/Res/warning.png"
                        anchors.fill: parent
                    }

                    onCheckedChanged: {
                        ViewModel.ModelFilter.setStatusWarning(checked)
                    }
                }

                Button {
                    id: toggleInfo
            
                    Layout.preferredWidth: 25
                    Layout.preferredHeight: 25
                    
                    checkable: true
                    checked: true

                    Image {
                        source: "qrc:/resources/Res/info.png"
                        anchors.fill: parent
                    }

                    onCheckedChanged: {
                        ViewModel.ModelFilter.setStatusInfo(checked)
                    }
                }
  
                Rectangle {
                    width: 1

                    Layout.fillHeight: true

                    color: "#AAAAAA"
                }

                Button {
                    id: clearBtn
            
                    Layout.preferredWidth: 25
                    Layout.preferredHeight: 25

                    Image {
                        source: "qrc:/resources/Res/clear_log.png"
                        anchors.fill: parent
                    }

                    onClicked: {
                        clearLogScreen()
                    }
                }
            }

            Rectangle {
                anchors.fill: logToolBar
                z: -1
            }
        }
*/
        ListView {
            id: listView
            
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            model: ModelData
            spacing: 0
            interactive: true

            ScrollBar.vertical: ScrollBar {}

            MouseArea {
                anchors.fill: listView
                acceptedButtons: Qt.LeftButton

                function mapToContentY(mouseY) {
                    return mouseY + listView.contentY
                }

                onPressed: (mouse) => {
                    mouse.accepted = true
                    selecting = true

                    var y = mapToContentY(mouse.y)
                    var idx = listView.indexAt(mouse.x, y)

                    selStartRow = idx
                    selEndRow = idx

                    if (idx < 0) {
                        return
                    }

                    logFastRoot.mouseY = mouse.y

                    if (mouse.modifiers & Qt.ShiftModifier) {
                        if (anchorRow === -1) {
                            anchorRow = idx
                        }

                        selStartRow = anchorRow
                        selEndRow = idx

                        selecting = false
                        autoScrollTimer.stop()
                    }
                    else {
                        selecting = true

                        anchorRow = idx
                        selStartRow = idx
                        selEndRow = idx

                        listView.interactive = false
                        autoScrollTimer.start()
                    }
                }

                onPositionChanged: (mouse) => {
                    if (!selecting) {
                        return
                    }

                    logFastRoot.mouseY = mouse.y

                    var y = mapToContentY(mouse.y)
                    var idx = listView.indexAt(mouse.x, y)

                    if (idx >= 0) {
                        selEndRow = idx
                    }
                }

                onReleased: {
                    if (selecting) {
                        selecting = false
                        listView.interactive = true
                        autoScrollTimer.stop()
                    }
                }

                onDoubleClicked: (mouse) => {
                    var y = mapToContentY(mouse.y)
                    var idx = listView.indexAt(mouse.x, y)
                    logFastRoot.emitLogLineDoubleClickedForRow(idx)
                }
            }

            delegate: Item {
                width: listView.width - (listView.ScrollBar.vertical.visible ? listView.ScrollBar.vertical.width : 0)
                height: 18

                property int row: index
                property var workType: ModelData.data(ModelData.index(index, 0))
                property var logType: ModelData.data(ModelData.index(index, 1))
                property var dataDateTime: ModelData.data(ModelData.index(index, 2))
                property var dataMsg: ModelData.data(ModelData.index(index, 3))

                property bool isSelected: {
                    if (logFastRoot.selStartRow < 0 || logFastRoot.selEndRow < 0) return false
                    var s = Math.min(logFastRoot.selStartRow, logFastRoot.selEndRow)
                    var e = Math.max(logFastRoot.selStartRow, logFastRoot.selEndRow)
                    return index >= s && index <= e
                }

                Rectangle {
                    anchors.fill: parent
                    color: isSelected ? "#3399FF55" : "transparent"
                }

                Row {
                    anchors.left: parent.left
                    anchors.leftMargin: 4
                    anchors.verticalCenter: parent.verticalCenter
                    spacing: 6

                    Text {
                        id: timeText

                        font.family: "Consolas, 'Courier New', monospace"
                        font.pixelSize: 12
                        width: 125
                        elide: Text.ElideRight
                        color: colorTime

                        text: dataDateTime
                    }

                    Text {
                        id: labelText

                        font.family: "Consolas, 'Courier New', monospace"
                        font.pixelSize: 12
                        font.bold: true
                        color: logFastRoot.getTextColor(logType, workType)

                        text: logFastRoot.getMessageTag(workType, logType)
                    }

                    Text {
                        font.family: "Consolas, 'Courier New', monospace"
                        font.pixelSize: 12
                        width: Math.max(100, (parent.parent.width > 0 ? parent.parent.width : listView.width) - 4 - 90 - 6 - 200 - 8)
                        elide: Text.ElideRight
                        color: colorMessage
                        wrapMode: Text.NoWrap

                        text: {
                            if (dataMsg === undefined || dataMsg === null) return ""
                            if (typeof dataMsg === "string") return dataMsg
                            if (Array.isArray(dataMsg)) return dataMsg.join("\n")
                            return String(dataMsg)
                        }
                    }
                }
            }

            Rectangle {
                anchors.fill: listView
                color: "#00001e"
                border.color: "#3a3a3a"
                border.width: 1
                radius: 4
                z: -1
            }
        }
    }
    
    Connections {
        target: ModelData

        function onRowsInserted(parent, first, last) {
            Qt.callLater(listView.positionViewAtEnd)
        }

        function onModelReset() {
            Qt.callLater(listView.positionViewAtEnd)
        }
    }

    Menu {
        id: contextMenu

        MenuItem {
            text: "Copy to clipboard"
            onTriggered: copyFullLogToClipboard()
        }

        MenuItem {
            text: "clear screen"
            onTriggered: clearLogScreen()
        }
    }

    Menu {
        id: contextMenuSelected

        MenuItem {
            text: "Copy to clipboard"
            onTriggered: copyFullLogToClipboard()
        }

        MenuItem {
            text: "Copy selected to clipboard"
            onTriggered: copySelectedLines()
        }

        MenuItem {
            text: "clear screen"
            onTriggered: clearLogScreen()
        }
    }

    TapHandler {
        acceptedButtons: Qt.RightButton
        acceptedModifiers: Qt.NoModifier

        onTapped: {
            if (selStartRow !== -1 && selEndRow !== -1) {
                contextMenuSelected.popup()
            }
            else {
                contextMenu.popup()
            }
        }
    }

    Component.onCompleted: {
        if (ModelData) listView.positionViewAtEnd()
    }

    Keys.onPressed: (event) => {
        if (event.key === Qt.Key_Escape) {
            selecting = false
            selStartRow = -1
            selEndRow = -1
            anchorRow = -1
            listView.interactive = true
            event.accepted = true

            return
        }
        
        if ((event.key === Qt.Key_C) && (event.modifiers & Qt.ControlModifier)) {
            if (selStartRow !== -1 && selEndRow !== -1) {
                copySelectedLines()

                event.accepted = true
            }
        }
    }

    Timer {
        id: autoScrollTimer

        interval: 16
        repeat: true

        onTriggered: {
            if (!selecting) {
                return
            }

            var margin = 20
            var maxSpeed = 12
            var speed = 0

            if (logFastRoot.mouseY > listView.height - margin) {
                var dist = logFastRoot.mouseY - (listView.height - margin)

                speed = Math.min(maxSpeed, dist * 0.4)

                listView.contentY = Math.min(listView.contentHeight - listView.height, listView.contentY + speed)
            }
            else if (logFastRoot.mouseY < margin) {
                var dist = margin - logFastRoot.mouseY

                speed = Math.min(maxSpeed, dist * 0.4)

                listView.contentY = Math.max(0, listView.contentY - speed)
            }
        }
    }
}
