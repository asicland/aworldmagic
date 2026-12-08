#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: PortsViewWire.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: AWorldMagic
// Date: 03.09.2026
//
// Description:
// Ports table view for the Wire ports tab.
//-----------------------------------------------------------------------------

#include "PortsViewWire.h"

#include <UI/Editor/ComponentEditor/ports/WirePortColumns.h>

namespace AL_UI
{

    //-----
    // Function: PortsViewWire::PortsViewWire()
    // Date: 03.09.2026
    // Constructs the Wire ports table view with the Wire name column.
    //-----
    PortsViewWire::PortsViewWire(AL_KactusAPI::BusInterfaceInterface* busInterface, QWidget* parent):
        PortsView(WirePortColumns::NAME, busInterface, parent)
    {
    }

    //-----
    // Function: PortsViewWire::ExportModelToExcel()
    // Date: 03.09.2026
    // Wire Excel export via PortsView helper; expression columns use DisplayRole.
    // Changed: 03.09.2026 — Forward optional export progress.
    //-----
    void PortsViewWire::ExportModelToExcel(QXlsx::Document& xlsx, MetroProgressController* progress)
    {
        ExportPortsModelToExcel(xlsx, QList<int>{
            WirePortColumns::LEFT_BOUND,
            WirePortColumns::RIGHT_BOUND,
            WirePortColumns::DEFAULT_VALUE,
            WirePortColumns::ARRAY_LEFT,
            WirePortColumns::ARRAY_RIGHT,
            WirePortColumns::WIDTH}, progress);
    }

    //-----
    // Function: PortsViewWire::ImportModelFromExcel()
    // Date: 03.09.2026
    // Wire Excel import via PortsView helper (skip ROW_NUMBER, ad-hoc CheckStateRole).
    //-----
    void PortsViewWire::ImportModelFromExcel(QXlsx::Document& xlsx, MetroProgressController* progress)
    {
        ImportPortsModelFromExcel(xlsx, progress, WirePortColumns::COLUMN_COUNT,
            WirePortColumns::ROW_NUMBER, WirePortColumns::ADHOC_VISIBILITY);
    }

    //-----
    // Function: PortsViewWire::ExportModelToCsv()
    // Date: 03.09.2026
    // Wire CSV export matching Excel column layout.
    // Changed: 03.09.2026 — Forward optional export progress.
    //-----
    void PortsViewWire::ExportModelToCsv(QTextStream& stream, MetroProgressController* progress)
    {
        ExportPortsModelToCsv(stream, QList<int>{
            WirePortColumns::LEFT_BOUND,
            WirePortColumns::RIGHT_BOUND,
            WirePortColumns::DEFAULT_VALUE,
            WirePortColumns::ARRAY_LEFT,
            WirePortColumns::ARRAY_RIGHT,
            WirePortColumns::WIDTH}, progress);
    }

    //-----
    // Function: PortsViewWire::ImportModelFromCsv()
    // Date: 03.09.2026
    // Wire CSV import via PortsView helper (skip ROW_NUMBER, ad-hoc CheckStateRole).
    //-----
    void PortsViewWire::ImportModelFromCsv(QTextStream& stream, MetroProgressController* progress)
    {
        ImportPortsModelFromCsv(stream, progress, WirePortColumns::COLUMN_COUNT,
            WirePortColumns::ROW_NUMBER, WirePortColumns::ADHOC_VISIBILITY);
    }

}; // end of 'namespace AL_UI'
