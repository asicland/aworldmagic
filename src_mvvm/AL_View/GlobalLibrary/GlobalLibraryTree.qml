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

    model: ModelData  // Use the exposed model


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

    // Walk flat TreeView rows at the current sibling band and expand the named node.
    // Added: 14.09.2026
    function selectItemExpand(rowIdx, expectedNodeName) {
        var searchedNodeIdx = -1
        while (true) {
            var modelIdx = treeView.index(rowIdx, 0)
            if (!modelIdx || !modelIdx.valid)
                break

            var text = model.data(modelIdx, Qt.DisplayRole)
            if (text == expectedNodeName) {
                expand(rowIdx)
                searchedNodeIdx = rowIdx
                break
            }
            rowIdx++
        }
        return searchedNodeIdx
    }

    // Expand vendor/library/name/version and select the leaf after New IP.
    // Added: 14.09.2026
    function selectItemWithVLNV(vendor, library, name, version) {
        var rowIdx = 0
        rowIdx = selectItemExpand(rowIdx, vendor)
        if (rowIdx < 0)
            return false
        rowIdx = selectItemExpand(rowIdx + 1, library)
        if (rowIdx < 0)
            return false
        rowIdx = selectItemExpand(rowIdx + 1, name)
        if (rowIdx < 0)
            return false
        rowIdx = selectItemExpand(rowIdx + 1, version)
        if (rowIdx < 0)
            return false

        var modelIdx = treeView.index(rowIdx, 0)
        if (modelIdx && modelIdx.valid) {
            applyCurrentIndex(modelIdx)
            treeView.positionViewAtRow(rowIdx, Qt.AlignVCenter)
        }
        return true
    }

    // awm-tree-keyboard.mdc: Left — expanded: collapse; leaf/collapsed branch: focus parent
    Keys.priority: Keys.BeforeItem
    // Changed: 04.11.2026 — a-z on a VLNV library jumps to a sibling library.
    // awm-tree-keyboard.mdc: a-z on a VLNV name jumps to a sibling name. Added: 30.10.2026
    Keys.onPressed: function(event) {
        if (jumpToNameSiblingByLetter(event))
            return
    }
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
    signal signalCreateIORequested(int row, int column, var modelData)
    signal signalCreateIPRequested(int row, int column, var modelData)
    // xmlKind: 0 document .xml, 1 bus .absDef.xml. openExternally false is the internal editor.
    signal signalOpenLibraryXmlRequested(int row, int column, var modelData, int xmlKind, bool openExternally)
    signal signalOpenVlnvRequested(int row, int column, var modelData)
    signal signalOpenContainingFolderRequested(int row, int column, var modelData)
    signal signalOpenFolderRequested(int row, int column, var modelData)
    signal signalDeleteVlnvRequested(int row, int column, var modelData)
    signal signalOpenComponentWizard(int row, int column, var modelData)
    signal signalExportComponentToExcel(int row, int column, var modelData)
    signal signalImportComponentFromExcel(int row, int column, var modelData)
    // Added: 13.09.2026 — Export selected Component (and used Bus/AbsDef) to ZIP.
    signal signalExportComponentToZip(int row, int column, var modelData)
    // Added: 13.09.2026 — Empty-space Import from ZIP (Component + Bus/AbsDef folders).
    signal signalImportFromZip()
    signal signalCopyComponentToProjectLibrary(int row, int column, var modelData)
    signal signalCopyBusToProjectLibrary(int row, int column, var modelData)
    // Added: 14.09.2026 — Vendor folder Copy to Project Library (all Components/Buses).
    signal signalCopyVendorToProjectLibrary(int row, int column, var modelData)
    // Added: 13.09.2026 — Copy selected VLNV into Global Library (new version).
    signal signalCopyComponentToGlobalLibrary(int row, int column, var modelData)
    signal signalCopyBusToGlobalLibrary(int row, int column, var modelData)
    signal signalDragStarted(int row, int column, var modelData)
    // kind: vlnv, name, xmlPath, folderPath. Added: 19.10.2026
    signal signalCopyLeafToClipboardRequested(int row, int column, var modelData, string kind)

    // Context menu for leaf nodes
    Menu {
        id: contextMenu

        // Changed: 09.09.2026 — Clear node-menu guard when leaf menu closes.
        // Changed: 09.09.2026 — Arm short ignore so dismiss/right-click does not open empty menu.
        onClosed: treeView.armIgnoreEmptyMenu()

        // Function to get menu text based on IPXactType
        function getOpenMenuText(ipxActTypeValue) {
            if (ipxActTypeValue === EnumIPXactType.Component) {
                return qsTr("Open Component")
            } else if (ipxActTypeValue === EnumIPXactType.BusDefinition) {
                return qsTr("Open Bus Definition")
            } else if (ipxActTypeValue === EnumIPXactType.Design) {
                return qsTr("Open Design")
            } else if (ipxActTypeValue === EnumIPXactType.AbstractionDefinition) {
                return qsTr("Open Abstraction Definition")
            } else if (ipxActTypeValue === EnumIPXactType.GeneratorChain) {
                return qsTr("Open Generator Chain")
            } else if (ipxActTypeValue === EnumIPXactType.Abstractor) {
                return qsTr("Open Abstractor")
            } else if (ipxActTypeValue === EnumIPXactType.DesignConfiguration) {
                return qsTr("Open Design Configuration")
            } else if (ipxActTypeValue === EnumIPXactType.Catalog) {
                return qsTr("Open Catalog")
            } else if (ipxActTypeValue === EnumIPXactType.ComDefinition) {
                return qsTr("Open COM Definition")
            } else if (ipxActTypeValue === EnumIPXactType.ApiDefinition) {
                return qsTr("Open API Definition")
            } else {
                return qsTr("Open")
            }
        }

        // Function to get icon source based on IPXactType
        function getOpenMenuIcon(ipxActTypeValue) {
            if (ipxActTypeValue === EnumIPXactType.Component) {
                return "qrc:/icon/Resource/symbol_ip.svg"
            } else if (ipxActTypeValue === EnumIPXactType.BusDefinition) {
                return "qrc:/icon/Resource/symbol_io.svg"
            } else {
                return ""  // No icon for other types
            }
        }

        MenuItem {
            id: openMenuItem
            text: contextMenu.indexData ? 
                  contextMenu.getOpenMenuText(contextMenu.indexData.ipxActTypeValue) : 
                  qsTr("Open")
            icon.source: contextMenu.indexData ? 
                         contextMenu.getOpenMenuIcon(contextMenu.indexData.ipxActTypeValue) : 
                         ""
            onTriggered: {
                if (contextMenu.indexData) {
                    treeView.signalOpenVlnvRequested(
                        contextMenu.indexData.row,
                        contextMenu.indexData.column,
                        contextMenu.indexData.index
                    )
                }
            }
        }

        /*
        MenuItem {
            text: qsTr("Import Port From Rtl")
            visible: contextMenu.indexData && (contextMenu.indexData.ipxActTypeValue === EnumIPXactType.Component)
            onTriggered: {
                if (contextMenu.indexData) {
                    treeView.signalOpenComponentWizard(
                        contextMenu.indexData.row,
                        contextMenu.indexData.column,
                        contextMenu.indexData.index
                    )
                }
            }
        }*/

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

        // Added: 02.10.2026 — Component Wizard below Open Containing Folder (glib SSOT).
        MenuItem {
            text: qsTr("Component Wizard")
            visible: contextMenu.indexData && (contextMenu.indexData.ipxActTypeValue === EnumIPXactType.Component)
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

        // Added: 13.09.2026 — Separate copy actions from Open/Delete.
        // Changed: 14.09.2026 — Delete moved to the bottom; this separator still splits Open from Copy.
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
            text: qsTr("Copy to Project Library")
            visible: contextMenu.indexData && (contextMenu.indexData.ipxActTypeValue === EnumIPXactType.Component)
            onTriggered: {
                if (contextMenu.indexData) {
                    treeView.signalCopyComponentToProjectLibrary(
                        contextMenu.indexData.row,
                        contextMenu.indexData.column,
                        contextMenu.indexData.index
                    )
                }
            }
        }

        MenuItem {
            // Added: 13.09.2026 — Duplicate Component into G-Lib with dest version suffix _0.
            text: qsTr("Copy to Global Library")
            visible: contextMenu.indexData && (contextMenu.indexData.ipxActTypeValue === EnumIPXactType.Component)
            onTriggered: {
                if (contextMenu.indexData) {
                    treeView.signalCopyComponentToGlobalLibrary(
                        contextMenu.indexData.row,
                        contextMenu.indexData.column,
                        contextMenu.indexData.index
                    )
                }
            }
        }

        // Changed: 09.09.2026 — Move bulk export to bottom with separator; rename for all-data export.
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

        // Added: 09.09.2026 — Bulk Import from Export.xlsx (clear-and-replace after warning).
        MenuItem {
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

        MenuItem {
            // Changed: 14.09.2026 — No separator above ZIP; Delete is last.
            text: qsTr("Export to ZIP")
            visible: contextMenu.indexData && (contextMenu.indexData.ipxActTypeValue === EnumIPXactType.Component)
            onTriggered: {
                if (contextMenu.indexData) {
                    treeView.signalExportComponentToZip(
                        contextMenu.indexData.row,
                        contextMenu.indexData.column,
                        contextMenu.indexData.index
                    )
                }
            }
        }

        // Changed: 14.09.2026 — Delete last, with a separator above (same as Prj-Lib).
        MenuSeparator {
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
            // Changed: 10.09.2026 — Rename G-Lib delete to match Prj-Lib "Delete this VLNV".
            // Changed: 14.09.2026 — Move to the bottom of the G-Lib leaf menu.
            text: qsTr("Delete this VLNV")
            //icon.source: "qrc:/icon/Resource/main_menubar_global_library_delete_vlnv.svg"
            onTriggered: {
                if (contextMenu.indexData) {
                    treeView.signalDeleteVlnvRequested(
                        contextMenu.indexData.row,
                        contextMenu.indexData.column,
                        contextMenu.indexData.index
                    )
                }
            }
        }

        // Added: 19.10.2026 — Separator then shared Copy to Clipboard on every leaf type.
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
            text: qsTr("Copy to Project Library")
            onTriggered: {
                if (contextMenuBus.indexData) {
                    treeView.signalCopyBusToProjectLibrary(
                        contextMenuBus.indexData.row,
                        contextMenuBus.indexData.column,
                        contextMenuBus.indexData.index
                    )
                }
            }
        }

        MenuItem {
            // Added: 13.09.2026 — Duplicate Bus into G-Lib with dest version suffix _0.
            text: qsTr("Copy to Global Library")
            onTriggered: {
                if (contextMenuBus.indexData) {
                    treeView.signalCopyBusToGlobalLibrary(
                        contextMenuBus.indexData.row,
                        contextMenuBus.indexData.column,
                        contextMenuBus.indexData.index
                    )
                }
            }
        }

        // Changed: 14.09.2026 — Delete last, with a separator above (same as Component leaf).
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
            // Changed: 10.09.2026 — Rename G-Lib delete; use contextMenuBus.indexData (was contextMenu).
            // Changed: 14.09.2026 — Move to the bottom of the G-Lib bus leaf menu.
            text: qsTr("Delete this VLNV")
            //icon.source: "qrc:/icon/Resource/main_menubar_global_library_delete_vlnv.svg"
            onTriggered: {
                if (contextMenuBus.indexData) {
                    treeView.signalDeleteVlnvRequested(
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

        // Added: 14.09.2026 — Vendor (depth 0) only; library/name folders stay hidden.
        MenuItem {
            text: qsTr("Copy to Project Library")
            visible: contextTreeMenu.indexData && contextTreeMenu.indexData.isVendor === true
            onTriggered: {
                if (contextTreeMenu.indexData) {
                    treeView.signalCopyVendorToProjectLibrary(
                        contextTreeMenu.indexData.row,
                        contextTreeMenu.indexData.column,
                        contextTreeMenu.indexData.index
                    )
                }
            }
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
            index: index,
            // Added: 14.09.2026 — depth 0 is the vendor band (root's direct children).
            isVendor: treeView.depth(row) === 0
        }

        contextTreeMenu.popup()
    }

    // Empty-space menu: Global New IP / New IO (same dialogs as main menu). Added: 09.09.2026
    Menu {
        id: contextEmptyMenu

        MenuItem {
            text: qsTr("New IP")
            onTriggered: treeView.signalCreateIPRequested(-1, -1, null)
        }
        MenuItem {
            text: qsTr("New IO")
            onTriggered: treeView.signalCreateIORequested(-1, -1, null)
        }

        // Added: 13.09.2026 — Bottom empty-space item: import VLNV folders from ZIP.
        MenuSeparator {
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
            text: qsTr("Import from ZIP")
            onTriggered: treeView.signalImportFromZip()
        }
    }

    // Set by leaf/branch popup; empty-space handler skips while true. Added: 09.09.2026
    property bool nodeContextMenuActive: false

    // Epoch ms; empty-space menu ignored until this time after node menu closes. Added: 09.09.2026
    property real ignoreEmptyMenuUntilMs: 0

    // Application Output: [GLib.ctx] ... Debug build only via IsDebugBuild. Added: 09.09.2026
    // Changed: 09.09.2026 — Gate on C++ QT_DEBUG (IsDebugBuild context property).
    property bool debugContextMenu: (typeof IsDebugBuild !== "undefined") ? IsDebugBuild : false

    function debugCtx(msg) {
        if (debugContextMenu)
            console.log("[GLib.ctx]", msg)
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

    // True when the point is not over a tree row (below last node, empty tree). Added: 09.09.2026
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

    function markNodeContextMenuActive() {
        nodeContextMenuActive = true
        debugCtx("nodeContextMenuActive=true")
    }

    TapHandler {
        acceptedButtons: Qt.RightButton
        // Let row-delegate RightButton TapHandlers take the grab on a node. Added: 09.09.2026
        grabPermissions: PointerHandler.ApprovesTakeOverByAnything
        onSingleTapped: function(eventPoint) {
            // Changed: 09.09.2026 — Defer empty popup; skip if node menu active or ignore window.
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

        // Background for the entire row (white, no hover)
        Rectangle {
            id: background
            anchors.fill: parent
            color: "white"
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
            // Changed: 09.09.2026 — Mirror Project LibraryTree so double-click reaches Open Component.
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
                let index = treeView.index(row, column)
                //treeView.applyCurrentIndex(index)
                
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
                    kactusAttrValue: kactusAttrValue
                }
                    
                // Show context menu at cursor position
                contextMenu.popup()
              
            }
            
        }
        */
        

    } // end of 'delegate: Item'

} // end of 'TreeView'
