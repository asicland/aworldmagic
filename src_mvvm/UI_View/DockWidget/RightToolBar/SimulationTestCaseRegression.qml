import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: root
    anchors.fill: parent

    // Emitted when user confirms a line (Enter key or double-click). Same signal for both.
    signal signalLineActivated(string lineText)

    // Currently displayed log lines
    property var contentLines: []

    // Name of the currently selected test case
    property string currentTcName: ""

    function scrollListViewToEnd() {
        if (listView.count > 0)
            listView.positionViewAtEnd()
    }
    

    onCurrentTcNameChanged: {

        console.log("onCurrentTcNameChanged");

        if (!currentTcName || currentTcName.length === 0)
            return
        if (typeof compileLogProvider !== "undefined") {
            var names = compileLogProvider.knownTestCases
            for (var i = 0; i < names.length; ++i) {
                if (names[i] === currentTcName) {
                    testCaseComboBox.currentIndex = i
                    root.contentLines = compileLogProvider.getLogLines(currentTcName)
                    break
                }
            }
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 8
        spacing: 8

        RowLayout {
            Layout.fillWidth: true
            spacing: 8

            Label {
                text: qsTr("TestCase")
            }

            ComboBox {
                id: testCaseComboBox
                Layout.fillWidth: true

                // Built-only testcases exposed from C++.
                model: (typeof compileLogProvider !== "undefined")
                       ? compileLogProvider.knownTestCases
                       : []

                onCurrentTextChanged: {
                        root.currentTcName = currentText
                }

            }
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: "#000000"
            border.color: "#3a3a3a"
            border.width: 1
            radius: 4

            ListView {
                id: listView
                anchors.fill: parent
                anchors.margins: 4
                clip: true
                focus: true
                currentIndex: -1
                model: root.contentLines
                spacing: 0

                Keys.onUpPressed: function(event) {
                    var count = listView.count
                    if (count <= 0) return
                    if (listView.currentIndex === -1) {
                        listView.currentIndex = count - 1
                    } else if (listView.currentIndex <= 0) {
                        listView.currentIndex = count - 1
                    } else {
                        listView.currentIndex = listView.currentIndex - 1
                    }
                    event.accepted = true
                }

                Keys.onDownPressed: function(event) {
                    var count = listView.count
                    if (count <= 0) return
                    if (listView.currentIndex === -1) {
                        listView.currentIndex = 0
                    } else if (listView.currentIndex >= count - 1) {
                        listView.currentIndex = 0
                    } else {
                        listView.currentIndex = listView.currentIndex + 1
                    }
                    event.accepted = true
                }

                Keys.onReturnPressed: function(event) {
                    if (listView.currentIndex >= 0 && listView.currentIndex < root.contentLines.length) {
                        root.signalLineActivated(root.contentLines[listView.currentIndex])
                    }
                    event.accepted = true
                }

                Keys.onEnterPressed: function(event) {
                    if (listView.currentIndex >= 0 && listView.currentIndex < root.contentLines.length) {
                        root.signalLineActivated(root.contentLines[listView.currentIndex])
                    }
                    event.accepted = true
                }

                ScrollBar.vertical: ScrollBar {
                    policy: ScrollBar.AsNeededAlways
                }

                delegate: Rectangle {
                    width: listView.width - (listView.ScrollBar.vertical.visible ? listView.ScrollBar.vertical.width : 0)
                    height: 18
                    color: "transparent"

                    // FocusRect: selection indicator (thin border), no text/background color change
                    border.width: ListView.isCurrentItem ? 1 : 0
                    border.color: "#555555"

                    readonly property string lineText: typeof modelData === "string" ? modelData : String(modelData)
                    readonly property string lineTextLower: lineText.toLowerCase()
                    readonly property bool isErrorLine: lineTextLower.indexOf("error") >= 0
                        || lineTextLower.indexOf("test ended, fail") >= 0
                    readonly property bool isPassLine: lineTextLower.indexOf("test ended, pass") >= 0

                    MouseArea {
                        anchors.fill: parent
                        onClicked: {
                            listView.currentIndex = index
                            listView.forceActiveFocus()
                        }
                        onDoubleClicked: {
                            listView.currentIndex = index
                            listView.forceActiveFocus()
                            root.signalLineActivated(lineText)
                        }
                    }

                    Row {
                        anchors.left: parent.left
                        anchors.right: parent.right
                        anchors.verticalCenter: parent.verticalCenter
                        spacing: 8

                        Text {
                            width: 20
                            text: index + 1
                            color: "#7F7F7F"
                            font.family: "Consolas, 'Courier New', monospace"
                            font.pixelSize: 12
                            horizontalAlignment: Text.AlignRight
                            verticalAlignment: Text.AlignVCenter
                        }

                        Text {
                            width: parent.width - parent.spacing - 36
                            text: lineText
                            color: isErrorLine ? "#FF0000" : (isPassLine ? "#00FF00" : "#FFFFFF")
                            font.family: "Consolas, 'Courier New', monospace"
                            font.pixelSize: 12
                            elide: Text.ElideNone
                            clip: true
                            verticalAlignment: Text.AlignVCenter
                        }
                    }
                }
            }
        }
    }

    // Initial selection can be left empty; when the first build completes,
    // knownTestCases will update and the user can choose a testcase.
}
