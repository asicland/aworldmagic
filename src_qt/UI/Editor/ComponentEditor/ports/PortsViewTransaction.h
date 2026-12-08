//-----------------------------------------------------------------------------
// File: PortsViewTransaction.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: AWorldMagic
// Date: 03.09.2026
//
// Description:
// Ports table view for the Transactional ports tab.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>
#include <UI/Editor/ComponentEditor/ports/PortsView.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! Ports table view for the Component Editor Transactional ports tab.
    //-----------------------------------------------------------------------------
    class PortsViewTransaction : public PortsView
    {
        Q_OBJECT

    public:

        /*!
         *  Construct a Transactional ports table view.
         *  Added: 03.09.2026
         *
         *  Passes TransactionalPortColumns::NAME to PortsView so callers do not pick the name column.
         *
         *      @param [in] busInterface    Interface for accessing bus interfaces.
         *      @param [in] parent          The parent widget.
         */
        PortsViewTransaction(AL_KactusAPI::BusInterfaceInterface* busInterface, QWidget* parent);

        /*!
         *  The destructor.
         *  Added: 03.09.2026
         */
        virtual ~PortsViewTransaction() = default;

    protected:

        /*!
         *  Import transactional ports from a loaded Excel document (all TransactionalPortColumns).
         *  Added: 03.09.2026
         */
        void ImportModelFromExcel(QXlsx::Document& xlsx,
            MetroProgressController* progress = nullptr) override;

        /*!
         *  Export transactional ports into an Excel document (all TransactionalPortColumns).
         *  Added: 03.09.2026
         *  Changed: 03.09.2026 — Optional export progress forwarded to PortsView helper.
         */
        void ExportModelToExcel(QXlsx::Document& xlsx,
            MetroProgressController* progress = nullptr) override;

        /*!
         *  Import transactional ports from a CSV stream (same columns as Excel export).
         *  Added: 03.09.2026
         */
        void ImportModelFromCsv(QTextStream& stream,
            MetroProgressController* progress = nullptr) override;

        /*!
         *  Export transactional ports into a CSV stream (same columns as Excel export).
         *  Added: 03.09.2026
         *  Changed: 03.09.2026 — Optional export progress forwarded to PortsView helper.
         */
        void ExportModelToCsv(QTextStream& stream,
            MetroProgressController* progress = nullptr) override;

    private:

        PortsViewTransaction(const PortsViewTransaction& other) = delete;
        PortsViewTransaction& operator=(const PortsViewTransaction& other) = delete;
    };

}; // end of 'namespace AL_UI'
