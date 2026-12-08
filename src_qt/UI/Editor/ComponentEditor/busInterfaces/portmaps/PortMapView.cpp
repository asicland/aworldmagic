#include <UI/BuildOptions.h>
#include <AL_Theme/Widgets/Dialogs/MetroMessageDialog.h>
//-----------------------------------------------------------------------------
// File: PortMapView.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 31.05.2022
//
// Description:
// A view for bus interface port maps.
//-----------------------------------------------------------------------------

#include "PortMapView.h"

#include <UI/Editor/ComponentEditor/busInterfaces/portmaps/PortMappingTableView.h>
#include <UI/Editor/ComponentEditor/busInterfaces/portmaps/PortMapsColumns.h>

#include "xlsxdocument.h"
#include "xlsxformat.h"

namespace
{
    //! Metro light header cell format for Port maps Excel export. Added: 09.09.2026
    QXlsx::Format createPortMapExcelHeaderFormat()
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

    //! Resolves source model when the view uses a sort proxy. Added: 09.09.2026
    QAbstractItemModel* resolvePortMapSourceModel(QAbstractItemModel* viewModel)
    {
        QSortFilterProxyModel* proxyModel = qobject_cast<QSortFilterProxyModel*>(viewModel);
        if (proxyModel)
        {
            return proxyModel->sourceModel();
        }
        return viewModel;
    }

    //! True when every cell is empty after trim. Added: 09.09.2026
    bool isPortMapImportRowEmpty(QStringList const& row)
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
}

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: PortMapView::PortMapView()
    //-----------------------------------------------------------------------------
    PortMapView::PortMapView(AL_KactusAPI::PortMapInterface* portMapInterface, QWidget* parent):
        AL_UI_BASE::EditableTableView(parent),
    autoConnectAction_(tr("Auto connect"), this),
    createAllSignalsAction_(tr("All"), this),
    createRequiredSignalsAction_(tr("Required"), this),
    createOptionalSignalsAction_(tr("Optional"), this),
    mapInterface_(portMapInterface)
    {
        horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
        horizontalHeader()->setStretchLastSection(true);
    
        setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::SelectedClicked |
            QAbstractItemView::EditKeyPressed | QAbstractItemView::AnyKeyPressed);

        setAlternatingRowColors(false);
        setSortingEnabled(true);
        setAcceptDrops(true);
        viewport()->setAcceptDrops(true);
        setDropIndicatorShown(true);
        setDragDropMode(QAbstractItemView::DropOnly);
        setSelectionMode(QAbstractItemView::ExtendedSelection);
        setItemsDraggable(false);

        setupActions();
    }

#ifdef __AL_AWM_MODIFY__
    void PortMapView::setModel(QAbstractItemModel* model)
    {
        // the base class implementation does most of the work
        AL_UI_BASE::EditableTableView::setModel(model);

        // contains info on the used font
        //QFontMetrics fMetrics = fontMetrics();

        // set the widths for the columns
        //int columnCount = model->columnCount(QModelIndex());
        //for (int i = 0; i < columnCount; ++i)
        //{
        //    // set the width for the column
        //    setColumnWidth(i, 40);// qMax(contentSize, headerSize));
        //}
    }
