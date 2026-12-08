import QtQuick
import QtQuick.Controls
import AL_Model 1.0

// Main content area
Flickable {
    id: flickable
    flickableDirection: Flickable.VerticalFlick
    anchors.fill: parent
    anchors.margins: 10

    readonly property string colorApp: "#0066CC"
    readonly property string colorError: "#FF0000"
    readonly property string colorWarning: "#0000CC"
    readonly property string colorGlobalLibraryInfo: colorApp
    readonly property string colorGlobalLibraryError: colorError
    readonly property string colorGlobalLibraryWarning: colorWarning
    readonly property string colorGlobalLibraryException: colorError

    // Track the last displayed row index
    property int lastDisplayedRow: -1

    // Batch update: pending range to append when timer fires
    property int pendingFirst: -1
    property int pendingLast: -1

    Timer {
        id: batchTimer
        interval: 80
        repeat: false
        onTriggered: flushPendingAppend()
    }

    function flushPendingAppend() {
        if (pendingFirst < 0 || pendingLast < 0) return
        appendMessageFromModelRange(pendingFirst, pendingLast)
        lastDisplayedRow = pendingLast
        pendingFirst = -1
        pendingLast = -1
    }

    ScrollBar.vertical: ScrollBar {}

    TextArea.flickable: TextArea {
        id: textArea
        textFormat: TextArea.RichText  // Changed to RichText to support HTML colors
        wrapMode: TextArea.Wrap
        focus: true
        selectByMouse: true
        persistentSelection: true
        readOnly: true

        font.family: "Consolas, 'Courier New', monospace"
        font.pixelSize: 12
            
        background: Rectangle {
            //color: "#1e1e1e"
            color: "#00001e"
            border.color: "#3a3a3a"
            border.width: 1
            radius: 4
        }
            
        color: "#d4d4d4"

        // Context menu for copy functionality
        Menu {
            id: contextMenu
            MenuItem {
                text: "Copy to clipboard"
                enabled: textArea.selectedText.length > 0
                onTriggered: {
                    if (textArea.selectedText.length > 0) {
                        // Copy selected text to clipboard
                        // Remove HTML tags from selected text for plain text copy
                        var plainText = textArea.selectedText.replace(/<[^>]*>/g, "");
                        console.log("[Clipboard]", plainText)
                        //Clipboard.text = plainText;
                        ClipboardHelper.setText(plainText);
                    }
                }
            }

            MenuItem {
                text: "clear screen"
                onTriggered: {
                    textArea.text = ""
                }
            }

        }

        // TapHandler for right-click context menu
        TapHandler {
            acceptedButtons: Qt.RightButton
            acceptedModifiers: Qt.NoModifier
            onTapped: function(eventPoint) {
                //if (textArea.selectedText.length > 0) {
                    contextMenu.popup();
                //}
            }
        }
    } // end of 'TextArea.flickable: TextArea'
    
    function generateMessageFromModel(row) {
        var fmtMsg = "";

        var rowCount = ModelData.rowCount ? ModelData.rowCount() : 0;
        if (row >= rowCount) {
            console.log("[generateMessageFromModel] Row", row, "out of range (max:", rowCount - 1, ")");
            return fmtMsg;
        }

        // Model columns: 0=WorkType, 1=LogType, 2=DateTime, 3=LogData (see LogData::Row and LogData::data())
        var idxWorkType = ModelData.index(row, 0);
        var idxLogType = ModelData.index(row, 1);
        var idxDateTime = ModelData.index(row, 2);
        var idxMsg = ModelData.index(row, 3);

        if (!idxWorkType || !idxLogType || !idxDateTime || !idxMsg) {
            console.log("[generateMessageFromModel] Failed to create index for row", row);
            return fmtMsg;
        }

        var workType = ModelData.data(idxWorkType);
        var logType = ModelData.data(idxLogType);
        var dataDateTime = ModelData.data(idxDateTime);
        var dataMsg = ModelData.data(idxMsg);

        if (workType === undefined || workType === null ||
            logType === undefined || logType === null ||
            dataMsg === undefined || dataMsg === null) {
            console.log("[generateMessageFromModel] No valid data for row", row);
            return fmtMsg;
        }

        var timestamp = "";
        if (dataDateTime && typeof dataDateTime.toString === "function") {
            timestamp = dataDateTime.toString("hh:mm:ss");
        } else if (typeof dataDateTime === "string") {
            timestamp = dataDateTime;
        } else {
            timestamp = new Date().toLocaleTimeString();
        }

        // Work type label (using EnumWorkType for comparison)
        var workLabel = "";

        console.log("workType=", workType, " dataMsg=", dataMsg);

        if (workType === EnumWorkType.App) {
            workLabel = "App";
        } else if (workType === EnumWorkType.Python) {
            workLabel = "Python";
        } else if (workType === EnumWorkType.Simulation_TestCaseBuild) {
            workLabel = "Simulation BuildTestCase";
        } else if (workType === EnumWorkType.Simulation_MakeTestBench) {
            workLabel = "Simulation TestBench";
        } else if (workType === EnumWorkType.Simulation_SyncRemoteProject) {
            workLabel = "Simulation SyncRemotePrj";
        } else if (workType === EnumWorkType.Simulation_TestCaseRegression) {
            workLabel = "Simulation Run";
        } else if (workType === EnumWorkType.Synthesis_Analyze) {
            workLabel = "Synthesis Analyze";
        }else if (workType === EnumWorkType.Synthesis_Elaborate) {
            workLabel = "Synthesis Elaborate";
        }else if (workType === EnumWorkType.Synthesis_Compile) {
            workLabel = "Synthesis Compile";
        }else if (workType === EnumWorkType.GlobalLibrary_NewBus) {
            workLabel = "GLib/NewBus";
        } else if (workType === EnumWorkType.GlobalLibrary_NewComponent) {
            workLabel = "GLib/NewComponent";
        } else if (workType === EnumWorkType.Design_GlobalLibaray) {
            workLabel = "Design/GlobalLib";
        } else if (workType === EnumWorkType.Design_ProjectLibaray) {
            workLabel = "Design/ProjectLib";
        } else if (workType === EnumWorkType.Design_ProjectDesign) {
            workLabel = "Design/ProjectDesign";
        } else if (workType === EnumWorkType.Validator_PortMap) {
            workLabel = "Validator/PortMap";
        } else {
            workLabel = "App";
        }

        // Log type suffix and color (using EnumLogType for comparison)
        var logSuffix = "";
        var color = colorApp;
        if (logType === EnumLogType.Error) {
            logSuffix = " ERROR";
            color = colorError;
        } else if (logType === EnumLogType.Warning) {
            logSuffix = " Warn";
            color = colorWarning;
        } else if (logType === EnumLogType.Exception) {
            logSuffix = " Exception";
            color = colorError;
        } else if (logType === EnumLogType.Undefined) {
            logSuffix = "";
            color = "#444444";
        } else {
            // Info or default
            logSuffix = "";
            if (workType === EnumWorkType.App || workType === EnumWorkType.Python) {
                color = (workType === EnumWorkType.App) ? colorApp : "#7FFF00";
            } else if (workType === EnumWorkType.GlobalLibrary_NewBus || workType === EnumWorkType.GlobalLibrary_NewComponent) {
                color = colorGlobalLibraryInfo;
            } else if (workType === EnumWorkType.Design_GlobalLibaray || workType === EnumWorkType.Design_ProjectLibaray || workType === EnumWorkType.Design_ProjectDesign) {
                color = colorApp;
            } else {
                color = "#7FFF00";
            }
        }

        var prefix = workLabel + logSuffix;
        fmtMsg = generateMessage(prefix, dataMsg, color, timestamp);
        return fmtMsg;
    }


    // Function to append messages from model row range [first, last]
    // first, last: model row indices (or QModelIndex-like with .row)
    function appendMessageFromModelRange(first, last) {
        if (!ModelData) {
            console.log("[appendMessageFromModelRange] ModelData is null");
            return;
        }
        var firstRow = (typeof first === "object" && first !== null && "row" in first) ? first.row : first;
        var lastRow  = (typeof last  === "object" && last  !== null && "row" in last)  ? last.row  : last;
        if (firstRow < 0 || lastRow < 0 || firstRow > lastRow) {
            console.log("[appendMessageFromModelRange] Invalid range:", firstRow, lastRow);
            return;
        }
        var rowCount = ModelData.rowCount ? ModelData.rowCount() : 0;
        if (rowCount === 0) return;
        firstRow = Math.max(0, firstRow);
        lastRow  = Math.min(rowCount - 1, lastRow);

        var msgs = ""
        for (var i = firstRow; i <= lastRow; i++) {
            var fmtMsg = generateMessageFromModel(i);
            msgs += fmtMsg;
        }

        textArea.text += msgs;
        flickable.contentY = Math.max(0, flickable.contentHeight - flickable.height);
    }
    
    // Function to display all messages (used on initial load)
    function displayAllMessages() {

        if (!ModelData) {
            console.log("[displayAllMessages] ModelData is null");
            return;
        }
        
        var rowCount = ModelData.rowCount ? ModelData.rowCount() : 0;
        console.log("[displayAllMessages] Displaying all", rowCount, "rows");
        
        textArea.text = "";
        
        appendMessageFromModelRange(0, rowCount-1)
        lastDisplayedRow = rowCount - 1;
    }

    // Connect to model signals for automatic updates
    Connections {
        target: ModelData
        
        // Called when model is reset - clear and redisplay all
        function onModelReset() {
            console.log("[Connections] Model reset");
            lastDisplayedRow = -1;
            batchTimer.stop();
            pendingFirst = -1;
            pendingLast = -1;
            displayAllMessages();
        }
        
        // Called when rows are inserted - batch and append on timer
        function onRowsInserted(parent, first, last) {
            if (pendingFirst < 0) {
                pendingFirst = first
                pendingLast = last
            } else {
                pendingFirst = Math.min(pendingFirst, first)
                pendingLast = Math.max(pendingLast, last)
            }
            batchTimer.restart()
        }
        
        // Called when rows are removed - need to handle this carefully
        function onRowsRemoved(parent, first, last) {
            console.log("[Connections] Rows removed:", first, "to", last);
            
            // If removed rows are before or include lastDisplayedRow, 
            // we need to adjust lastDisplayedRow
            /*
            if (last <= lastDisplayedRow) {
                var removedCount = last - first + 1;
                lastDisplayedRow = Math.max(-1, lastDisplayedRow - removedCount);
                
                // Re-display from the adjusted position
                var rowCount = ModelData.rowCount ? ModelData.rowCount() : 0;
                if (rowCount > 0 && lastDisplayedRow < rowCount - 1) {
                    // There are still messages to display
                    for (var i = lastDisplayedRow + 1; i < rowCount; i++) {
                        appendMessageFromModel(i);
                    }
                    lastDisplayedRow = rowCount - 1;
                }
            }
            */
        }
        
        // Called when data changes - only update if it's a new row
        function onDataChanged(topLeft, bottomRight, roles) {
            console.log("[Connections] Data changed from row", topLeft.row, "to", bottomRight.row);
            
            /*
            // Only append if these are new rows we haven't displayed yet
            if (topLeft.row > lastDisplayedRow) {
                for (var i = topLeft.row; i <= bottomRight.row; i++) {
                    appendMessageFromModel(i);
                }
                lastDisplayedRow = bottomRight.row;
            }
            */
        }
    }

    // Initialize text from model when component is ready
    Component.onCompleted: {
        console.log("[Component.onCompleted] ModelData:", ModelData);
        if (ModelData) {
            displayAllMessages();
        } else {
            console.log("[Component.onCompleted] ModelData is null!");
        }
    }

    // Function to append message with timestamp and color
    /*function appendMessage(prefix, message, color, timestamp) {
        // Use provided timestamp or fallback to current time
        var timeStr = timestamp || new Date().toLocaleTimeString();
        var escapedMessage = message.replace(/&/g, "&amp;").replace(/</g, "&lt;").replace(/>/g, "&gt;");
        // Use <p> tag with reduced line-height and no margins/padding
        var formattedMessage = "<p style='margin:0; padding:0; line-height:0.8em;'>[" + timeStr + "] <span style='color:" + color + ";font-weight:bold;'>[" + prefix + "]</span> " + escapedMessage + "</p>";
    
        textArea.text += formattedMessage;
    
        flickable.contentY = Math.max(0, flickable.contentHeight - flickable.height);
    }*/

    function generateMessage(prefix, message, color, timestamp) {
        // Use provided timestamp or fallback to current time
        var timeStr = timestamp || new Date().toLocaleTimeString();
        var escapedMessage = message.replace(/&/g, "&amp;").replace(/</g, "&lt;").replace(/>/g, "&gt;");
        // Use <p> tag with reduced line-height and no margins/padding
        var formattedMessage = "<p style='margin:0; padding:0; line-height:0.8em;'>[" + timeStr + "] <span style='color:" + color + ";font-weight:bold;'>[" + prefix + "]</span> " + escapedMessage + "</p>";
    
        return formattedMessage;
    }

}

