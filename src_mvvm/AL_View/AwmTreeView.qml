import QtQuick
import QtQuick.Controls

TreeView {
    id: treeView
    clip: true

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

    function treeViewRowFromCurrentIndex() {
        const idx = selectionModel.currentIndex
        if (!idx || !idx.valid)
            return -1
        return idx.row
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
    
    // Signal emitted when a leaf item (no children) is clicked
    signal leafItemClicked(int row, int column, var modelData)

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

        Label {
            id: label
            x: padding + (isTreeNode ? (depth + 1) * indentation : 0)
            anchors.verticalCenter: parent.verticalCenter
            width: parent.width - padding - x
            clip: true
            text: model.display


            // Handle clicks on items without children
            TapHandler {
                // Only handle clicks if the item has no children
                enabled: !hasChildren || !isTreeNode
                onSingleTapped: {
                    // Only emit signal if item has no children
                    if (!hasChildren || !isTreeNode) {
                        let index = treeView.index(row, column)
                        treeView.applyCurrentIndex(index)
                        // Emit signal with row, column, and model data
                        treeView.leafItemClicked(row, column, index)
                    }
                }
            }

        }

        

    } // end of 'delegate: Item'

} // end of 'TreeView'
