#include <UI/BuildOptions.h>
#include <AL_Theme/Widgets/Dialogs/MetroMessageDialog.h>
#include <AL_Signal2/AwmSignal2.h>

//-----------------------------------------------------------------------------
// File: BusInterfaceView_AL.cpp
//-----------------------------------------------------------------------------
// Description:
// View for the Component Editor bus interfaces summary table.
//-----------------------------------------------------------------------------

#include "BusInterfaceView_AL.h"
#include "BusInterfaceColumns.h"
#include "BusInterfacesModel.h"

#include <AL_Behavior/IPXact/ComponentExcelExporter.h>
#include <KactusAPI/BusInterfaceInterface.h>

#include "xlsxdocument.h"
#include "xlsxformat.h"

namespace
{
    //! Metro light header cell format for Bus interfaces Excel export. Added: 03.09.2026
    QXlsx::Format createBusInterfaceExcelHeaderFormat()
    {
        QXlsx::Format headerFormat;
        headerFormat.setFontBold(true);
        headerFormat.setFontSize(10);
        headerFormat.setFillPattern(QXlsx::Format::PatternSolid);
        headerFormat.setPatternBackgroundColor(QColor(240, 240, 240));
        headerFormat.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
        headerFormat.setVerticalAlignment(QXlsx::Format::AlignVCenter);
        headerFormat.setTextWrap(true);
        headerFormat.setBorderStyle(QXlsx::Format::BorderThin);
        return headerFormat;
    }

    //! Resolves the source table model when the view uses a sort/filter proxy. Added: 03.09.2026
    QAbstractTableModel* resolveBusInterfaceSourceTableModel(QAbstractItemModel* viewModel)
    {
        QAbstractTableModel* targetModel = nullptr;
        QSortFilterProxyModel* proxyModel = qobject_cast<QSortFilterProxyModel*>(viewModel);

        if (proxyModel)
        {
            targetModel = qobject_cast<QAbstractTableModel*>(proxyModel->sourceModel());
        }
        else
        {
            targetModel = qobject_cast<QAbstractTableModel*>(viewModel);
        }

        return targetModel;
    }

    //! Description uses EditRole so the truncated DisplayRole "..." is not exported. Added: 03.09.2026
    QString readBusInterfaceExportCellText(QAbstractItemModel* itemModel, int row, int column)
    {
        QModelIndex index = itemModel->index(row, column, QModelIndex());

        if (column == AL_UI::BusInterfaceColumns::DESCRIPTION)
        {
            return index.data(Qt::EditRole).toString();
        }

        return index.data(Qt::DisplayRole).toString();
    }

    //! Returns true when every cell in the row is empty after trim. Added: 03.09.2026
    bool isBusInterfaceImportRowEmpty(QStringList const& row)
    {
        for (QString const& cell : row)
        {
            if (!cell.trimmed().isEmpty())
            {
                return false;
            }
        }

        return true;
    }

    //! Strips surrounding quotes from a CSV field if present. Added: 03.09.2026
    QString stripBusInterfaceCsvQuotedField(QString item)
    {
        if (item.startsWith(QLatin1Char('"')) && item.endsWith(QLatin1Char('"')))
        {
            item = item.mid(1, item.length() - 2);
        }

        return item;
    }

    //! Writes one CSV cell with optional multiline quoting and separator. Added: 03.09.2026
    void writeBusInterfaceCsvCell(QTextStream& stream, QString const& data, bool isLastColumn)
    {
        const bool multiline = data.contains(QStringLiteral("\n"));

        if (isLastColumn)
        {
            if (multiline)
            {
                stream << "\"" << data << "\"";
            }
            else
            {
                stream << data;
            }
        }
        else
        {
            if (multiline)
            {
                stream << "\"" << data << "\"" << ";";
            }
            else
            {
                stream << data << ";";
            }
        }
    }

    //! 1-based Excel column for System group (summary table stays 5 columns). Added: 14.09.2026
    constexpr int kBusInterfaceExcelSystemGroupColumn = 6;

    //! Applies summary-table column widths. Added: 03.09.2026
    // Changed: 14.09.2026 — Also size the optional System group column (Excel col 6).
    void applyBusInterfaceExcelColumnWidths(QXlsx::Document& xlsx)
    {
        xlsx.setColumnWidth(AL_UI::BusInterfaceColumns::NAME + 1, 24.0);
        xlsx.setColumnWidth(AL_UI::BusInterfaceColumns::BUSDEF + 1, 36.0);
        xlsx.setColumnWidth(AL_UI::BusInterfaceColumns::ABSDEF + 1, 36.0);
        xlsx.setColumnWidth(AL_UI::BusInterfaceColumns::INTERFACE_MODE + 1, 18.0);
        xlsx.setColumnWidth(AL_UI::BusInterfaceColumns::DESCRIPTION + 1, 40.0);
        xlsx.setColumnWidth(kBusInterfaceExcelSystemGroupColumn, 18.0);
    }

