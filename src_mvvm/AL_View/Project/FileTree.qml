import QtQuick
import QtQuick.Controls
import AL_Model 1.0

TreeView {
    id: treeView
    objectName: "fileTreeView"
    clip: true
    model: ModelData
    rootIndex: (typeof ModelData !== "undefined" && ModelData && ModelData.rootIndex !== undefined) ? ModelData.rootIndex : undefined


    selectionModel: ItemSelectionModel {}
    focus: true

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
        // Changed: 18.09.2026 — File VM opens editor on signalLeafItemClicked only
        // (signalOpenComponentRequested is not connected in File::SetupSignal).
        root.signalLeafItemClicked(row, column, index)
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

    function revealPathSegments(pathSegments) {
        if (!pathSegments || pathSegments.length === 0) {
            return
        }

        var rowIdx = 0
        for (var i = 0; i < pathSegments.length; ++i) {
            rowIdx = selectItemExpand(rowIdx, pathSegments[i])
            if (rowIdx < 0) {
                return
            }
            if (i < pathSegments.length - 1) {
                rowIdx = rowIdx + 1
            }
        }

        var modelIdx = treeView.index(rowIdx, 0)
        if (modelIdx && modelIdx.valid) {
            applyCurrentIndex(modelIdx)
            treeView.positionViewAtRow(rowIdx, Qt.AlignVCenter)
            forceActiveFocus()
        }
    }

    function selectItemWithVLNV(vendor, library, name, version) {
        // Not used for file tree (no VLNV); kept for API compatibility.
        return true
    }

    function getFileIconSource(fileName) {
        if (!fileName || typeof fileName !== "string")
            return "qrc:/icon/Resource/filetype/default.svg"
        var name = fileName.toLowerCase()
        if (name.endsWith(".xml")) return "qrc:/icon/Resource/filetype/xml.svg"
        if (name.endsWith(".c")) return "qrc:/icon/Resource/filetype/c.svg"
        if (name.endsWith(".h")) return "qrc:/icon/Resource/filetype/h.svg"
        if (name.endsWith(".cpp")) return "qrc:/icon/Resource/filetype/cpp.svg"
        if (name.endsWith(".hpp")) return "qrc:/icon/Resource/filetype/hpp.svg"
        if (name === "makefile") return "qrc:/icon/Resource/filetype/makefile.svg"
        if (name.endsWith(".vh")) return "qrc:/icon/Resource/filetype/vh.svg"
        if (name.endsWith(".v")) return "qrc:/icon/Resource/filetype/v.svg"
        return "qrc:/icon/Resource/filetype/default.svg"
    }

    
    // Context menu for file tree (file/folder nodes)
    Menu {
        id: contextMenu

        property var indexData: null

        MenuItem {
            text: qsTr("Open")
            onTriggered: {
                if (contextMenu.indexData) {
                    root.signalOpenXMLRequested(
                        contextMenu.indexData.row,
                        contextMenu.indexData.column,
                        contextMenu.indexData.index
                    )
                }
            }
        }
        MenuItem {
            text: qsTr("Open Containing Folder")
            onTriggered: {
                if (contextMenu.indexData) {
                    root.signalOpenContainingFolderRequested(
                        contextMenu.indexData.row,
                        contextMenu.indexData.column,
                        contextMenu.indexData.index
                    )
                }
            }
        }

        // Added: 16.10.2026 — Separator then Copy to Clipboard on leaf nodes only.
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

        Menu {
            title: qsTr("Copy to Clipboard")

            MenuItem {
                text: qsTr("Full Path")
                onTriggered: {
                    if (contextMenu.indexData) {
                        root.signalCopyPathToClipboardRequested(
                            contextMenu.indexData.row,
                            contextMenu.indexData.column,
                            contextMenu.indexData.index,
                            "fullPath"
                        )
                    }
                }
            }
            MenuItem {
                text: qsTr("File Name")
                onTriggered: {
                    if (contextMenu.indexData) {
                        root.signalCopyPathToClipboardRequested(
                            contextMenu.indexData.row,
                            contextMenu.indexData.column,
                            contextMenu.indexData.index,
                            "fileName"
                        )
                    }
                }
            }
            MenuItem {
                text: qsTr("Relative Path")
                onTriggered: {
                    if (contextMenu.indexData) {
                        root.signalCopyPathToClipboardRequested(
                            contextMenu.indexData.row,
                            contextMenu.indexData.column,
                            contextMenu.indexData.index,
                            "relativePath"
                        )
                    }
                }
            }
            MenuItem {
                text: qsTr("Folder Path")
                onTriggered: {
                    if (contextMenu.indexData) {
                        root.signalCopyPathToClipboardRequested(
                            contextMenu.indexData.row,
                            contextMenu.indexData.column,
                            contextMenu.indexData.index,
                            "folderPath"
                        )
                    }
                }
            }
        }
    }
    
    Menu {
        id: contextMenuTree

        property var indexData: null

        MenuItem {
            text: qsTr("Open Containing Folder")

            onTriggered: {
                if (contextMenuTree.indexData) {
                    root.signalOpenFolderRequested(
                        contextMenuTree.indexData.row,
                        contextMenuTree.indexData.column,
                        contextMenuTree.indexData.index
                    )
                }
            }
        }
    }

    function popupMenuRightClick(row, column) {
        let index = treeView.index(row, column)
        treeView.applyCurrentIndex(index)

        contextMenu.indexData = {
            row: row,
            column: column,
            index: index
        }
        contextMenu.popup()
    }

    function popupTreeMenuRightClick(row, column) {
        let index = treeView.index(row, column)

        treeView.applyCurrentIndex(index)

        contextMenuTree.indexData = {
            row: row,
            column: column,
            index: index
        }

        contextMenuTree.popup()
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
            width: implicitWidth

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

            // Leaf icon+label: click opens the text editor. A move past 10 px drags the file.
            // MouseArea, not TapHandler: a drag MouseArea would swallow onDoubleTapped.
            MouseArea {
                id: dragMouseArea
                anchors.fill: parent
                enabled: !hasChildren || !isTreeNode
                acceptedButtons: Qt.LeftButton
                z: 1

                property point dragStartPos
                property bool dragActive: false

                onPressed: function(mouse) {
                    dragStartPos = Qt.point(mouse.x, mouse.y)
                    dragActive = false
                }

                onPositionChanged: function(mouse) {
                    if (pressed && !dragActive) {
                        var dragDistance = Math.abs(mouse.x - dragStartPos.x) + Math.abs(mouse.y - dragStartPos.y)
                        if (dragDistance > 10) {
                            dragActive = true
                            let index = treeView.index(row, column)
                            root.signalDragStarted(row, column, index)
                            dragMouseArea.enabled = false
                            Qt.callLater(function() {
                                dragActive = false
                                dragMouseArea.enabled = Qt.binding(function() { return !hasChildren || !isTreeNode })
                            })
                        }
                    }
                }

                onReleased: function(mouse) {
                    if (dragActive)
                        return
                    let index = treeView.index(row, column)
                    treeView.applyCurrentIndex(index)
                    root.signalLeafItemClicked(row, column, index)
                }

                onDoubleClicked: function(mouse) {
                    let index = treeView.index(row, column)
                    treeView.applyCurrentIndex(index)
                    root.signalLeafItemClicked(row, column, index)
                }
            }

            Row {
                id: rowLayout
                anchors.verticalCenter: parent.verticalCenter
                spacing: 5

                // Icon: folder for directories, file for leaves (QFileSystemModel)
                Image {
                    id: itemIcon
                    anchors.verticalCenter: parent.verticalCenter
                    width: 16
                    height: 16
                    source: (isTreeNode && hasChildren)
                            ? "qrc:/icon/Resource/filetype/folder.svg"
                            : treeView.getFileIconSource(typeof model.fileName !== "undefined" ? model.fileName : model.display)
                    visible: true
                    fillMode: Image.PreserveAspectFit

                    TapHandler {
                        //enabled: !hasChildren || !isTreeNode
                        acceptedButtons: Qt.RightButton
                        onSingleTapped: {
                            if (!hasChildren || !isTreeNode) {
                                popupMenuRightClick(row, column)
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
                    text: (typeof model.fileName !== "undefined") ? model.fileName : model.display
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
                                popupMenuRightClick(row, column)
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
