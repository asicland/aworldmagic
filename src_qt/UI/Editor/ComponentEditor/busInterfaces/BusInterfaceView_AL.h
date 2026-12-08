#pragma once

#include <UI/BuildOptionsH.h>
#include <UI/Views/EditableTableView/EditableTableView.h>

namespace QXlsx
{
    class Document;
}

namespace AL_UI
{

	class BusInterfaceView_AL : public AL_UI_BASE::EditableTableView
	{
		Q_OBJECT

	public:
		BusInterfaceView_AL(QWidget* parent);

	protected:

		//! Handler for context menu events.
		virtual void contextMenuEvent(QContextMenuEvent* event) override final;

        /*!
         *  Import bus interfaces from a loaded Excel document (5 summary columns).
         *  Added: 03.09.2026
         *  Changed: 10.09.2026 — Also apply Port_maps_<BusName> sheets when present.
         *  Changed: 14.09.2026 — Accept lastColumn >= 5; read optional column 6 System group.
         *
         *  @param [in,out] xlsx Loaded QXlsx document (row 1 header, data from row 2).
         *  @param [in] progress Optional import progress controller (may be nullptr).
         */
        void ImportModelFromExcel(QXlsx::Document& xlsx,
            MetroProgressController* progress = nullptr) override;

        /*!
         *  Export bus interfaces into an Excel document.
         *  Added: 03.09.2026
         *  Changed: 14.09.2026 — Write column 6 System group (not a table column).
         *
         *  @param [in,out] xlsx Document to populate before saveAs.
         *  @param [in] progress Optional export progress controller (may be nullptr).
         */
        void ExportModelToExcel(QXlsx::Document& xlsx,
            MetroProgressController* progress = nullptr) override;

        /*!
         *  Import bus interfaces from a CSV stream (same 5 columns as Excel).
         *  Added: 03.09.2026
         *
         *  @param [in,out] stream Open CSV text stream (header + data).
         *  @param [in] progress Optional import progress controller (may be nullptr).
         */
        void ImportModelFromCsv(QTextStream& stream,
            MetroProgressController* progress = nullptr) override;

        /*!
         *  Export bus interfaces into a CSV stream.
         *  Added: 03.09.2026
         *
         *  @param [in,out] stream Open text stream for writing.
         *  @param [in] progress Optional export progress controller (may be nullptr).
         */
        void ExportModelToCsv(QTextStream& stream,
            MetroProgressController* progress = nullptr) override;

	protected slots:
		void slotCopyAndPasteTheseItemsAction() override final;

    private:

        /*!
         *  Clear existing rows then addItem + setData for each imported bus-interface row.
         *  Added: 03.09.2026
         *  Changed: 14.09.2026 — Apply optional Excel column 6 System group after setData.
         */
        void ApplyImportedBusInterfaceRows(QList<QStringList> const& rowsToBeAdded,
            QAbstractTableModel* targetModel, MetroProgressController* progress);

        /*!
         * After Bus_interfaces rows, load Port_maps_<Bus> sheets when present.
         * Added: 10.09.2026
         */
        void ImportPortMapsForImportedBuses(QXlsx::Document& xlsx, MetroProgressController* progress);
	};

}
