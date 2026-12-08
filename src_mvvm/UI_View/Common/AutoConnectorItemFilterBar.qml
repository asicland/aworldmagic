import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Column {
    id: root

    signal signalFilterStringSent(string filterText)

    property string lastAppliedFilter: ""

    spacing: 4
    padding: 4

    function sendFilter() {
        var filterText = textBox.text
        root.lastAppliedFilter = filterText
        root.signalFilterStringSent(filterText)
        textBox.clear()
    }

    RowLayout {
        width: parent.width
        spacing: 6

        Label {
            text: qsTr("Filter")
        }

        TextField {
            id: textBox
            Layout.fillWidth: true

            onAccepted: {
                root.sendFilter()
            }
        }

        Button {
            text: qsTr("Send")

            onClicked: {
                root.sendFilter()
            }
        }
    }

    RowLayout {
        width: parent.width
        spacing: 6

        Label {
            text: qsTr("Current Filter : ")
        }

        Label {
            text: root.lastAppliedFilter.length > 0 ? root.lastAppliedFilter : "*"
            Layout.fillWidth: true
            elide: Text.ElideRight

            background: Rectangle {
                color: "lightYellow"
                border.color: "gray"
                border.width: 0
            }
        }
    }
}
