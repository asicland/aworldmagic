// IconToolButton.qml
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ToolButton {
    property string tooltipText: text
    property real tooltipXOffset: width * 0.75
    
    icon.color: "transparent"  // Prevents theme colorization
    display: ToolButton.TextBesideIcon
    Layout.fillWidth: false

    opacity: hovered ? 0.8 : 1.0
    scale: hovered ? 1.1 : 1.0

    Behavior on opacity { NumberAnimation { duration: 150 } }
    Behavior on scale { NumberAnimation { duration: 150 } }
}