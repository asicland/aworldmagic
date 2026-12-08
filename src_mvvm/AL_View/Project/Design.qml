import QtQuick
import QtQuick.Controls
import AL_Model 1.0

Column {

    id: root

    anchors.fill: parent
    anchors.margins: 10
    spacing: 10

    property string projectName: ""

    signal signalLeafItemClicked(int row, int column, var modelData)
    // Leaf drag payload is the tree index. Added: 22.10.2026
    signal signalDragStarted(int row, int column, var modelData)
    signal signalOpenComponentRequested(int row, int column, var modelData)
    signal signalOpenHwDesignRequested(int row, int column, var modelData)
    signal signalOpenHwDesignExRequested(int row, int column, var modelData) // NOTE : Dev Feature
    // xmlKind: 0 component .xml, 1 .design.xml, 2 .designcfg.xml.
    // openExternally false uses the internal editor; true uses the OS default app.
    signal signalOpenDesignXmlRequested(int row, int column, var modelData, int xmlKind, bool openExternally)
    signal signalOpenContainingFolderRequested(int row, int column, var modelData)
    signal signalOpenFolderRequested(int row, int column, var modelData)
    signal signalNewDesignRequested(int row, int column, var modelData)
    signal signalGenerateVerilogRequested(int row, int column, var modelData)
    // openExternally false uses the internal editor; true uses the OS default app.
    signal signalOpenVerilogRequested(int row, int column, var modelData, bool openExternally)
    signal signalCopyToDesignRequested(int row, int column, var modelData)
    signal signalDeleteThisDesignRequested(int row, int column, var modelData)
    signal signalExportComponentToExcel(int row, int column, var modelData)
    signal signalImportComponentFromExcel(int row, int column, var modelData)
    // kind: vlnv, name, xmlPath, folderPath. Added: 19.10.2026
    signal signalCopyLeafToClipboardRequested(int row, int column, var modelData, string kind)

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
        text: root.projectName
        font.pixelSize: 14
        font.bold: true
        width: parent.width
    }

    DesignTree {
        id: designTree
        width: parent.width
        height: parent.height - prjTitle.height - parent.spacing
    }

}