    /*!
     * Apply Excel/CSV column 6 System group after setMode (which stamps "default").
     * Added: 14.09.2026
     */
    void applyBusInterfaceImportedSystemGroup(
        AL_KactusAPI::BusInterfaceInterface* busApi,
        QStringList const& row)
    {
        if (!busApi || row.size() < kBusInterfaceExcelSystemGroupColumn)
        {
            return;
        }

        QString const systemGroup = row.at(kBusInterfaceExcelSystemGroupColumn - 1).trimmed();
        if (systemGroup.isEmpty())
        {
            return;
        }

        std::string const busName = row.at(AL_UI::BusInterfaceColumns::NAME).toStdString();
        General::InterfaceMode const mode = busApi->getMode(busName);
        if (mode == General::SYSTEM || mode == General::MIRROREDSYSTEM)
        {
            busApi->setSystemGroup(busName, systemGroup.toStdString());
        }
    }
}

namespace AL_UI
{

	BusInterfaceView_AL::BusInterfaceView_AL(QWidget* parent) :
        AL_UI_BASE::EditableTableView(parent)
	{
        // Set selection color using stylesheet
        this->setStyleSheet(
            "QTableView::item:selected {"
            "    background-color: #A4C6FF;"  // Selection background color  #6496FF
            "    color: white;"                // Selection text color
            "}"
            "QTableView::item:selected:active {"
            "    background-color: #4A7FE8;"  // Active selection background
            "    color: white;"
            "}"
        );
	}

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceView_AL::contextMenuEvent()
    //-----------------------------------------------------------------------------
    void BusInterfaceView_AL::contextMenuEvent(QContextMenuEvent* event)
    {
        pressedPoint_ = event->pos();

        QModelIndex index = indexAt(pressedPoint_);

        QMenu menu(this);

        if (index.isValid()) {
            menu.addAction(&_CopyAndPasteTheseItemsAction);
            menu.addSeparator();
        }

        this->addBasicActionsForContextMenu(menu, index);
        this->addElementCopyActionForContextMenu(menu, index);
        this->AddImportExportCsvActionsForContextMenu(menu);
        this->AddImportExportExcelActionsForContextMenu(menu);

        menu.exec(event->globalPos());

        event->accept();
    }

