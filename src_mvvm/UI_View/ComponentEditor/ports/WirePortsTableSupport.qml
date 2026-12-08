import QtQuick
import QtQuick.Controls
import QtQuick.Layouts


Row {

    id: root
    signal signalFilterStringSent(string filterText)     
        
    property string lastAppliedFilter: ""
           
    height : 40 
    anchors.topMargin : 10

    spacing: 10
    padding: 5
    
    function sendFilter() {
        var filterText = textBox.text
        root.lastAppliedFilter = filterText
        root.signalFilterStringSent(filterText)
        textBox.clear()
    }

    Label {
        text: qsTr("Filter")
        //verticalAlignment: Text.AlignVCenter
    }
    
    TextField {
        id: textBox
        //placeholderText: qsTr("Enter filter string  here...")
        Layout.fillWidth: true
        Layout.preferredWidth: 200

        onAccepted: {
            root.sendFilter()
        }
    }
    
    Button {
        id: actionButton
        text: qsTr("Send")
        Layout.preferredWidth: 100

        onClicked: {
            root.sendFilter()
        }
    }

    Label {
        text: qsTr("            Current Filter : ")
        //verticalAlignment: Text.AlignVCenter
        
        anchors.leftMargin : 100
    }
    
    Label {
        text: root.lastAppliedFilter.length > 0 ?  root.lastAppliedFilter : "*"
        //verticalAlignment: Text.AlignVCenter
        //color: root.lastAppliedFilter.length > 0 ? "black" : "gray"
        background: Rectangle {
            color: "lightYellow"
            border.color: "gray"
            border.width: 0
        }
    }
}

