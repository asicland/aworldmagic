#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: PortsViewTransaction.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: AWorldMagic
// Date: 03.09.2026
//
// Description:
// Ports table view for the Transactional ports tab.
//-----------------------------------------------------------------------------

#include "PortsViewTransaction.h"

#include <UI/Editor/ComponentEditor/ports/TransactionalPortColumns.h>

namespace AL_UI
{

    //-----
    // Function: PortsViewTransaction::PortsViewTransaction()
    // Date: 03.09.2026
    // Constructs the Transactional ports table view with the Transactional name column.
    //-----
    PortsViewTransaction::PortsViewTransaction(AL_KactusAPI::BusInterfaceInterface* busInterface, QWidget* parent):
        PortsView(TransactionalPortColumns::NAME, busInterface, parent)
    {
    }

    //-----
    // Function: PortsViewTransaction::ExportModelToExcel()
    // Date: 03.09.2026
    // Transactional Excel export via PortsView helper; expression columns use DisplayRole.
    // Changed: 03.09.2026 — Forward optional export progress.
    //-----
    void PortsViewTransaction::ExportModelToExcel(QXlsx::Document& xlsx,
        MetroProgressController* progress)
    {
        ExportPortsModelToExcel(xlsx, QList<int>{
            TransactionalPortColumns::WIDTH,
            TransactionalPortColumns::ARRAY_LEFT,
            TransactionalPortColumns::ARRAY_RIGHT}, progress);
    }

    //-----
    // Function: PortsViewTransaction::ImportModelFromExcel()
    // Date: 03.09.2026
    // Transactional Excel import via PortsView helper (skip ROW_NUMBER, ad-hoc CheckStateRole).
    //-----
    void PortsViewTransaction::ImportModelFromExcel(QXlsx::Document& xlsx,
        MetroProgressController* progress)
    {
        ImportPortsModelFromExcel(xlsx, progress, TransactionalPortColumns::COLUMN_COUNT,
            TransactionalPortColumns::ROW_NUMBER, TransactionalPortColumns::ADHOC_VISIBILITY);
    }

    //-----
    // Function: PortsViewTransaction::ExportModelToCsv()
    // Date: 03.09.2026
    // Transactional CSV export matching Excel column layout.
    // Changed: 03.09.2026 — Forward optional export progress.
    //-----
    void PortsViewTransaction::ExportModelToCsv(QTextStream& stream, MetroProgressController* progress)
    {
        ExportPortsModelToCsv(stream, QList<int>{
            TransactionalPortColumns::WIDTH,
            TransactionalPortColumns::ARRAY_LEFT,
            TransactionalPortColumns::ARRAY_RIGHT}, progress);
    }

    //-----
    // Function: PortsViewTransaction::ImportModelFromCsv()
    // Date: 03.09.2026
    // Transactional CSV import via PortsView helper (skip ROW_NUMBER, ad-hoc CheckStateRole).
    //-----
    void PortsViewTransaction::ImportModelFromCsv(QTextStream& stream, MetroProgressController* progress)
    {
        ImportPortsModelFromCsv(stream, progress, TransactionalPortColumns::COLUMN_COUNT,
            TransactionalPortColumns::ROW_NUMBER, TransactionalPortColumns::ADHOC_VISIBILITY);
    }

}; // end of 'namespace AL_UI'