    void BusInterfaceView_AL::slotCopyAndPasteTheseItemsAction()
    {
        QStringList busNames;
        QModelIndexList indexes = selectedIndexes();

        for (const QModelIndex& index : indexes)
        {
            // Get the name from NAME_COLUMN (assuming that's where names are stored)
            QModelIndex nameIndex = index.sibling(index.row(), 0);
            if (nameIndex.isValid())
            {
                QString name = nameIndex.data(Qt::DisplayRole).toString();
                if (!name.isEmpty())
                {
                    busNames.append(name);
                }
            }
        }

        emit AwmSignal2::GetInst()->signalComponentEditorBusInterfacesModelCopyAndPasteTheseBuses(busNames);
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceView_AL::ExportModelToExcel()
    // Date: 03.09.2026
    // Writes NAME..DESCRIPTION; Description uses EditRole (full text).
    // Changed: 14.09.2026 — Also write column 6 System group so CompEditor export
    // matches bulk Export.xlsx and round-trips with Import.
    //-----------------------------------------------------------------------------
    void BusInterfaceView_AL::ExportModelToExcel(QXlsx::Document& xlsx, MetroProgressController* progress)
    {
        QAbstractItemModel* itemModel = model();
        if (!itemModel)
        {
            MetroMessageDialog::ShowError(this, tr("Error exporting file"),
                tr("Could not export Excel: invalid model"));
            return;
        }

        const int columnCount = itemModel->columnCount(QModelIndex());
        const int rowCount = itemModel->rowCount(QModelIndex());
        const QXlsx::Format headerFormat = createBusInterfaceExcelHeaderFormat();

        if (columnCount != BusInterfaceColumns::COLUMN_COUNT)
        {
            MetroMessageDialog::ShowError(this, tr("Error exporting file"),
                tr("Could not export Excel: invalid model"));
            return;
        }

        for (int column = 0; column < columnCount; ++column)
        {
            const QString header = itemModel->headerData(column, Qt::Horizontal, Qt::DisplayRole)
                .toString();
            xlsx.write(1, column + 1, header, headerFormat);
        }

        // Changed: 14.09.2026 — System group is not a table column; write it as Excel col 6.
        xlsx.write(1, kBusInterfaceExcelSystemGroupColumn, QStringLiteral("System group"), headerFormat);

        xlsx.setRowHeight(1, 36.0);

        QAbstractTableModel* sourceModel = resolveBusInterfaceSourceTableModel(itemModel);
        auto* busModel = qobject_cast<BusInterfacesModel*>(sourceModel);
        AL_KactusAPI::BusInterfaceInterface* busApi =
            busModel ? busModel->GetBusInterfaceApi() : nullptr;

        for (int row = 0; row < rowCount; ++row)
        {
            for (int column = 0; column < columnCount; ++column)
            {
                xlsx.write(row + 2, column + 1, readBusInterfaceExportCellText(itemModel, row, column));
            }

            // Changed: 14.09.2026 — Emit system/mirroredSystem group from the bus API.
            QString systemGroup;
            if (busApi)
            {
                std::string const busName =
                    readBusInterfaceExportCellText(itemModel, row, BusInterfaceColumns::NAME)
                        .toStdString();
                General::InterfaceMode const mode = busApi->getMode(busName);
                if (mode == General::SYSTEM || mode == General::MIRROREDSYSTEM)
                {
                    systemGroup = QString::fromStdString(busApi->getSystemGroup(busName));
                }
            }
            xlsx.write(row + 2, kBusInterfaceExcelSystemGroupColumn, systemGroup);

            ReportImportProgress(progress, row + 1, rowCount,
                QStringLiteral("Exporting"), ProgressItemName(itemModel, row));
        }

        applyBusInterfaceExcelColumnWidths(xlsx);
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceView_AL::ImportModelFromExcel()
    // Date: 03.09.2026
    // Reads 5 summary columns from row 2; clear-and-replace via addItem/setData.
    // Changed: 10.09.2026 — After Bus_interfaces fill, apply Port_maps_<BusName> sheets.
    // Changed: 10.09.2026 — Stop after a streak of empty rows (inflated sheet dimension).
    // Changed: 14.09.2026 — Accept lastColumn >= 5 (old 5-col files, bulk 6-col
    // System group, inflated used-range). Read up to column 6; apply group after setMode.
    //-----------------------------------------------------------------------------
    void BusInterfaceView_AL::ImportModelFromExcel(QXlsx::Document& xlsx, MetroProgressController* progress)
    {
        QAbstractTableModel* targetModel = resolveBusInterfaceSourceTableModel(model());
        if (!targetModel)
        {
            MetroMessageDialog::ShowError(this, tr("Error importing file"),
                tr("Could not import Excel: invalid model"));
            return;
        }

        const int columnCount = targetModel->columnCount(QModelIndex());
        if (columnCount != BusInterfaceColumns::COLUMN_COUNT)
        {
            MetroMessageDialog::ShowError(this, tr("Error importing file"),
                tr("Could not import Excel: invalid formatting"));
            return;
        }

        // Changed: 14.09.2026 — Require at least the 5 summary columns; extra used-range
        // columns (System group, QXlsx dimension) must not fail the import.
        int const excelLastColumn = xlsx.dimension().lastColumn();
        if (excelLastColumn < BusInterfaceColumns::COLUMN_COUNT)
        {
            MetroMessageDialog::ShowError(this, tr("Error importing file"),
                tr("Could not import Excel: invalid formatting"));
            return;
        }

        int const columnsToRead = qMin(excelLastColumn, kBusInterfaceExcelSystemGroupColumn);

        QList<QStringList> rowsToBeAdded;
        const int lastRow = xlsx.dimension().lastRow();
        // Changed: 10.09.2026 — QXlsx dimension can span empty used-range; bail early.
        constexpr int kMaxConsecutiveEmptyRows = 16;
        int consecutiveEmptyRows = 0;

        for (int row = 2; row <= lastRow; ++row)
        {
            QStringList items;
            items.reserve(columnsToRead);

            for (int column = 0; column < columnsToRead; ++column)
            {
                items.append(xlsx.read(row, column + 1).toString());
            }

            if (isBusInterfaceImportRowEmpty(items))
            {
                ++consecutiveEmptyRows;
                if (consecutiveEmptyRows >= kMaxConsecutiveEmptyRows)
                {
                    break;
                }
                continue;
            }

            consecutiveEmptyRows = 0;
            rowsToBeAdded.append(items);
        }

        ApplyImportedBusInterfaceRows(rowsToBeAdded, targetModel, progress);
        if (IsImportProgressCanceled(progress))
        {
            return;
        }
        // Changed: 10.09.2026 — Load Port_maps_<BusName> sheets for imported buses.
        ImportPortMapsForImportedBuses(xlsx, progress);
    }

    //-----
    // Function: BusInterfaceView_AL::ImportPortMapsForImportedBuses()
    // Date: 10.09.2026
    // For each bus in the model, apply Port_maps_<name> when the sheet exists.
    // Changed: 10.09.2026 — Use ReportImportProgress (MetroProgressController is incomplete here).
    //-----
    void BusInterfaceView_AL::ImportPortMapsForImportedBuses(QXlsx::Document& xlsx,
        MetroProgressController* progress)
    {
        QAbstractTableModel* targetModel = resolveBusInterfaceSourceTableModel(model());
        auto* busModel = qobject_cast<BusInterfacesModel*>(targetModel);
        if (!busModel || !busModel->GetBusInterfaceApi())
        {
            return;
        }

        AL_KactusAPI::BusInterfaceInterface* busApi = busModel->GetBusInterfaceApi();
        int const count = busApi->itemCount();
        for (int index = 0; index < count; ++index)
        {
            if (IsImportProgressCanceled(progress))
            {
                break;
            }

            std::string const busName = busApi->getIndexedItemName(index);
            QSharedPointer<AL_IPXACTModels::BusInterface> bus = busApi->getBusInterface(busName);
            if (!bus)
            {
                continue;
            }

            QString const displayName = QString::fromStdString(busName);
            if (!ReportImportProgress(progress, index + 1, count,
                QStringLiteral("Importing Port maps"), displayName))
            {
                break;
            }

            AL_Behavior::IPXact::ComponentExcelExporter::ImportPortMapsSheetForBus(
                xlsx,
                bus,
                [this, progress, displayName](int /*done*/, int /*total*/, QString const& status) {
                    QString const verb = status.isEmpty()
                        ? QStringLiteral("Importing Port maps")
                        : status;
                    ReportImportProgress(progress, 1, 1, verb, displayName);
                });
        }

        // Changed: 10.09.2026 — Mark editor dirty after Port map sheets mutate AbsTypes.
        emit busModel->contentChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceView_AL::ExportModelToCsv()
    // Date: 03.09.2026
    // Writes NAME..DESCRIPTION as ';' CSV matching Excel layout.
    //-----------------------------------------------------------------------------
    void BusInterfaceView_AL::ExportModelToCsv(QTextStream& stream, MetroProgressController* progress)
    {
        QAbstractItemModel* itemModel = model();
        if (!itemModel)
        {
            MetroMessageDialog::ShowError(this, tr("Error exporting file"),
                tr("Could not export CSV: invalid model"));
            return;
        }

        const int columnCount = itemModel->columnCount(QModelIndex());
        const int rowCount = itemModel->rowCount(QModelIndex());

        if (columnCount != BusInterfaceColumns::COLUMN_COUNT)
        {
            MetroMessageDialog::ShowError(this, tr("Error exporting file"),
                tr("Could not export CSV: invalid model"));
            return;
        }

        for (int column = 0; column < columnCount; ++column)
        {
            const QString header = itemModel->headerData(column, Qt::Horizontal, Qt::DisplayRole)
                .toString().simplified();
            writeBusInterfaceCsvCell(stream, header, column == columnCount - 1);
        }

    #if (QT_VERSION >= QT_VERSION_CHECK(5, 14, 0))
        stream << Qt::endl;
    #else
        stream << endl;
    #endif

        for (int row = 0; row < rowCount; ++row)
        {
            for (int column = 0; column < columnCount; ++column)
            {
                writeBusInterfaceCsvCell(stream,
                    readBusInterfaceExportCellText(itemModel, row, column),
                    column == columnCount - 1);
            }

    #if (QT_VERSION >= QT_VERSION_CHECK(5, 14, 0))
            stream << Qt::endl;
    #else
            stream << endl;
    #endif
            ReportImportProgress(progress, row + 1, rowCount,
                QStringLiteral("Exporting"), ProgressItemName(itemModel, row));
        }
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceView_AL::ImportModelFromCsv()
    // Date: 03.09.2026
    // Reads ';' CSV (skips header); same 5 columns as Excel export.
    //-----------------------------------------------------------------------------
    void BusInterfaceView_AL::ImportModelFromCsv(QTextStream& stream, MetroProgressController* progress)
    {
        QString headers = stream.readLine();
        Q_UNUSED(headers);

        QAbstractTableModel* targetModel = resolveBusInterfaceSourceTableModel(model());
        if (!targetModel)
        {
            MetroMessageDialog::ShowError(this, tr("Error importing file"),
                tr("Could not import CSV: invalid model"));
            return;
        }

        const int columnCount = targetModel->columnCount(QModelIndex());
        if (columnCount != BusInterfaceColumns::COLUMN_COUNT)
        {
            MetroMessageDialog::ShowError(this, tr("Error importing file"),
                tr("Could not import CSV: invalid formatting"));
            return;
        }

        QList<QStringList> rowsToBeAdded;

        while (!stream.atEnd())
        {
            QString line = stream.readLine();
            QStringList csvItems = line.split(QLatin1Char(';'));

            if (csvItems.size() != columnCount)
            {
                MetroMessageDialog::ShowError(this, tr("Error importing file"),
                    tr("Could not import CSV: invalid formatting"));
                return;
            }

            QStringList items;
            items.reserve(columnCount);

            for (int column = 0; column < columnCount; ++column)
            {
                items.append(stripBusInterfaceCsvQuotedField(csvItems.at(column)));
            }

            if (isBusInterfaceImportRowEmpty(items))
            {
                continue;
            }

            rowsToBeAdded.append(items);
        }

        ApplyImportedBusInterfaceRows(rowsToBeAdded, targetModel, progress);
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceView_AL::ApplyImportedBusInterfaceRows()
    // Date: 03.09.2026
    // Clear-and-replace with progress; all columns use EditRole setData.
    // Changed: 10.09.2026 — Batch mode: suppress per-row tree/contentChanged; disable view updates.
    // Changed: 14.09.2026 — After the 5 table columns, apply optional System group
    // (Excel col 6) via BusInterfaceInterface::setSystemGroup.
    //-----------------------------------------------------------------------------
    void BusInterfaceView_AL::ApplyImportedBusInterfaceRows(QList<QStringList> const& rowsToBeAdded,
        QAbstractTableModel* targetModel, MetroProgressController* progress)
    {
        int const clearTotal = CountSourceModelRows();
        int const importTotal = rowsToBeAdded.size();
        int const grandTotal = clearTotal + importTotal;
        if (grandTotal <= 0)
        {
            ReportImportProgress(progress, 1, 1);
            return;
        }

        auto* busModel = qobject_cast<BusInterfacesModel*>(targetModel);
        bool const updatesWereEnabled = updatesEnabled();
        setUpdatesEnabled(false);
        if (busModel)
        {
            busModel->SetImportBatchMode(true);
        }

        ClearAllImportedRows(progress, 0, grandTotal);
        if (IsImportProgressCanceled(progress))
        {
            if (busModel)
            {
                busModel->SetImportBatchMode(false);
            }
            setUpdatesEnabled(updatesWereEnabled);
            return;
        }

        int done = clearTotal;
        for (auto const& row : rowsToBeAdded)
        {
            // Changed: 14.10.2026 — Emit signalAddItem after the EditableTableView signal rename.
            emit signalAddItem(QModelIndex());
            const int rowCount = targetModel->rowCount(QModelIndex());

            for (int column = 0; column < BusInterfaceColumns::COLUMN_COUNT; ++column)
            {
                if (column >= row.size())
                {
                    break;
                }

                QModelIndex index = targetModel->index(rowCount - 1, column, QModelIndex());
                targetModel->setData(index, row.at(column), Qt::EditRole);
            }

            // Changed: 14.09.2026 — Restore system group after setMode stamps "default".
            if (busModel)
            {
                applyBusInterfaceImportedSystemGroup(busModel->GetBusInterfaceApi(), row);
            }

            ++done;
            if (!ReportImportProgress(progress, done, grandTotal,
                QStringLiteral("Importing"), ProgressItemName(targetModel, rowCount - 1)))
            {
                break;
            }
        }

        // Changed: 10.09.2026 — Replay busifAdded + one contentChanged after the fill loop.
        if (busModel)
        {
            busModel->EndImportBatch();
        }
        setUpdatesEnabled(updatesWereEnabled);
        viewport()->update();
    }

} // end of 'namespace AL_UI'
