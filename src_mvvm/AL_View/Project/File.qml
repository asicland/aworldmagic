import QtQuick
import QtQuick.Controls
import AL_Model 1.0

Column {

    id: root

    anchors.fill: parent
    anchors.margins: 10
    spacing: 10

    property string projectPath: ""

    signal signalLeafItemClicked(int row, int column, var modelData)
    // Leaf drag payload is the tree index. FileSet Files accepts it as text/uri-list.
    signal signalDragStarted(int row, int column, var modelData)
    signal signalOpenComponentRequested(int row, int column, var modelData)
    signal signalOpenHwDesignRequested(int row, int column, var modelData)
    signal signalOpenHwDesignExRequested(int row, int column, var modelData) // NOTE : Dev Feature
    signal signalOpenXMLRequested(int row, int column, var modelData)
    signal signalOpenContainingFolderRequested(int row, int column, var modelData)
    signal signalOpenFolderRequested(int row, int column, var modelData)
    // kind: fullPath, fileName, relativePath, folderPath. Added: 16.10.2026
    signal signalCopyPathToClipboardRequested(int row, int column, var modelData, string kind)
    
    signal signalSimulationBuildAndRunAllTestCase(int row, int column, var modelData)
    signal signalSimulationTestCaseBuildAll(int row, int column, var modelData)
    signal signalSimulationTestCaseBuildSelectDlg(int row, int column, var modelData)
    signal signalSimulationMakeTestBench(int row, int column, var modelData)
    signal signalSimulationTestCaseRegressionSelectDlg(int row, int column, var modelData)
    // signal signalSimulationTestCaseRegressionAll(int row, int column, var modelData)
    signal signalSimulationSyncRemoteProject(int row, int column, var modelData)
    

    // Header Label
    Label {
        id: prjTitle
        text: root.projectPath
        font.pixelSize: 14
        font.bold: true
        width: parent.width
        wrapMode: Text.WrapAnywhere
    }

    function revealTestCasePath(pathSegments) {
        fileTree.revealPathSegments(pathSegments)
    }

    FileTree {
        id: fileTree
        width: parent.width
        height: parent.height - prjTitle.height - parent.spacing
    }

}
