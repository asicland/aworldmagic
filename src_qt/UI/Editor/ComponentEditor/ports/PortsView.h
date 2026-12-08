//-----------------------------------------------------------------------------
// File: PortsView.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 2.12.2013
//
// Description:
// View for port editor.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>
#include <UI/Views/EditableTableView/EditableTableView.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // View for port editor.
    //-----------------------------------------------------------------------------
    class PortsView : public AL_UI_BASE::EditableTableView
    {
        Q_OBJECT
    public:

	    //! The destructor.
	    virtual ~PortsView();

    signals:

        //! Emitted when new bus interface is selected from the context menu and a new bus definition must be created.
        void createBus(QStringList const& portNames);

        //! Emitted when new bus interface is selected from the context menu.
        void createExistingBus(QStringList const& portNames);

        /*!
         *  Change the vendor extensions of the vendor extensions editor.
         *
         *      @param [in] itemIndex   Index of the selected port.
         */
        void changeExtensionsEditorItem(QModelIndex const& itemIndex);

        /*!
         *  Create ports from the signals of the selected abstraction definition.
         *
         *      @param [in] busName             Name of the bus interface containing the abstraction definition.
         *      @param [in] abstractionVLNV     VLNV string of the selected abstraction definition.
         */
        void createPortsFromAbstraction(std::string const& busName, QString const& abstractionVLNV);

    private slots:

        //! Handler for new bus definition and interface creation.     
        virtual void onCreateNewBus();

        //! Handler for new bus interface creation.
        virtual void onCreateExistingBus();

        /*!
         *  Handle the creation of ports from the selected bus interface.
         */
        void onCreatePortsFromBus();

        /*!
         *  Handle the creation of ports from the selected abstraction definition.
         */
        void onCreatePortsFromAbstraction();

        virtual void slotCopyAndPasteTheseItemsAction();
        virtual void slotImportFromRtlAction();

    protected:

        // Changed: 03.09.2026 — Moved from public so callers must use PortsViewWire or
        // PortsViewTransaction instead of new PortsView.
        /*!
         *  The constructor.
         *
         *      @param [in] nameColumn      Name column index of.
         *      @param [in] busInterface    Interface for accessing bus interfaces.
         *      @param [in] parent          The parent widget.
         */
        PortsView(int const& nameColumn, AL_KactusAPI::BusInterfaceInterface* busInterface, QWidget *parent);

        //! Handler for context menu events.
        virtual void contextMenuEvent(QContextMenuEvent* event) override final;

        /*!
         *  Handler for mouse press events.
         */
        virtual void mousePressEvent(QMouseEvent* event) override final;

        /*!
         *  Handler for index change events.
         *
         *      @param [in] current     The current index.
         *      @param [in] previous    The previous index.
         */
        virtual void currentChanged(const QModelIndex &current, const QModelIndex &previous);

        /*!
         *  Name column for Progress subtitles (not the row-number column).
         *  Added: 03.09.2026
         */
        int ProgressItemNameColumn() const override;

        /*!
         *  Write every view-model column into an Excel document.
         *  Added: 03.09.2026
         *  Changed: 03.09.2026 — Optional progress; report determinate % per data row.
         *
         *  @param [in,out] xlsx Document to populate before saveAs.
         *  @param [in] displayRoleColumns Model columns exported with DisplayRole (expressions).
         *  @param [in] progress Optional export progress controller (may be nullptr).
         */
        void ExportPortsModelToExcel(QXlsx::Document& xlsx, QList<int> const& displayRoleColumns,
            MetroProgressController* progress = nullptr);

        /*!
         *  Read every Excel column into the source ports model (clear-and-replace).
         *  Added: 03.09.2026
         *
         *  @param [in,out] xlsx Loaded document (row 1 header, data from row 2).
         *  @param [in] progress Optional import progress controller (may be nullptr).
         *  @param [in] expectedColumnCount Wire or Transactional COLUMN_COUNT.
         *  @param [in] rowNumberColumn Index skipped on setData (computed row number).
         *  @param [in] adHocColumn Index written with CheckStateRole.
         */
        void ImportPortsModelFromExcel(QXlsx::Document& xlsx, MetroProgressController* progress,
            int expectedColumnCount, int rowNumberColumn, int adHocColumn);

        /*!
         *  Write every view-model column as ';' CSV matching Excel layout.
         *  Added: 03.09.2026
         *  Changed: 03.09.2026 — Optional progress; report determinate % per data row.
         *
         *  @param [in,out] stream Open text stream for writing.
         *  @param [in] displayRoleColumns Model columns exported with DisplayRole (expressions).
         *  @param [in] progress Optional export progress controller (may be nullptr).
         */
        void ExportPortsModelToCsv(QTextStream& stream, QList<int> const& displayRoleColumns,
            MetroProgressController* progress = nullptr);

        /*!
         *  Read ';' CSV into the source ports model (clear-and-replace).
         *  Added: 03.09.2026
         *
         *  @param [in,out] stream Open CSV text stream (header + data).
         *  @param [in] progress Optional import progress controller (may be nullptr).
         *  @param [in] expectedColumnCount Wire or Transactional COLUMN_COUNT.
         *  @param [in] rowNumberColumn Index skipped on setData (computed row number).
         *  @param [in] adHocColumn Index written with CheckStateRole.
         */
        void ImportPortsModelFromCsv(QTextStream& stream, MetroProgressController* progress,
            int expectedColumnCount, int rowNumberColumn, int adHocColumn);

    private:

        /*!
         *  Clear existing rows then addItem + setData for each imported port row.
         *  Added: 03.09.2026
         *  Changed: 14.09.2026 — Batch mode matches BusIf Import (updates off, one EndImportBatch).
         */
        void ApplyImportedPortRows(QList<QStringList> const& rowsToBeAdded,
            QAbstractTableModel* targetModel, MetroProgressController* progress,
            int columnCount, int rowNumberColumn, int adHocColumn);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! Action for creating a new bus definition and interface.
        QAction createBus_;

        //! Action for creating a new bus interface.
        QAction createExistingBus_;

        //! Name column index.
        int nameColumn_;

        //! Interface for accessing bus interfaces.
        AL_KactusAPI::BusInterfaceInterface* busInterface_;
    };

}; // end of 'namespace AL_UI'


