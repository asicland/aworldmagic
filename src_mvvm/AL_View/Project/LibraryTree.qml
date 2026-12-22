import QtQuick
import QtQuick.Controls
import AL_Model 1.0
import "../"

TreeView {
    id: treeView
    clip: true
    
    anchors.left: parent.left
    anchors.leftMargin: 10
    anchors.top: parent.top
    anchors.topMargin: 10
    anchors.right: parent.right
    anchors.bottom: parent.bottom
    
    model: ModelData


    selectionModel: ItemSelectionModel {}
    focus: true

    // TreeView delegate `current` when selectionModel lags (e.g. branch label click)
    property int currentTreeRow: -1

    // Synced from C++ LibraryTree::SyncProjectOpenToQml (project Default Dir). Added: 09.09.2026
    property bool projectOpen: false

    // Set by leaf/branch popup; empty-space handler skips while true. Added: 09.09.2026
    property bool nodeContextMenuActive: false

    // Epoch ms; empty-space menu ignored until this time after node menu closes. Added: 09.09.2026
    property real ignoreEmptyMenuUntilMs: 0

    // Application Output: [PrjLib.ctx] ... Debug build only via IsDebugBuild. Added: 09.09.2026
    // Changed: 09.09.2026 — Gate on C++ QT_DEBUG (IsDebugBuild context property).
    property bool debugContextMenu: (typeof IsDebugBuild !== "undefined") ? IsDebugBuild : false

    function debugCtx(msg) {
        if (debugContextMenu)
            console.log("[PrjLib.ctx]", msg)
    }

    /*!
     * Clear node guard and suppress empty menu briefly (menu-dismiss right-click / cell miss).
     * Added: 09.09.2026
     */
    function armIgnoreEmptyMenu() {
        nodeContextMenuActive = false
        ignoreEmptyMenuUntilMs = Date.now() + 300
        debugCtx("armIgnoreEmptyMenu untilMs=" + ignoreEmptyMenuUntilMs)
    }

    function markNodeContextMenuActive() {
        nodeContextMenuActive = true
        debugCtx("nodeContextMenuActive=true")
    }

    // Set false to silence [LibTree.*] logs in Application Output
    property bool debugLeftKey: true

    // VLNV library depth: vendor 0, library 1, name 2, version 3. Added: 04.11.2026
    readonly property int vlnvLibraryDepth: 1

    // VLNV name depth: vendor 0, library 1, name 2, version 3. Added: 26.10.2026
    readonly property int vlnvNameDepth: 2

    // Changed: 04.11.2026 — Shared by VLNV library and name sibling jumps.
    // Typed prefix for the VLNV-name sibling jump. Added: 26.10.2026
    property string keyboardNamePrefix: ""

    // Changed: 04.11.2026 — Also stamped when the prefix is typed on a VLNV library row.
    // Epoch ms of the last VLNV-name prefix key. Added: 26.10.2026
    property real keyboardNamePrefixMs: 0

    // Depth of the row that built keyboardNamePrefix. Added: 04.11.2026
    property int keyboardNamePrefixDepth: -1

    // Successive letters within this window extend the prefix. Added: 26.10.2026
    readonly property int keyboardNamePrefixIntervalMs: 1000

    function rowDisplayLabel(row) {
        const idx = index(row, 0)
        if (!idx || !idx.valid)
            return "?"
        const text = model.data(idx, Qt.DisplayRole)
        return (text !== undefined && text !== null) ? text : "?"
    }

    function debugLeft(tag, detail) {
        if (!debugLeftKey)
            return
        if (detail === undefined)
            console.log("[LibTree." + tag + "]")
        else
            console.log("[LibTree." + tag + "]", detail)
    }

    function applyCurrentIndex(index) {
        if (!index || !index.valid) {
            debugLeft("applyCurrent", "invalid index")
            return
        }
        debugLeft("applyCurrent", "row=" + index.row + " label=" + rowDisplayLabel(index.row))
        currentTreeRow = index.row
        selectionModel.setCurrentIndex(index, ItemSelectionModel.SelectCurrent)
        forceActiveFocus()
    }

    // Keep ItemSelectionModel aligned with TreeView keyboard/highlight row (arrow keys, etc.)
    function syncSelectionToViewRow(row) {
        if (row < 0)
            return
        const idx = index(row, 0)
        if (!idx || !idx.valid)
            return
        currentTreeRow = row
        const cur = selectionModel.currentIndex
        if (!cur.valid || cur.row !== row)
            selectionModel.setCurrentIndex(idx, ItemSelectionModel.SelectCurrent)
    }

    onCurrentRowChanged: syncSelectionToViewRow(currentRow)

    // awm-tree-keyboard.mdc: Left — expanded: collapse; leaf/collapsed branch: focus parent
    Keys.priority: Keys.BeforeItem
    Keys.onPressed: function(event) {
        // Changed: 04.11.2026 — VLNV library rows jump to a sibling library on a-z.
        // Changed: 26.10.2026 — VLNV name rows jump to a sibling name on a-z.
        if (jumpToNameSiblingByLetter(event))
            return
        if (!debugLeftKey)
            return
        if (event.key === Qt.Key_Left)
            return
        debugLeft("Keys", "key=" + event.key + " activeFocus=" + activeFocus)
    }
    Keys.onLeftPressed: function(event) {
        debugLeft("Left", "pressed activeFocus=" + activeFocus
                  + " focus=" + focus
                  + " currentTreeRow=" + currentTreeRow)

        const idx = selectionModel.currentIndex
        let row = treeViewRowFromCurrentIndex()
        if (row >= 0)
            syncSelectionToViewRow(row)
        debugLeft("Left", "row=" + row
                  + " sel.valid=" + (idx && idx.valid)
                  + " sel.row=" + ((idx && idx.valid) ? idx.row : -1)
                  + " currentTreeRow=" + currentTreeRow
                  + " view.currentRow=" + ((typeof currentRow === "number") ? currentRow : "n/a"))

        if (row < 0) {
            debugLeft("Left", "ABORT: no row")
            return
        }

        const expanded = isExpanded(row)
        debugLeft("Left", "row=" + row
                  + " depth=" + depth(row)
                  + " expanded=" + expanded
                  + " label=" + rowDisplayLabel(row))

        if (expanded) {
            debugLeft("Left", "-> collapse row=" + row)
            collapse(row)
            event.accepted = true
            return
        }

        const parentRow = findParentRow(row)
        debugLeft("Left", "parentRow=" + parentRow
                  + (parentRow >= 0 ? (" parentLabel=" + rowDisplayLabel(parentRow)) : ""))

        if (parentRow < 0) {
            debugLeft("Left", "ABORT: no parent")
            return
        }

        const parentIdx = index(parentRow, 0)
        if (parentIdx && parentIdx.valid) {
            debugLeft("Left", "-> focus parent row=" + parentRow)
            applyCurrentIndex(parentIdx)
            positionViewAtRow(parentRow, Qt.AlignVCenter)
        } else {
            debugLeft("Left", "ABORT: parent index invalid")
        }
        event.accepted = true
    }

    // awm-tree-keyboard.mdc: Enter/Return on Leaf — same as double-click. Added: 18.09.2026
    Keys.onReturnPressed: function(event) { activateFocusedLeafLikeDoubleClick(event) }
    Keys.onEnterPressed: function(event) { activateFocusedLeafLikeDoubleClick(event) }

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
        signalLeafItemDoubleClicked(row, column, index)
        event.accepted = true
    }

    function treeViewRowFromCurrentIndex() {
        const idx = selectionModel.currentIndex
        const selRow = (idx && idx.valid) ? idx.row : -1
        const r2 = currentTreeRow
        const r3 = (typeof currentRow === "number" && currentRow >= 0) ? currentRow : -1

        if (r3 >= 0 && selRow >= 0 && r3 !== selRow)
            debugLeft("rowFrom", "STALE sel=" + selRow + " vs currentRow=" + r3 + " -> use currentRow")
        else
            debugLeft("rowFrom", "sel=" + selRow + " currentTreeRow=" + r2 + " currentRow=" + r3)

        // TreeView currentRow = keyboard/highlight row; selectionModel can lag after arrow keys
        if (r3 >= 0)
            return r3
        if (selRow >= 0)
            return selRow
        if (r2 >= 0)
            return r2
        return -1
    }

    function findParentRow(row) {
        const d = depth(row)
        debugLeft("findParent", "row=" + row + " depth=" + d)
        if (d <= 0)
            return -1
        for (let r = row - 1; r >= 0; --r) {
            if (depth(r) === d - 1) {
                debugLeft("findParent", "-> " + r + " label=" + rowDisplayLabel(r))
                return r
            }
        }
        debugLeft("findParent", "-> -1 (not found)")
        return -1
    }

    //-----
    // Function: namePrefixCharFromKey()
    // Date: 26.10.2026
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
    // Date: 26.10.2026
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
    // Date: 26.10.2026
    // Flat rows that share row's parent and depth. Expanded descendants
    // (deeper rows) are skipped. Stops at the next uncle.
    //-----
    function siblingRowsAtSameDepth(row) {
        const d = depth(row)
        const parentRow = findParentRow(row)
        if (parentRow < 0)
            return []
        const parentDepth = depth(parentRow)
        const siblings = []
        const limit = treeView.rows
        for (let r = parentRow + 1; r < limit; ++r) {
            const rd = depth(r)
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
    // Date: 26.10.2026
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
        const rowDepth = depth(row)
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
        debugLeft("NameKey", "prefix=" + prefix
                  + " from=" + rowDisplayLabel(row)
                  + " to=" + (found >= 0 ? rowDisplayLabel(found) : "(none)"))
        if (found < 0 || found === row)
            return true

        const target = index(found, 0)
        if (!target || !target.valid)
            return true
        applyCurrentIndex(target)
        positionViewAtRow(found, Qt.AlignVCenter)
        return true
    }

    function requestOpenLibraryXml(indexData, xmlKind, openExternally) {
        if (!indexData)
            return
        treeView.signalOpenLibraryXmlRequested(
            indexData.row,
            indexData.column,
            indexData.index,
            xmlKind,
            openExternally
        )
    }
    
    signal signalLeafItemClicked(int row, int column, var modelData)
    signal signalLeafItemDoubleClicked(int row, int column, var modelData)
    // xmlKind: 0 document .xml, 1 bus .absDef.xml. openExternally false is the internal editor.
    signal signalOpenLibraryXmlRequested(int row, int column, var modelData, int xmlKind, bool openExternally)
    signal signalOpenContainingFolderRequested(int row, int column, var modelData)
    signal signalOpenFolderRequested(int row, int column, var modelData)
    // Added: 02.10.2026 — Component Wizard (same SSOT as project component wizard).
    signal signalOpenComponentWizard(int row, int column, var modelData)
    signal signalDragStarted(int row, int column, var modelData)
    signal signalCopyThisVlnv(int row, int column, var modelData)
    signal signalDeleteThisVlnv(int row, int column, var modelData)
    signal signalRenameThisVlnv(int row, int column, var modelData)
    // Added: 22.10.2026 — Component bulk Excel export/import (same sheets as G-Lib).
    signal signalExportComponentToExcel(int row, int column, var modelData)
    signal signalImportComponentFromExcel(int row, int column, var modelData)
    // kind: vlnv, name, xmlPath, folderPath. Added: 19.10.2026
    signal signalCopyLeafToClipboardRequested(int row, int column, var modelData, string kind)
    // Added: 27.10.2026 — New Design Wrapper for a Component leaf (same signal as the main menu).
    signal signalNewDesignWrapper(int row, int column, var modelData)
    // Empty-space context menu (same path as Project > New > IP / IO). Added: 31.08.2026
    signal signalNewIPRequested()
    signal signalNewIORequested()
    
    function selectItemExpand(rowIdx, expecedNodeName) {

        //console.log("[selectItemExpand] ---------------")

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
            //console.log("[selectItemExpand] text:", text)
            
            if(text == expecedNodeName) {
                expand(rowIdx)
                //console.log("[selectItemExpand] Expanded rowIdx=", rowIdx)
                searchedNodeIdx = rowIdx
            }
            else {
                collapse(rowIdx)
                //console.log("[selectItemExpand] UnExpanded rowIdx=", rowIdx)
            }

            rowIdx++
        }

        return searchedNodeIdx
    }

    function selectItemWithVLNV(vendor, library, name, version) {
        
        //console.log("[selectItemWithVLNV] Searching:", vendor, library, name, version)
        
        //console.log("[selectItemWithVLNV] rootIndex.data():", rootIndex.data())
        //expandRecursively(rootIndex, 3)
        
        var rowIdx = 0;

        rowIdx = selectItemExpand(rowIdx, vendor)
        //console.log("[selectItemExpand] vendor rowIdx=", rowIdx)

        rowIdx = selectItemExpand(rowIdx + 1, library)
        //console.log("[selectItemExpand] library rowIdx=", rowIdx)

        rowIdx = selectItemExpand(rowIdx + 1, name)
        //console.log("[selectItemExpand] name library=", rowIdx)

        rowIdx = selectItemExpand(rowIdx + 1, version)
        //console.log("[selectItemExpand] name library=", rowIdx)

        var modelIdx = treeView.index(rowIdx, 0)
        if (modelIdx && modelIdx.valid) {
            applyCurrentIndex(modelIdx)
            treeView.positionViewAtRow(rowIdx, Qt.AlignVCenter)
        }

        return true
    }

    // Expand only the matching child at the next depth. Other rows stay as they are.
    function revealChildByName(parentRow, expectedName) {
        var parentDepth = parentRow < 0 ? -1 : depth(parentRow)
        if (parentRow >= 0)
            expand(parentRow)

        var row = parentRow < 0 ? 0 : parentRow + 1
        while (true) {
            var modelIdx = index(row, 0)
            if (!modelIdx || !modelIdx.valid)
                return -1

            var rowDepth = depth(row)
            if (parentRow >= 0 && rowDepth <= parentDepth)
                return -1

            if (rowDepth === parentDepth + 1) {
                var text = model.data(modelIdx, Qt.DisplayRole)
                if (text == expectedName)
                    return row
            }
            row++
        }
    }

    // Focus the copied vendor/library/name/version leaf without collapsing other branches.
    function revealItemWithVLNV(vendor, library, name, version) {
        var vendorRow = revealChildByName(-1, vendor)
        if (vendorRow < 0)
            return false
        var libraryRow = revealChildByName(vendorRow, library)
        if (libraryRow < 0)
            return false
        var nameRow = revealChildByName(libraryRow, name)
        if (nameRow < 0)
            return false
        var versionRow = revealChildByName(nameRow, version)
        if (versionRow < 0)
            return false

        var modelIdx = index(versionRow, 0)
        if (modelIdx && modelIdx.valid) {
            applyCurrentIndex(modelIdx)
            positionViewAtRow(versionRow, Qt.AlignVCenter)
        }
        return true
    }

    // Context menu for leaf nodes
    Menu {
        id: contextMenu

        // Changed: 09.09.2026 — Clear node-menu guard when leaf menu closes.
        // Changed: 09.09.2026 — Arm short ignore so dismiss/right-click does not open empty menu.
        onClosed: treeView.armIgnoreEmptyMenu()

        MenuItem {
            text: qsTr("Open Component")
            onTriggered: {
                if (contextMenu.indexData) {
                    treeView.signalLeafItemDoubleClicked(
                        contextMenu.indexData.row,
                        contextMenu.indexData.column,
                        contextMenu.indexData.index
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
            text: qsTr("Open XML")
            //icon.source: "qrc:/icon/Resource/main_menubar_global_library_open_xml.svg"
            onTriggered: treeView.requestOpenLibraryXml(contextMenu.indexData, 0, false)
        }

        MenuItem {
            text: qsTr("Open XML Externally")
            onTriggered: treeView.requestOpenLibraryXml(contextMenu.indexData, 0, true)
        }
        
        MenuItem {
            text: qsTr("Open Containing Folder")
            //icon.source: "qrc:/icon/Resource/main_menubar_global_library_open_xml.svg"
            onTriggered: {
                if (contextMenu.indexData) {
                    treeView.signalOpenContainingFolderRequested(
                        contextMenu.indexData.row,
                        contextMenu.indexData.column,
                        contextMenu.indexData.index
                    )
                }
            }
        }

        // Added: 02.10.2026 — Component Wizard below Open Containing Folder (Designer Shell SSOT).
        MenuItem {
            text: qsTr("Component Wizard")
            onTriggered: {
                if (contextMenu.indexData) {
                    treeView.signalOpenComponentWizard(
                        contextMenu.indexData.row,
                        contextMenu.indexData.column,
                        contextMenu.indexData.index
                    )
                }
            }
        }

        // Changed: 14.09.2026 — Separator after Open Containing Folder.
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
            text: qsTr("Copy this VLNV")
            //icon.source: "qrc:/icon/Resource/main_menubar_global_library_open_xml.svg"
            onTriggered: {
                if (contextMenu.indexData) {
                    treeView.signalCopyThisVlnv(
                        contextMenu.indexData.row,
                        contextMenu.indexData.column,
                        contextMenu.indexData.index
                    )
                }
            }
        }

        MenuItem {
            text: qsTr("Rename this VLNV")
            onTriggered: {
                if (contextMenu.indexData) {
                    treeView.signalRenameThisVlnv(
                        contextMenu.indexData.row,
                        contextMenu.indexData.column,
                        contextMenu.indexData.index
                    )
                }
            }
        }

        // Changed: 14.09.2026 — Separator under Rename; Delete follows below.
        // Changed: 22.10.2026 — This separator splits Rename from Excel; Delete has its own separator.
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
            // Added: 22.10.2026 — Component bulk export to {componentDir}/Export.xlsx.
            text: qsTr("Export All Data to Excel")
            visible: contextMenu.indexData && (contextMenu.indexData.ipxActTypeValue === EnumIPXactType.Component)
            onTriggered: {
                if (contextMenu.indexData) {
                    treeView.signalExportComponentToExcel(
                        contextMenu.indexData.row,
                        contextMenu.indexData.column,
                        contextMenu.indexData.index
                    )
                }
            }
        }

        MenuItem {
            // Added: 22.10.2026 — Component bulk import from a selected .xlsx.
            text: qsTr("Import All Data from Excel")
            visible: contextMenu.indexData && (contextMenu.indexData.ipxActTypeValue === EnumIPXactType.Component)
            onTriggered: {
                if (contextMenu.indexData) {
                    treeView.signalImportComponentFromExcel(
                        contextMenu.indexData.row,
                        contextMenu.indexData.column,
                        contextMenu.indexData.index
                    )
                }
            }
        }

        MenuSeparator {
            // Added: 22.10.2026 — Keep Delete below Excel on Component leaves only.
            visible: contextMenu.indexData && (contextMenu.indexData.ipxActTypeValue === EnumIPXactType.Component)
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
            text: qsTr("Delete this VLNV")
            //icon.source: "qrc:/icon/Resource/main_menubar_global_library_open_xml.svg"
            onTriggered: {
                if (contextMenu.indexData) {
                    treeView.signalDeleteThisVlnv(
                        contextMenu.indexData.row,
                        contextMenu.indexData.column,
                        contextMenu.indexData.index
                    )
                }
            }
        }

        // Added: 19.10.2026 — Separator then shared Copy to Clipboard on the component leaf.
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
                if (contextMenu.indexData) {
                    treeView.signalCopyLeafToClipboardRequested(
                        contextMenu.indexData.row,
                        contextMenu.indexData.column,
                        contextMenu.indexData.index,
                        kind
                    )
                }
            }
        }

        // Added: 27.10.2026 — Separator then New Design Wrapper on a Component leaf.
        MenuSeparator {
            visible: contextMenu.indexData && (contextMenu.indexData.ipxActTypeValue === EnumIPXactType.Component)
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
            text: qsTr("New Design Wrapper")
            visible: contextMenu.indexData && (contextMenu.indexData.ipxActTypeValue === EnumIPXactType.Component)
            onTriggered: {
                if (contextMenu.indexData) {
                    treeView.signalNewDesignWrapper(
                        contextMenu.indexData.row,
                        contextMenu.indexData.column,
                        contextMenu.indexData.index
                    )
                }
            }
        }

        property var indexData: null
    }

    Menu {
        id: contextMenuBus

        // Changed: 09.09.2026 — Clear node-menu guard when bus menu closes.
        // Changed: 09.09.2026 — Arm short ignore so dismiss/right-click does not open empty menu.
        onClosed: treeView.armIgnoreEmptyMenu()

        MenuItem {
            text: qsTr("Open Bus Interface")
            onTriggered: {
                if (contextMenuBus.indexData) {
                    treeView.signalLeafItemDoubleClicked(
                        contextMenuBus.indexData.row,
                        contextMenuBus.indexData.column,
                        contextMenuBus.indexData.index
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
                onTriggered: treeView.requestOpenLibraryXml(contextMenuBus.indexData, 0, false)
            }

            MenuItem {
                text: qsTr("Open XML (.absDef.xml)")
                //icon.source: "qrc:/icon/Resource/main_menubar_global_library_open_xml.svg"
                onTriggered: treeView.requestOpenLibraryXml(contextMenuBus.indexData, 1, false)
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
                onTriggered: treeView.requestOpenLibraryXml(contextMenuBus.indexData, 0, true)
            }

            MenuItem {
                text: qsTr("Open XML (.absDef.xml) Externally")
                onTriggered: treeView.requestOpenLibraryXml(contextMenuBus.indexData, 1, true)
            }
        }
        
        MenuItem {
            text: qsTr("Open Containing Folder")
            //icon.source: "qrc:/icon/Resource/main_menubar_global_library_open_xml.svg"
            onTriggered: {
                if (contextMenuBus.indexData) {
                    treeView.signalOpenContainingFolderRequested(
                        contextMenuBus.indexData.row,
                        contextMenuBus.indexData.column,
                        contextMenuBus.indexData.index
                    )
                }
            }
        }

        // Changed: 14.09.2026 — Separator after Open Containing Folder.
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
            text: qsTr("Copy this VLNV")
            //icon.source: "qrc:/icon/Resource/main_menubar_global_library_open_xml.svg"
            onTriggered: {
                if (contextMenuBus.indexData) {
                    treeView.signalCopyThisVlnv(
                        contextMenuBus.indexData.row,
                        contextMenuBus.indexData.column,
                        contextMenuBus.indexData.index
                    )
                }
            }
        }

        MenuItem {
            text: qsTr("Rename this VLNV")
            onTriggered: {
                if (contextMenuBus.indexData) {
                    treeView.signalRenameThisVlnv(
                        contextMenuBus.indexData.row,
                        contextMenuBus.indexData.column,
                        contextMenuBus.indexData.index
                    )
                }
            }
        }

        // Changed: 14.09.2026 — Separator under Rename; Delete follows below.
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
            text: qsTr("Delete this VLNV")
            //icon.source: "qrc:/icon/Resource/main_menubar_global_library_open_xml.svg"
            onTriggered: {
                if (contextMenuBus.indexData) {
                    treeView.signalDeleteThisVlnv(
                        contextMenuBus.indexData.row,
                        contextMenuBus.indexData.column,
                        contextMenuBus.indexData.index
                    )
                }
            }
        }

        // Added: 19.10.2026 — Separator then shared Copy to Clipboard on the bus leaf.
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
                if (contextMenuBus.indexData) {
                    treeView.signalCopyLeafToClipboardRequested(
                        contextMenuBus.indexData.row,
                        contextMenuBus.indexData.column,
                        contextMenuBus.indexData.index,
                        kind
                    )
                }
            }
        }

        property var indexData: null
    }
    
    Menu {
        id: contextTreeMenu

        // Changed: 09.09.2026 — Clear node-menu guard when folder menu closes.
        // Changed: 09.09.2026 — Arm short ignore so dismiss/right-click does not open empty menu.
        onClosed: treeView.armIgnoreEmptyMenu()

        property var indexData: null
        
        MenuItem {
            text: qsTr("Open Containing Folder")
            //icon.source: "qrc:/icon/Resource/main_menubar_global_library_open_xml.svg"
            onTriggered: {
                if (contextTreeMenu.indexData) {
                    treeView.signalOpenFolderRequested(
                        contextTreeMenu.indexData.row,
                        contextTreeMenu.indexData.column,
                        contextTreeMenu.indexData.index
                    )
                }
            }
        }
    }

    Menu {
        id: contextEmptyMenu

        MenuItem {
            text: qsTr("New IP")
            onTriggered: treeView.signalNewIPRequested()
        }
        MenuItem {
            text: qsTr("New IO")
            onTriggered: treeView.signalNewIORequested()
        }
    }

    // True when the point is not over a tree row (below last node, empty tree). Added: 31.08.2026
    // Changed: 09.09.2026 — cellAtPosition only; node dual-menu uses callLater + armIgnoreEmptyMenu.
    // Changed: 09.09.2026 — Do not treat y < contentHeight as non-empty (blocked real empty-space
    // menus when Flickable contentHeight fills the viewport).
    function isEmptySpaceAt(pos) {
        if (treeView.rows <= 0) {
            debugCtx("isEmptySpaceAt rows=0 -> true")
            return true
        }
        const cell = treeView.cellAtPosition(pos)
        const empty = !cell || cell.x < 0 || cell.y < 0
        debugCtx("isEmptySpaceAt pos=(" + pos.x + "," + pos.y + ") cell=("
                 + (cell ? cell.x : "?") + "," + (cell ? cell.y : "?")
                 + ") empty=" + empty)
        return empty
    }

    TapHandler {
        acceptedButtons: Qt.RightButton
        // Let row-delegate RightButton TapHandlers take the grab on a node. Added: 31.08.2026
        grabPermissions: PointerHandler.ApprovesTakeOverByAnything
        onSingleTapped: function(eventPoint) {
            // Changed: 09.09.2026 — Defer empty popup; skip if node menu active or ignore window.
            if (!treeView.projectOpen) {
                debugCtx("emptyTH skip projectOpen=false")
                return
            }
            const pos = eventPoint.position
            debugCtx("emptyTH sync tap")
            Qt.callLater(function() {
                debugCtx("emptyTH deferred active=" + treeView.nodeContextMenuActive
                         + " ignoreUntil=" + treeView.ignoreEmptyMenuUntilMs)
                if (treeView.nodeContextMenuActive)
                    return
                if (Date.now() < treeView.ignoreEmptyMenuUntilMs)
                    return
                if (treeView.isEmptySpaceAt(pos)) {
                    debugCtx("emptyTH -> contextEmptyMenu.popup")
                    contextEmptyMenu.popup()
                }
            })
        }
    }

    function popupMenuRightClick(row, column) {
            
        let index = treeView.index(row, column)
        treeView.applyCurrentIndex(index)

        
        // Get the Qt::WhatsThisRole data
        let roleValue = treeView.model.data(index, EnumQtItemDataRole.WhatsThisRole)
        let ipxActTypeValue = roleValue & 0xFF
        let kactusAttrValue = (roleValue >> 8) & 0xFF
        var isHierarchical = (roleValue >> 16) & 0x1
        var isLibrarySystem = (((roleValue >> 17) & 0x1)==1) ? true:false
        
        // Changed: 09.09.2026 — Mark node menu so deferred empty-space popup is suppressed.
        debugCtx("popupMenuRightClick row=" + row + " type=" + ipxActTypeValue)
        markNodeContextMenuActive()

        // Store index data for the menu
        contextMenu.indexData = {
            row: row,
            column: column,
            index: index,
            ipxActTypeValue: ipxActTypeValue,
            kactusAttrValue: kactusAttrValue,
            isHierarchical: isHierarchical,
            isLibrarySystem: isLibrarySystem,
        }
                                    
        // Show context menu at cursor position
        contextMenu.popup()
    }

    function popupMenuBusRightClick(row, column) {
            
        let index = treeView.index(row, column)
        treeView.applyCurrentIndex(index)
        
        // Get the Qt::WhatsThisRole data
        let roleValue = treeView.model.data(index, EnumQtItemDataRole.WhatsThisRole)
        let ipxActTypeValue = roleValue & 0xFF
        let kactusAttrValue = (roleValue >> 8) & 0xFF
        var isHierarchical = (roleValue >> 16) & 0x1
        var isLibrarySystem = (((roleValue >> 17) & 0x1)==1) ? true:false
        
        // Changed: 09.09.2026 — Mark node menu so deferred empty-space popup is suppressed.
        debugCtx("popupMenuBusRightClick row=" + row)
        markNodeContextMenuActive()

        // Store index data for the menu
        contextMenuBus.indexData = {
            row: row,
            column: column,
            index: index,
            ipxActTypeValue: ipxActTypeValue,
            kactusAttrValue: kactusAttrValue,
            isHierarchical: isHierarchical,
            isLibrarySystem: isLibrarySystem,
        }
                                    
        // Show context menu at cursor position
        contextMenuBus.popup()
    }

    function popupTreeMenuRightClick(row, column) {
        let index = treeView.index(row, column)

        treeView.applyCurrentIndex(index)

        // Changed: 09.09.2026 — Mark node menu so deferred empty-space popup is suppressed.
        debugCtx("popupTreeMenuRightClick row=" + row)
        markNodeContextMenuActive()
        
        contextTreeMenu.indexData = {
            row: row,
            column: column,
            index: index
        }
                                    
        contextTreeMenu.popup()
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
        function getIconPath(ipxActTypeValue, kactusAttrValue) {
            if (ipxActTypeValue === EnumIPXactType.Component) {
                // Component icons based on implementation
                // KactusAttribute::SYSTEM = 1, SW = 2, HW = 0
                if (kactusAttrValue === 1) {  // SYSTEM
                    return "qrc:/icon/Resource/kactus2/system-component.png"
                } else if (kactusAttrValue === 2) {  // SW
                    // Note: Hierarchical check would need additional data
                    // For now, use default SW component icon
                    return "qrc:/icon/Resource/kactus2/sw-component48x48.png"
                } else {  // HW (default)
                    return "qrc:/icon/Resource/kactus2/hw-component.png"
                }
            } else if (ipxActTypeValue === EnumIPXactType.BusDefinition) {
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
        onCurrentChanged: {
            if (current) {
                treeView.currentTreeRow = row
                treeView.debugLeft("delegate.current",
                                   "row=" + row
                                   + " display=" + model.display
                                   + " hasChildren=" + hasChildren
                                   + " isTreeNode=" + isTreeNode
                                   + " expanded=" + expanded)
            }
        }

        Rectangle {
            id: background
            anchors.fill: parent
            color : "white"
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

            // Branch row body click: set current index (leaf clicks use MouseArea below)
            TapHandler {
                enabled: isTreeNode && hasChildren
                acceptedButtons: Qt.LeftButton
                gesturePolicy: TapHandler.ReleaseWithinBounds
                onSingleTapped: {
                    treeView.applyCurrentIndex(treeView.index(row, column))
                }
            }

            // Leaf icon+label: click = schematic, double-click = Open Component (same as context menu).
            // MouseArea, not TapHandler: a drag MouseArea would swallow onDoubleTapped.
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
                            treeView.signalDragStarted(row, column, index)
                            dragMouseArea.enabled = false
                            Qt.callLater(function() { dragMouseArea.enabled = true })
                        }
                    }
                }

                onReleased: function(mouse) {
                    let index = treeView.index(row, column)
                    treeView.applyCurrentIndex(index)
                    treeView.signalLeafItemClicked(row, column, index)
                }

                onDoubleClicked: function(mouse) {
                    let index = treeView.index(row, column)
                    treeView.applyCurrentIndex(index)
                    treeView.signalLeafItemDoubleClicked(row, column, index)
                }
            }

            TapHandler {
                enabled: !hasChildren || !isTreeNode
                acceptedButtons: Qt.RightButton
                onSingleTapped: {
                    let index = treeView.index(row, column)
                    let roleValue = treeView.model.data(index, EnumQtItemDataRole.WhatsThisRole)
                    let ipxActTypeValue = roleValue & 0xFF
                    if (ipxActTypeValue === EnumIPXactType.BusDefinition)
                        popupMenuBusRightClick(row, column)
                    else
                        popupMenuRightClick(row, column)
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

                            let iconPath = getIconPath(ipxActTypeValue, kactusAttrValue)
                            //console.log("[Cafri] iconPath=", iconPath, "ipxActTypeValue=", ipxActTypeValue)

                            return iconPath
                            
                        }
                        return ""
                    }
                    visible: !hasChildren || !isTreeNode
                    fillMode: Image.PreserveAspectFit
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

                    // Branch folder menu; leaf right-click is nodeContent TapHandler.
                    TapHandler {
                        enabled: isTreeNode && hasChildren
                        acceptedButtons: Qt.RightButton
                        onSingleTapped: popupTreeMenuRightClick(row, column)
                    }

                }  // End of Label
            }  // End of Row layout

        }  // End of  Item
        
        /*
        // Right-click handler for context menu on leaf nodes
        TapHandler {
            acceptedButtons: Qt.RightButton
            //enabled: !hasChildren || !isTreeNode
            onSingleTapped: {

                console.log("ProjectLibrary Tree Reight Clicked")

                let index = treeView.index(row, column)
                treeView.applyCurrentIndex(index)
                
                // Get the Qt::WhatsThisRole data (role value 13)
                let roleValue = treeView.model.data(index, EnumQtItemDataRole.WhatsThisRole)
                
                // Extract the two values from the packed integer
                // Lower 8 bits = ipxActTypeValue
                // Upper bits (shifted by 8) = kactusAttrValue
                let ipxActTypeValue = roleValue & 0xFF
                let kactusAttrValue = (roleValue >> 8) & 0xFF
                
                //console.log("[Cafri] ipxActTypeValue=", ipxActTypeValue)
                //console.log("[Cafri] kactusAttrValue=", kactusAttrValue)
                
                // Store index data for the menu
                contextMenu.indexData = {
                    row: row,
                    column: column,
                    index: index,
                    ipxActTypeValue: ipxActTypeValue,
                    kactusAttrValue: kactusAttrValue,
                }
                    
                // Show context menu at cursor position
                contextMenu.popup()
            }
        }
        */

    } // end of 'delegate: Item'

} // end of 'TreeView'