#endif


    //-----------------------------------------------------------------------------
    // Function: PortMapView::setupActions()
    //-----------------------------------------------------------------------------
    void PortMapView::setupActions()
    {
        autoConnectAction_.setToolTip(tr("Automatically connect logical signals to physical ports."));
        autoConnectAction_.setStatusTip(tr("Automatically connect logical signals to physical ports."));
        connect(&autoConnectAction_, SIGNAL(triggered()), this, SLOT(onAutoConnect()), Qt::UniqueConnection);

        createAllSignalsAction_.setToolTip(tr("Create port maps from all signals"));
        createAllSignalsAction_.setStatusTip(tr("Create port maps from all signals"));
        connect(&createAllSignalsAction_, SIGNAL(triggered()), this, SIGNAL(createAllSignals()), Qt::UniqueConnection);


        createRequiredSignalsAction_.setToolTip(tr("Create port maps from the required signals"));
        createRequiredSignalsAction_.setStatusTip(tr("Create port maps from the required signals"));
        connect(&createRequiredSignalsAction_, SIGNAL(triggered()),
            this, SIGNAL(createRequiredSignals()), Qt::UniqueConnection);

        createOptionalSignalsAction_.setToolTip(tr("Create port maps from the optional signals"));
        createOptionalSignalsAction_.setStatusTip(tr("Create port maps from the optional signals"));
        connect(&createOptionalSignalsAction_, SIGNAL(triggered()),
            this, SIGNAL(createOptionalSignals()), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapView::contextMenuEvent()
    //-----------------------------------------------------------------------------
    void PortMapView::contextMenuEvent(QContextMenuEvent* event)
    {
        QModelIndex index = indexAt(event->pos());

        QMenu menu(this);
        menu.addAction(&addAction_);

        // if at least one valid item is selected
        if (index.isValid())
        {
            menu.addAction(&removeAction_);
            // Changed: 03.09.2026 — Show the base Remove all rows action after Remove row.
            menu.addAction(&_RemoveAllRowsAction);
            menu.addAction(&clearAction_);
            menu.addAction(&cutAction_);
            menu.addAction(&copyAction_);
            menu.addAction(&pasteAction_);

            menu.addSeparator();
            menu.addAction(&autoConnectAction_);
        }

        menu.addSeparator();

        QMenu* signalAddMenu = menu.addMenu("Add signals");
        signalAddMenu->addAction(&createAllSignalsAction_);
        signalAddMenu->addAction(&createRequiredSignalsAction_);
        signalAddMenu->addAction(&createOptionalSignalsAction_);

        menu.addMenu(signalAddMenu);

        this->AddImportExportCsvActionsForContextMenu(menu);
        this->AddImportExportExcelActionsForContextMenu(menu);
        
        menu.exec(event->globalPos());

        event->accept();
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapView::onAutoConnect()
    //-----------------------------------------------------------------------------
    void PortMapView::onAutoConnect()
    {
        QModelIndexList indexList = selectedIndexes();

        QStringList selectedLogicalSignals;

        foreach (QModelIndex index, indexList)
        {
            if (!index.parent().isValid())
            {
                QModelIndex logicalSibling = index.sibling(index.row(), PortMapsColumns::LOGICAL_PORT);
                QString logicalName = logicalSibling.data(Qt::DisplayRole).toString();

                selectedLogicalSignals.append(logicalName);
            }
        }

        emit autoConnecteLogicalSignals(selectedLogicalSignals);
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapView::dragEnterEvent()
    //-----------------------------------------------------------------------------
    void PortMapView::dragEnterEvent(QDragEnterEvent *event)
    {
        PortMappingTableView* source = qobject_cast<PortMappingTableView*>(event->source());

        // if source is port list view
        if (source && event->mimeData()->hasFormat("text/plain"))
        {
            event->acceptProposedAction();
        }

        AL_UI_BASE::EditableTableView::dragEnterEvent(event);
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapView::ProgressItemNameColumn()
    // Date: 09.09.2026
    // Logical signal column for Progress subtitles.
    //-----------------------------------------------------------------------------
    int PortMapView::ProgressItemNameColumn() const
    {
        return PortMapsColumns::LOGICAL_PORT;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapView::ExportModelToExcel()
    // Date: 09.09.2026
    // Writes PortMapsColumns to the active worksheet (header row 1, data from row 2).
    //-----------------------------------------------------------------------------
    void PortMapView::ExportModelToExcel(QXlsx::Document& xlsx, MetroProgressController* progress)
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
        if (columnCount != PortMapsColumns::COLUMN_COUNT)
        {
            MetroMessageDialog::ShowError(this, tr("Error exporting file"),
                tr("Could not export Excel: invalid model"));
            return;
        }

        const QXlsx::Format headerFormat = createPortMapExcelHeaderFormat();
        for (int column = 0; column < columnCount; ++column)
        {
            const QString header = itemModel->headerData(column, Qt::Horizontal, Qt::DisplayRole).toString();
            xlsx.write(1, column + 1, header, headerFormat);
        }
        xlsx.setRowHeight(1, 36.0);

        for (int row = 0; row < rowCount; ++row)
        {
            for (int column = 0; column < columnCount; ++column)
            {
                QModelIndex const index = itemModel->index(row, column, QModelIndex());
                QString cellText;
                if (column == PortMapsColumns::INVERT || column == PortMapsColumns::ISINFORMATIVE)
                {
                    cellText = (index.data(Qt::CheckStateRole).toInt() == Qt::Checked)
                        ? QStringLiteral("true") : QStringLiteral("false");
                }
                else
                {
                    cellText = index.data(Qt::DisplayRole).toString();
                }
                xlsx.write(row + 2, column + 1, cellText);
            }

            ReportImportProgress(progress, row + 1, rowCount,
                QStringLiteral("Exporting"), ProgressItemName(itemModel, row));
        }
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapView::ImportModelFromExcel()
    // Date: 09.09.2026
    // Reads PortMapsColumns from row 2; clear-and-replace via addItem/setData.
    //-----------------------------------------------------------------------------
    void PortMapView::ImportModelFromExcel(QXlsx::Document& xlsx, MetroProgressController* progress)
    {
        QAbstractItemModel* targetModel = resolvePortMapSourceModel(model());
        if (!targetModel)
        {
            MetroMessageDialog::ShowError(this, tr("Error importing file"),
                tr("Could not import Excel: invalid model"));
            return;
        }

        if (targetModel->columnCount(QModelIndex()) != PortMapsColumns::COLUMN_COUNT
            || xlsx.dimension().lastColumn() != PortMapsColumns::COLUMN_COUNT)
        {
            MetroMessageDialog::ShowError(this, tr("Error importing file"),
                tr("Could not import Excel: invalid formatting"));
            return;
        }

        QList<QStringList> rowsToBeAdded;
        const int lastRow = xlsx.dimension().lastRow();
        for (int row = 2; row <= lastRow; ++row)
        {
            QStringList items;
            items.reserve(PortMapsColumns::COLUMN_COUNT);
            for (int column = 0; column < PortMapsColumns::COLUMN_COUNT; ++column)
            {
                items.append(xlsx.read(row, column + 1).toString());
            }
            if (isPortMapImportRowEmpty(items))
            {
                continue;
            }
            rowsToBeAdded.append(items);
        }

        ApplyImportedPortMapRows(rowsToBeAdded, targetModel, progress);
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapView::ApplyImportedPortMapRows()
    // Date: 09.09.2026
    // Clear-and-replace; checkboxes use CheckStateRole, others EditRole where editable.
    //-----------------------------------------------------------------------------
    void PortMapView::ApplyImportedPortMapRows(QList<QStringList> const& rowsToBeAdded,
        QAbstractItemModel* targetModel, MetroProgressController* progress)
    {
        int const clearTotal = CountSourceModelRows();
        int const importTotal = rowsToBeAdded.size();
        int const grandTotal = clearTotal + importTotal;
        if (grandTotal <= 0)
        {
            ReportImportProgress(progress, 1, 1);
            return;
        }

        ClearAllImportedRows(progress, 0, grandTotal);
        if (IsImportProgressCanceled(progress))
        {
            return;
        }

        int done = clearTotal;
        for (auto const& row : rowsToBeAdded)
        {
            // Changed: 14.10.2026 — Emit signalAddItem after the EditableTableView signal rename.
            emit signalAddItem(QModelIndex());
            const int rowCount = targetModel->rowCount(QModelIndex());
            const int modelRow = rowCount - 1;

            for (int column = 0; column < PortMapsColumns::COLUMN_COUNT; ++column)
            {
                // Changed: 02.11.2026 — Presence is stored with EditRole, like Tie Off.
                // Requirement and the width columns stay read-only and are not imported.
                if (column == PortMapsColumns::LOGICAL_PRESENCE
                    || column == PortMapsColumns::LOGICAL_WIDTH
                    || column == PortMapsColumns::PHYSICAL_WIDTH)
                {
                    continue;
                }

                QModelIndex index = targetModel->index(modelRow, column, QModelIndex());
                QString const cell = row.at(column);
                if (column == PortMapsColumns::INVERT || column == PortMapsColumns::ISINFORMATIVE)
                {
                    Qt::CheckState const state =
                        (cell.compare(QStringLiteral("true"), Qt::CaseInsensitive) == 0
                            || cell == QStringLiteral("1")
                            || cell.compare(QStringLiteral("yes"), Qt::CaseInsensitive) == 0)
                        ? Qt::Checked : Qt::Unchecked;
                    targetModel->setData(index, state, Qt::CheckStateRole);
                }
                else
                {
                    targetModel->setData(index, cell, Qt::EditRole);
                }
            }

            ++done;
            if (!ReportImportProgress(progress, done, grandTotal,
                QStringLiteral("Importing"), ProgressItemName(targetModel, modelRow)))
            {
                break;
            }
        }
    }

}; // end of 'namespace AL_UI'