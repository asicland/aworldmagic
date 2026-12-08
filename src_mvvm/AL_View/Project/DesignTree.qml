import QtQuick
import QtQuick.Controls
import AL_Model 1.0
import "../"

TreeView {
    id: treeView
   
    clip: true
    model: ModelData


    selectionModel: ItemSelectionModel {}
    focus: true

    // VLNV library depth: vendor 0, library 1, name 2, version 3. Added: 04.11.2026
    readonly property int vlnvLibraryDepth: 1

    // VLNV name depth: vendor 0, library 1, name 2, version 3. Added: 30.10.2026
    readonly property int vlnvNameDepth: 2

    // Changed: 04.11.2026 — Shared by VLNV library and name sibling jumps.
    // Typed prefix for the VLNV-name sibling jump. Added: 30.10.2026
    property string keyboardNamePrefix: ""

    // Changed: 04.11.2026 — Also stamped when the prefix is typed on a VLNV library row.
    // Epoch ms of the last VLNV-name prefix key. Added: 30.10.2026
    property real keyboardNamePrefixMs: 0

    // Depth of the row that built keyboardNamePrefix. Added: 04.11.2026
    property int keyboardNamePrefixDepth: -1

    // Successive letters within this window extend the prefix. Added: 30.10.2026
    readonly property int keyboardNamePrefixIntervalMs: 1000

    function applyCurrentIndex(index) {
        if (!index || !index.valid)
            return
        selectionModel.setCurrentIndex(index, ItemSelectionModel.SelectCurrent)
        forceActiveFocus()
    }

    // awm-tree-keyboard.mdc: Left — expanded: collapse; leaf/collapsed branch: focus parent
    Keys.priority: Keys.BeforeItem
    Keys.onLeftPressed: function(event) {
        const row = treeViewRowFromCurrentIndex()
        if (row < 0)
            return

        if (treeView.isExpanded(row)) {
            treeView.collapse(row)
            event.accepted = true
            return
        }

        const parentRow = findParentRow(row)
        if (parentRow < 0)
            return

        const parentIdx = treeView.index(parentRow, 0)
        if (parentIdx && parentIdx.valid) {
            applyCurrentIndex(parentIdx)
            treeView.positionViewAtRow(parentRow, Qt.AlignVCenter)
        }
        event.accepted = true
    }

    // awm-tree-keyboard.mdc: Enter/Return on Leaf — same as double-click. Added: 18.09.2026
    Keys.onReturnPressed: function(event) { activateFocusedLeafLikeDoubleClick(event) }
    Keys.onEnterPressed: function(event) { activateFocusedLeafLikeDoubleClick(event) }

    // Changed: 04.11.2026 — VLNV library rows jump to a sibling library on a-z before the D leaf action.
    // Changed: 30.10.2026 — VLNV name rows jump to a sibling name on a-z before the D leaf action.
    // awm-tree-keyboard.mdc: D/d on Leaf — same as context menu "Open HW Design". Added: 19.10.2026
    Keys.onPressed: function(event) {
        if (jumpToNameSiblingByLetter(event))
            return
        if (event.key !== Qt.Key_D)
            return
        if (event.modifiers & (Qt.ControlModifier | Qt.AltModifier | Qt.MetaModifier))
            return
        activateFocusedLeafOpenHwDesign(event)
    }

    function activateFocusedLeafLikeDoubleClick(event) {
        const row = treeViewRowFromCurrentIndex()
        if (row < 0)
            return
        const column = 0
        const index = treeView.index(row, column)
        if (!index || !index.valid)
            return
        if (treeView.model.hasChildren(index))
            return
        applyCurrentIndex(index)
        root.signalOpenComponentRequested(row, column, index)
        event.accepted = true
    }

    // Open HW Design for the focused leaf. Top and branch return without accepting the key. Added: 19.10.2026
    function activateFocusedLeafOpenHwDesign(event) {
        const row = treeViewRowFromCurrentIndex()
        if (row < 0)
            return
        const column = 0
        const index = treeView.index(row, column)
        if (!index || !index.valid)
            return
        if (treeView.model.hasChildren(index))
            return
        applyCurrentIndex(index)
        root.signalOpenHwDesignRequested(row, column, index)
        event.accepted = true
    }

    // Changed: 18.09.2026 — Prefer TreeView.currentRow (flat) over QModelIndex.row (parent-local).
    function treeViewRowFromCurrentIndex() {
        const idx = selectionModel.currentIndex
        const selRow = (idx && idx.valid) ? idx.row : -1
        const viewRow = (typeof currentRow === "number" && currentRow >= 0) ? currentRow : -1
        if (viewRow >= 0)
            return viewRow
        return selRow
    }

    function findParentRow(row) {
        const d = treeView.depth(row)
        if (d <= 0)
            return -1
        for (let r = row - 1; r >= 0; --r) {
            if (treeView.depth(r) === d - 1)
                return r
        }
        return -1
    }

    //-----
    // Function: rowDisplayLabel()
    // Date: 30.10.2026
    // Display text of a flat TreeView row, used by the VLNV-name prefix jump.
    //-----
    function rowDisplayLabel(row) {
        const idx = treeView.index(row, 0)
        if (!idx || !idx.valid)
            return ""
        const text = model.data(idx, Qt.DisplayRole)
        return (text !== undefined && text !== null) ? String(text) : ""
    }

    //-----
    // Function: namePrefixCharFromKey()
    // Date: 30.10.2026
    // Returns a lower-case a-z character from the key event, or "" when the
    // key is not an unmodified letter (Ctrl/Alt/Meta, non-letters).
    //-----
    function namePrefixCharFromKey(event) {
        if (!event)
            return ""
        if (event.modifiers & (Qt.ControlModifier | Qt.AltModifier | Qt.MetaModifier))
            return ""
        const text = event.text
        if (!text || text.length !== 1)
            return ""
        const ch = text.toLowerCase()
        if (ch < "a" || ch > "z")
            return ""
        return ch
    }

    //-----
    // Function: namePrefixIsSingleRepeatedChar()
    // Date: 30.10.2026
    // True when every character in prefix is the same letter (c, cc, ccc).
    // Repeated letters cycle to the next name instead of extending the prefix.
    //-----
    function namePrefixIsSingleRepeatedChar(prefix) {
        if (!prefix || prefix.length < 2)
            return false
        const ch = prefix.charAt(0)
        for (let i = 1; i < prefix.length; ++i) {
            if (prefix.charAt(i) !== ch)
                return false
        }
        return true
    }

    //-----
    // Function: siblingRowsAtSameDepth()
    // Date: 30.10.2026
    // Flat rows that share row's parent and depth. Expanded descendants
    // (deeper rows) are skipped. Stops at the next uncle.
    //-----
    function siblingRowsAtSameDepth(row) {
        const d = treeView.depth(row)
        const parentRow = findParentRow(row)
        if (parentRow < 0)
            return []
        const parentDepth = treeView.depth(parentRow)
        const siblings = []
        const limit = treeView.rows
        for (let r = parentRow + 1; r < limit; ++r) {
            const rd = treeView.depth(r)
            if (rd < 0 || rd <= parentDepth)
                break
            if (rd === d)
                siblings.push(r)
        }
        return siblings
    }

    //-----
    // Function: jumpToNameSiblingByLetter()
    // Changed: 04.11.2026 — Also accept a VLNV library row (depth 1). Search
    // stays on siblings under the same parent. Continue the typed prefix only
    // when the row depth matches keyboardNamePrefixDepth.
    // Date: 30.10.2026
    // When the current row is a VLNV library or name, move the underline to
    // the next sibling whose display text starts with the typed prefix, and
    // scroll that row into view. Returns true when the key was consumed.
    //-----
    function jumpToNameSiblingByLetter(event) {
        const ch = namePrefixCharFromKey(event)
        if (!ch)
            return false

        const row = treeViewRowFromCurrentIndex()
        if (row < 0)
            return false
        // Changed: 04.11.2026 — Library (depth 1) and name (depth 2) both jump
        // among same-parent siblings. Vendor and version do not consume the key.
        const rowDepth = treeView.depth(row)
        if (rowDepth !== vlnvLibraryDepth && rowDepth !== vlnvNameDepth)
            return false

        const now = Date.now()
        const elapsed = now - keyboardNamePrefixMs
        let prefix = ch
        let startAfterCurrent = true
        // Changed: 04.11.2026 — Extend the prefix only when the focused depth
        // is the depth that built it. A library prefix does not apply to a name.
        if (keyboardNamePrefix.length > 0
                && keyboardNamePrefixDepth === rowDepth
                && elapsed <= keyboardNamePrefixIntervalMs) {
            const extended = keyboardNamePrefix + ch
            if (namePrefixIsSingleRepeatedChar(extended)) {
                prefix = ch
                startAfterCurrent = true
            } else {
                prefix = extended
                startAfterCurrent = false
            }
        }
        keyboardNamePrefix = prefix
        keyboardNamePrefixMs = now
        keyboardNamePrefixDepth = rowDepth

        const siblings = siblingRowsAtSameDepth(row)
        let startPos = -1
        for (let i = 0; i < siblings.length; ++i) {
            if (siblings[i] === row) {
                startPos = i
                break
            }
        }
        if (startPos < 0)
            startPos = 0

        const begin = startAfterCurrent ? 1 : 0
        let found = -1
        const count = siblings.length
        for (let i = begin; i < count; ++i) {
            const candidate = siblings[(startPos + i) % count]
            const label = rowDisplayLabel(candidate).toLowerCase()
            if (label.startsWith(prefix)) {
                found = candidate
                break
            }
        }

        event.accepted = true
        if (found < 0 || found === row)
            return true

        const target = treeView.index(found, 0)
        if (!target || !target.valid)
            return true
        applyCurrentIndex(target)
        treeView.positionViewAtRow(found, Qt.AlignVCenter)
        return true
    }

    // xmlKind: 0 component .xml, 1 .design.xml, 2 .designcfg.xml.
    // openExternally false is the internal editor; true is the OS default app.
    function requestOpenDesignXml(xmlKind, openExternally) {
        if (!contextMenuTreeLeaf.indexData)
            return
        root.signalOpenDesignXmlRequested(
            contextMenuTreeLeaf.indexData.row,
            contextMenuTreeLeaf.indexData.column,
            contextMenuTreeLeaf.indexData.index,
            xmlKind,
            openExternally
        )
    }

    // openExternally false is the internal editor; true is the OS default app.
    function requestOpenVerilog(openExternally) {
        if (!contextMenuTreeLeaf.indexData)
            return
        root.signalOpenVerilogRequested(
            contextMenuTreeLeaf.indexData.row,
            contextMenuTreeLeaf.indexData.column,
            contextMenuTreeLeaf.indexData.index,
            openExternally
        )
    }
    
    
    function selectItemExpand(rowIdx, expecedNodeName) {

        var searchedNodeIdx = -1
        while(true) {

            var modelIdx = treeView.index(rowIdx, 0)
            if(!modelIdx) {
                break;
            }

            if(!modelIdx.valid) {
                break;
            }


            var text = model.data(modelIdx, Qt.DisplayRole)
            if(text == expecedNodeName) {
                expand(rowIdx)
                //console.log("[selectItemExpand] Expanded rowIdx=", rowIdx)
                searchedNodeIdx = rowIdx
                break;
            }
            else {
                //collapse(rowIdx)
                //console.log("[selectItemExpand] UnExpanded rowIdx=", rowIdx)
            }
            rowIdx++
        }

        return searchedNodeIdx
    }

    function selectItemWithVLNV(vendor, library, name, version) {
        
        //console.log("[selectItemWithVLNV] Searching:", vendor, library, name, version)
        
        var rowIdx = 0;

        rowIdx = selectItemExpand(rowIdx, vendor)
        //console.log("[selectItemExpand] vendor rowIdx=", rowIdx)

        rowIdx = selectItemExpand(rowIdx + 1, library)
        //console.log("[selectItemExpand] library rowIdx=", rowIdx)

        rowIdx = selectItemExpand(rowIdx + 1, name)
        //console.log("[selectItemExpand] name library=", rowIdx)

        var modelIdx = treeView.index(rowIdx+1, 0)
        if (modelIdx && modelIdx.valid) {
            applyCurrentIndex(modelIdx)
            treeView.positionViewAtRow(rowIdx+1, Qt.AlignVCenter)
        }

        return true
    }

    
    // Context menu for leaf nodes
    Menu {
        id: contextMenuTreeLeaf
        MenuItem {
            text: qsTr("Open Component")
            onTriggered: {
                if (contextMenuTreeLeaf.indexData) {
                    root.signalOpenComponentRequested(
                        contextMenuTreeLeaf.indexData.row,
                        contextMenuTreeLeaf.indexData.column,
                        contextMenuTreeLeaf.indexData.index
                    )
                }
            }
        }
        MenuItem {
            // Underline D and activate this item while the menu is open. Added: 19.10.2026
            text: qsTr("Open HW &Design")
            onTriggered: {
                if (contextMenuTreeLeaf.indexData) {
                    root.signalOpenHwDesignRequested(
                        contextMenuTreeLeaf.indexData.row,
                        contextMenuTreeLeaf.indexData.column,
                        contextMenuTreeLeaf.indexData.index
                    )
                }
            }
        }
        
        // NOTE : Dev Feature
        MenuItem {
            text: qsTr("Open Schematic Editor (TEST)")
            onTriggered: {
                if (contextMenuTreeLeaf.indexData) {
                    root.signalOpenHwDesignExRequested(
                        contextMenuTreeLeaf.indexData.row,
                        contextMenuTreeLeaf.indexData.column,
                        contextMenuTreeLeaf.indexData.index
                    )
                }
            }
        }

        MenuSeparator{
            contentItem: Rectangle {
                implicitHeight: 1
                color: "#21be2b"
                Rectangle {
                    width: parent.width
                    height: 1
                    color: "#d0d0d0"
                }
            }
        }

        Menu {
            title: qsTr("Open XML")

            MenuItem {
                text: qsTr("Open XML (.xml)")
                //icon.source: "qrc:/icon/Resource/main_menubar_global_library_open_xml.svg"
                onTriggered: treeView.requestOpenDesignXml(0, false)
            }

            MenuItem {
                text: qsTr("Open XML (.design.xml)")
                //icon.source: "qrc:/icon/Resource/main_menubar_global_library_open_xml.svg"
                onTriggered: treeView.requestOpenDesignXml(1, false)
            }

            MenuItem {
                text: qsTr("Open XML (.designcfg.xml)")
                //icon.source: "qrc:/icon/Resource/main_menubar_global_library_open_xml.svg"
                onTriggered: treeView.requestOpenDesignXml(2, false)
            }

            MenuSeparator{
                contentItem: Rectangle {
                    implicitHeight: 1
                    color: "#21be2b"
                    Rectangle {
                        width: parent.width
                        height: 1
                        color: "#d0d0d0"
                    }
                }
            }

            MenuItem {
                text: qsTr("Open XML (.xml) Externally")
                onTriggered: treeView.requestOpenDesignXml(0, true)
            }

            MenuItem {
                text: qsTr("Open XML (.design.xml) Externally")
                onTriggered: treeView.requestOpenDesignXml(1, true)
            }

            MenuItem {
                text: qsTr("Open XML (.designcfg.xml) Externally")
                onTriggered: treeView.requestOpenDesignXml(2, true)
            }
        }

        Menu {
            title: qsTr("Verilog")

            MenuItem {
                text: qsTr("Generate")
                onTriggered: {
                    if (contextMenuTreeLeaf.indexData) {
                        root.signalGenerateVerilogRequested(
                            contextMenuTreeLeaf.indexData.row,
                            contextMenuTreeLeaf.indexData.column,
                            contextMenuTreeLeaf.indexData.index
                        )
                    }
                }
            }

            MenuSeparator{
                contentItem: Rectangle {
                    implicitHeight: 1
                    color: "#21be2b"
                    Rectangle {
                        width: parent.width
                        height: 1
                        color: "#d0d0d0"
                    }
                }
            }

            MenuItem {
                text: qsTr("Open in AWM")
                onTriggered: treeView.requestOpenVerilog(false)
            }

            MenuItem {
                text: qsTr("Open Externally")
                onTriggered: treeView.requestOpenVerilog(true)
            }
        }
        
        MenuItem {
            text: qsTr("Open Containing Folder")
            //icon.source: "qrc:/icon/Resource/main_menubar_global_library_open_xml.svg"
            onTriggered: {
                if (contextMenuTreeLeaf.indexData) {
                    root.signalOpenContainingFolderRequested(
                        contextMenuTreeLeaf.indexData.row,
                        contextMenuTreeLeaf.indexData.column,
                        contextMenuTreeLeaf.indexData.index
                    )
                }
            }
        }

        MenuSeparator{
            contentItem: Rectangle {
                implicitHeight: 1
                color: "#21be2b"
                Rectangle {
                    width: parent.width
                    height: 1
                    color: "#d0d0d0"
                }
            }
        }

        MenuItem {
            text: qsTr("Copy to Design")
            onTriggered: {
                if (contextMenuTreeLeaf.indexData) {
                    root.signalCopyToDesignRequested(
                        contextMenuTreeLeaf.indexData.row,
                        contextMenuTreeLeaf.indexData.column,
                        contextMenuTreeLeaf.indexData.index
                    )
                }
            }
        }

        MenuItem {
            text: qsTr("Delete this Design")
            onTriggered: {
                if (contextMenuTreeLeaf.indexData) {
                    root.signalDeleteThisDesignRequested(
                        contextMenuTreeLeaf.indexData.row,
                        contextMenuTreeLeaf.indexData.column,
                        contextMenuTreeLeaf.indexData.index
                    )
                }
            }
        }

        MenuSeparator{
            contentItem: Rectangle {
                implicitHeight: 1
                color: "#21be2b"
                Rectangle {
                    width: parent.width
                    height: 1
                    color: "#d0d0d0"
                }
            }
        }

        MenuItem {
            text: qsTr("Export All Data to Excel")
            onTriggered: {
                if (contextMenuTreeLeaf.indexData) {
                    root.signalExportComponentToExcel(
                        contextMenuTreeLeaf.indexData.row,
                        contextMenuTreeLeaf.indexData.column,
                        contextMenuTreeLeaf.indexData.index
                    )
                }
            }
        }

        MenuItem {
            text: qsTr("Import All Data from Excel")
            onTriggered: {
                if (contextMenuTreeLeaf.indexData) {
                    root.signalImportComponentFromExcel(
                        contextMenuTreeLeaf.indexData.row,
                        contextMenuTreeLeaf.indexData.column,
                        contextMenuTreeLeaf.indexData.index
                    )
                }
            }
        }

        // Added: 19.10.2026 — Separator then shared Copy to Clipboard on the design leaf.
        MenuSeparator{
            contentItem: Rectangle {
                implicitHeight: 1
                color: "#21be2b"
                Rectangle {
                    width: parent.width
                    height: 1
                    color: "#d0d0d0"
                }
            }
        }

        CopyToClipboardMenu {
            showProjectPath: true
            onSignalCopyRequested: function(kind) {
                if (contextMenuTreeLeaf.indexData) {
                    root.signalCopyLeafToClipboardRequested(
                        contextMenuTreeLeaf.indexData.row,
                        contextMenuTreeLeaf.indexData.column,
                        contextMenuTreeLeaf.indexData.index,
                        kind
                    )
                }
            }
        }

        property var indexData: null
    }
    
    // Context menu for leaf nodes
    Menu {
        id: contextMenuTreeNode
        
        property var indexData: null

        MenuItem {
            text: qsTr("Open Containing Folder")
            //icon.source: "qrc:/icon/Resource/main_menubar_global_library_open_xml.svg"

            onTriggered: {
                if (contextMenuTreeNode.indexData) {
                    root.signalOpenFolderRequested(
                        contextMenuTreeNode.indexData.row,
                        contextMenuTreeNode.indexData.column,
                        contextMenuTreeNode.indexData.index
                    )
                }
            }
        }

        MenuItem {
            text: qsTr("New Design")
            //icon.source: "qrc:/icon/Resource/main_menubar_global_library_open_xml.svg"

            onTriggered: {
                if (contextMenuTreeNode.indexData) {
                    root.signalNewDesignRequested(
                        contextMenuTreeNode.indexData.row,
                        contextMenuTreeNode.indexData.column,
                        contextMenuTreeNode.indexData.index
                    )
                }
            }
        }
    }

    function popupLeafMenuRightClick(row, column) {
            
        let index = treeView.index(row, column)
        treeView.applyCurrentIndex(index)

        
        // Get the Qt::WhatsThisRole data
        let roleValue = treeView.model.data(index, EnumQtItemDataRole.WhatsThisRole)
        let ipxActTypeValue = roleValue & 0xFF
        let kactusAttrValue = (roleValue >> 8) & 0xFF
        var isHierarchical = (roleValue >> 16) & 0x1
        var isLibrarySystem = (((roleValue >> 17) & 0x1)==1) ? true:false
        
        //console.log("popup row=", row, "column=", column)

        // Store index data for the menu
        contextMenuTreeLeaf.indexData = {
            row: row,
            column: column,
            index: index,
            ipxActTypeValue: ipxActTypeValue,
            kactusAttrValue: kactusAttrValue,
            isHierarchical: isHierarchical,
            isLibrarySystem: isLibrarySystem,
        }
                                    
        // Show context menu at cursor position
        contextMenuTreeLeaf.popup()
    }

    function popupTreeMenuRightClick(row, column) {
        let index = treeView.index(row, column)

        treeView.applyCurrentIndex(index)

        contextMenuTreeNode.indexData = {
            row: row,
            column: column,
            index: index
        }

        contextMenuTreeNode.popup()
    }

    // The model needs to be a QAbstractItemModel
    // model: yourTreeModel

    delegate: Item {
        implicitWidth: padding + label.x + label.implicitWidth + padding
        implicitHeight: label.implicitHeight * 1.5

        readonly property real indentation: 20
        readonly property real padding: 5

        // Assigned to by TreeView:
        required property TreeView treeView
        required property bool isTreeNode
        required property bool expanded
        required property bool hasChildren
        required property int depth
        required property int row
        required property int column
        required property bool current

        // Function to get icon path based on IPXactType and KactusAttribute
        function getIconPath(ipxActTypeValue, kactusAttrValue, isHierarchical) {
            if (ipxActTypeValue === EnumIPXactType.Component) {
                
                if(isHierarchical) {
                
                    if (kactusAttrValue === 1) {  // SYSTEM
                        return "qrc:/icon/Resource/kactus2/hide.png"
                    } 
                    else if (kactusAttrValue === 2) {  // SW
                        // Note: Hierarchical check would need additional data
                        // For now, use default SW component icon
                        return "qrc:/icon/Resource/kactus2/hier-sw-component.png"
                    } 
                    else {  // HW (default)
                        return "qrc:/icon/Resource/kactus2/hier-hw-component.png"
                    }
                }
                else {
                    // Component icons based on implementation
                    // KactusAttribute::SYSTEM = 1, SW = 2, HW = 0
                    if (kactusAttrValue === 1) {  // SYSTEM
                        return "qrc:/icon/Resource/kactus2/system-component.png"
                    } 
                    else if (kactusAttrValue === 2) {  // SW
                        // Note: Hierarchical check would need additional data
                        // For now, use default SW component icon
                        return "qrc:/icon/Resource/kactus2/sw-component48x48.png"
                    } 
                    else {  // HW (default)
                        return "qrc:/icon/Resource/kactus2/hw-component.png"
                    }
                }
                

            } 
            else if (ipxActTypeValue === EnumIPXactType.BusDefinition) {
                return "qrc:/icon/Resource/kactus2/bus-def.png"
            } else if (ipxActTypeValue === EnumIPXactType.AbstractionDefinition) {
                return "qrc:/icon/Resource/kactus2/abs-def.png"
            } else if (ipxActTypeValue === EnumIPXactType.Design) {
                // Design icons based on implementation
                if (kactusAttrValue === 2 || kactusAttrValue === 1) {  // SW or SYSTEM
                    return "qrc:/icon/Resource/kactus2/sw-design48x48.png"
                } else {  // HW
                    return "qrc:/icon/Resource/kactus2/hw-design.png"
                }
            } else if (ipxActTypeValue === EnumIPXactType.DesignConfiguration) {
                return "qrc:/icon/Resource/kactus2/configuration.png"
            } else if (ipxActTypeValue === EnumIPXactType.Catalog) {
                return "qrc:/icon/Resource/kactus2/catalog.png"
            } else if (ipxActTypeValue === EnumIPXactType.ComDefinition) {
                return "qrc:/icon/Resource/kactus2/new-com_definition.png"
            } else if (ipxActTypeValue === EnumIPXactType.ApiDefinition) {
                return "qrc:/icon/Resource/kactus2/new-api_definition.png"
            }
            return ""
        }

        // Rotate indicator when expanded by the user
        // (requires TreeView to have a selectionModel)
        property Animation indicatorAnimation: NumberAnimation {
            target: indicator
            property: "rotation"
            from: expanded ? 0 : 90
            to: expanded ? 90 : 0
            duration: 100
            easing.type: Easing.OutQuart
        }
        TableView.onPooled: indicatorAnimation.complete()
        TableView.onReused: if (current) indicatorAnimation.start()
        onExpandedChanged: indicator.rotation = expanded ? 90 : 0

        Rectangle {
            id: background
            anchors.fill: parent
            color : "white"
            //color: row === treeView.currentRow ? palette.highlight : "black"
            //opacity: (treeView.alternatingRows && row % 2 !== 0) ? 0.3 : 0.1
        }

        Label {
            id: indicator
            x: padding + (depth * indentation)
            anchors.verticalCenter: parent.verticalCenter
            visible: isTreeNode && hasChildren
            text: "▶"

            TapHandler {
                onSingleTapped: {
                    let index = treeView.index(row, column)
                    treeView.applyCurrentIndex(index)
                    treeView.toggleExpanded(row)
                }
            }
        }

        // Container for node content (icon + label) with hover effect
        Item {
            id: nodeContent
            x: padding + (isTreeNode ? (depth + 1) * indentation : 0)
            anchors.verticalCenter: parent.verticalCenter
            height: parent.height
            implicitWidth: rowLayout.implicitWidth

            Rectangle {
                id: nodeBackground
                anchors.fill: parent
                color: hoverHandler.hovered ? "#e3f2fd" : "white"
                
                Behavior on color {
                    ColorAnimation {
                        duration: 150
                    }
                }
            }
            
            HoverHandler {
                id: hoverHandler
            }

            // Leaf icon+label: click opens the leaf, double-click opens the component.
            // MouseArea, not TapHandler: a drag MouseArea would swallow onDoubleTapped.
            // Added: 22.10.2026
            MouseArea {
                id: dragMouseArea
                anchors.fill: parent
                enabled: !hasChildren || !isTreeNode
                acceptedButtons: Qt.LeftButton
                z: 1

                property point dragStartPos

                onPressed: function(mouse) {
                    dragStartPos = Qt.point(mouse.x, mouse.y)
                }

                onPositionChanged: function(mouse) {
                    if (pressed) {
                        var dragDistance = Math.abs(mouse.x - dragStartPos.x) + Math.abs(mouse.y - dragStartPos.y)
                        if (dragDistance > 10) {
                            let index = treeView.index(row, column)
                            root.signalDragStarted(row, column, index)
                            dragMouseArea.enabled = false
                            Qt.callLater(function() { dragMouseArea.enabled = true })
                        }
                    }
                }

                onReleased: function(mouse) {
                    let index = treeView.index(row, column)
                    treeView.applyCurrentIndex(index)
                    root.signalLeafItemClicked(row, column, index)
                }

                onDoubleClicked: function(mouse) {
                    let index = treeView.index(row, column)
                    treeView.applyCurrentIndex(index)
                    root.signalOpenComponentRequested(row, column, index)
                }
            }

            Row {
                id: rowLayout
                anchors.verticalCenter: parent.verticalCenter
                spacing: 5

                // Icon component for leaf nodes
                Image {
                    id: itemIcon
                    anchors.verticalCenter: parent.verticalCenter
                    width: 16
                    height: 16
                    source: {
                        if (!hasChildren || !isTreeNode) {
                            let index = treeView.index(row, column)
                            // Get IPXactType and KactusAttribute from WhatsThisRole
                            let roleValue = treeView.model.data(index, EnumQtItemDataRole.WhatsThisRole)
                            let ipxActTypeValue = roleValue & 0xFF
                            let kactusAttrValue = (roleValue >> 8) & 0xFF
                            var isHierarchical = (roleValue >> 16) & 0x1

                            let iconPath = getIconPath(ipxActTypeValue, kactusAttrValue, isHierarchical)
                            //console.log("[Cafri] iconPath=", iconPath, "ipxActTypeValue=", ipxActTypeValue)

                            return iconPath
                            
                        }
                        return ""
                    }
                    visible: !hasChildren || !isTreeNode
                    fillMode: Image.PreserveAspectFit

                    // Handle clicks on items without children
                    TapHandler {
                        // Only handle clicks if the item has no children
                        //enabled: !hasChildren || !isTreeNode
                        acceptedButtons: Qt.RightButton

                        onSingleTapped: {
                            // Only emit signal if item has no children
                            if (!hasChildren || !isTreeNode) {
                                popupLeafMenuRightClick(row, column)
                            }
                            else {
                                popupTreeMenuRightClick(row, column)
                            }
                        }
                    }
                }

                Label {
                    id: label
                    anchors.verticalCenter: parent.verticalCenter
                    width: implicitWidth
                    clip: true
                    text: model.display
                    color: (current && (!hasChildren || !isTreeNode)) ? "red" : "black"

                    // Font styling
                    font.pixelSize: 14
                    font.weight: Font.Normal  // or Font.Medium, Font.Bold
                    font.underline: (current) ? true : false  // Underline when selected leaf node

                    // Handle clicks on items without children
                    TapHandler {
                        // Only handle clicks if the item has no children
                        //enabled: !hasChildren || !isTreeNode
                        acceptedButtons: Qt.RightButton

                        onSingleTapped: {
                            // Only emit signal if item has no children
                            if (!hasChildren || !isTreeNode) {
                                popupLeafMenuRightClick(row, column)
                            }
                            else {
                                popupTreeMenuRightClick(row, column)
                            }
                        }
                    }
                }  // End of Label
            }  // End of Row layout

        }  // End of  Item
        
    } // end of 'delegate: Item'

} // end of 'TreeView'
