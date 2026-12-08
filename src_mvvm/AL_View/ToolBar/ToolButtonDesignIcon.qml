// IconToolButton.qml
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ToolButton {

    id: toolButton
        

    property string tooltipText: text
    property real tooltipXOffset: width * 0.75
    property int menuId: -1  // Add property to identify which menu this button represents
    property bool toolTipEnabled: true  // Add property to identify which menu this button represents

    // --- make it a check button ---
    checkable: false
    autoExclusive: false     // set true if you want "radio" behavior within a group
    // checked: true          // optional default

    // Example: change appearance when checked
    background: Rectangle {
        radius: 4
        color: toolButton.enabled? (toolButton.checked ? "#CCD0DE" : "transparent") : "transparent"
        border.color: toolButton.enabled? (toolButton.checked ? "#1B65AF" : "transparent") : "transparent"
        border.width: toolButton.enabled? (toolButton.checked ? 1 : 0) : 0
    }

    icon.color: enabled ? "transparent" : "#808080"  // Gray when disabled
    display: ToolButton.IconOnly
    Layout.fillWidth: false
    enabled : false

    // Only apply hover animation when button is enabled
    opacity: enabled ? (hovered ? 0.8 : 1.0) : 0.5
    scale: (hovered && enabled) ? 1.1 : 1.0
    
    Behavior on opacity { NumberAnimation { duration: 150 } }
    Behavior on scale { NumberAnimation { duration: 150 } }

    ToolTip {
        visible: parent.hovered && parent.enabled && parent.toolTipEnabled // Only show tooltip when enabled
        text: tooltipText
        delay: 500
        timeout: 5000
        x: tooltipXOffset
        
        // Smooth fade animation
        opacity: visible ? 1.0 : 0.0
        Behavior on opacity { NumberAnimation { duration: 200 } }

        // Custom background styling
        background: Rectangle {
            color: "#2C2C2C"
            radius: 6
            border.color: "#555555"
            border.width: 1
        }

        // Custom text styling
        contentItem: Text {
            text: tooltipText
            color: "#FFFFFF"
            font.pixelSize: 12
            font.family: "Segoe UI"
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
        }

        // Padding for better spacing
        padding: 8
    }

    // Connect to AwmSignal signals
    Connections {
        target: AwmSignal  // Assumes AwmSignal is exposed via context property
        
        function onSignalMenuRequestEnabled(menuId, flag, hostId) {

            //console.log("onSignalMenuEnable menuID=", menuId, " parent.menuId=", toolButton.menuId, " flag=", flag)

            // Guard when host context forgot toolBarHostId (e.g. older RightToolBar). Added: 02.09.2026
            var resolvedHostId = (typeof toolBarHostId !== "undefined") ? toolBarHostId : 0
            if (hostId !== 0 && hostId !== resolvedHostId)
                return

            if (menuId === toolButton.menuId) {
                toolButton.enabled = flag
            }
        }
        
        function onSignalMenuRequestChecked(menuId, flag, hostId) {
            //console.log("onSignalMenuRequestChecked menuID=", menuId, " parent.menuId=", toolButton.menuId, " flag=", flag)
            // Guard when host context forgot toolBarHostId (e.g. older RightToolBar). Added: 02.09.2026
            var resolvedHostId = (typeof toolBarHostId !== "undefined") ? toolBarHostId : 0
            if (hostId !== 0 && hostId !== resolvedHostId)
                return

            if(toolButton.checkable) {
                if (menuId === toolButton.menuId) {
                    // Changed: 14.09.2026 — Apply checked only; do not echo signalDesignButtonChecked
                    // (that re-entry would force MODE_SELECT when other draw tools uncheck).
                    toolButton.checked = flag
                }
            }
        }
    }

    onClicked: {
        //console.log("ToolButtonDesignIcon clicked:",
          //          "text=", text,
            //        "menuId=", menuId,
              //      "enabled=", enabled,
              //      "checkable=", checkable,
              //      "checked=", checked)

        if(checkable) {
            mainToolBar.signalDesignButtonChecked(menuId, checked)
        }
        else {
            mainToolBar.signalDesignButtonClicked(menuId)
        }
    }

    // If this is a check button, this is often more useful than onClicked:
    /*
    onToggled: (flag) => {
        console.log("ToolButtonDesignIcon toggled:",
                    "text=", text,
                    "menuId=", menuId,
                    "checked=", flag)
    }
    */

} // end of 'ToolButton'