#include <UI/BuildOptions.h>
#include <AL_Theme/Widgets/Dialogs/MetroMessageDialog.h>
#include <AL_Signal2/AwmSignal2.h>

//-----------------------------------------------------------------------------
// File: PortsView.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 2.12.2013
//
// Description:
// View for port editor.
//-----------------------------------------------------------------------------

#include "PortsView.h"
#include "PortsModel.h"

#include "xlsxdocument.h"
#include "xlsxformat.h"

namespace
{
    //! Metro light header cell format for Ports Excel export. Added: 03.09.2026
    QXlsx::Format createPortsExcelHeaderFormat()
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
    QAbstractTableModel* resolvePortsSourceTableModel(QAbstractItemModel* viewModel)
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

    //! Returns true when every cell in the row is empty after trim. Added: 03.09.2026
    bool isPortsImportRowEmpty(QStringList const& row)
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
    QString stripPortsCsvQuotedField(QString item)
    {
        if (item.startsWith(QLatin1Char('"')) && item.endsWith(QLatin1Char('"')))
        {
            item = item.mid(1, item.length() - 2);
        }

        return item;
    }

    //! Writes one CSV cell with optional multiline quoting and separator. Added: 03.09.2026
    void writePortsCsvCell(QTextStream& stream, QString const& data, bool isLastColumn)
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

    //! true / 1 / checked (case-insensitive) maps to ad-hoc checked. Added: 03.09.2026
    bool isPortsAdHocCheckedText(QString const& text)
    {
        const QString lower = text.trimmed().toLower();
        return lower == QLatin1String("true")
            || lower == QLatin1String("1")
            || lower == QLatin1String("checked");
    }

    //! Reads export cell text; expression columns use DisplayRole. Added: 03.09.2026
    QString readPortsExportCellText(QAbstractItemModel* itemModel, int row, int column,
        QList<int> const& displayRoleColumns)
    {
        QModelIndex index = itemModel->index(row, column, QModelIndex());

        if (displayRoleColumns.contains(column))
        {
            return index.data(Qt::DisplayRole).toString();
        }

        QString data = index.data(Qt::EditRole).toString();

        if (data.isEmpty())
        {
            data = index.data(Qt::DisplayRole).toString();
        }

        if (data.isEmpty())
        {
            QVariant checkState = index.data(Qt::CheckStateRole);
            if (checkState.isValid())
            {
                data = (checkState.toInt() == Qt::Checked)
                    ? QStringLiteral("true")
                    : QStringLiteral("false");
            }
        }

        return data;
    }
}



namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: PortsView::PortsView()
    // Changed: 09.09.2026 — Register Import from RTL action only in this constructor.
    // Changed: 03.09.2026 — Constructor is protected; only PortsViewWire / PortsViewTransaction construct.
    //-----------------------------------------------------------------------------
    PortsView::PortsView(int const& nameColumn, AL_KactusAPI::BusInterfaceInterface* busInterface, QWidget *parent):
        AL_UI_BASE::EditableTableView(parent),
    createBus_(tr("Create new bus definition"), this),
    createExistingBus_(tr("Use existing bus definition"), this),
    nameColumn_(nameColumn),
    busInterface_(busInterface)
    {

#ifdef __AL_AWM_MODIFY__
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
#endif

        verticalHeader()->show();
        verticalHeader()->setMaximumWidth(300);
    #if (QT_VERSION >= QT_VERSION_CHECK(5, 11, 0))	
        verticalHeader()->setMinimumWidth(horizontalHeader()->fontMetrics().horizontalAdvance(tr("Name"))*2);
    #else	
        verticalHeader()->setMinimumWidth(horizontalHeader()->fontMetrics().width(tr("Name"))*2);     //. not surported Qt5.11. 부터 지원
    #endif
        verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);

        connect(&createBus_, SIGNAL(triggered()), this, SLOT(onCreateNewBus()), Qt::UniqueConnection);

        connect(&createExistingBus_, SIGNAL(triggered()), this, SLOT(onCreateExistingBus()), Qt::UniqueConnection);

#ifdef __AL_AWM_MODIFY__
        // Changed: 09.09.2026 — Register Import from RTL only on PortsView (not all EditableTableView).
        addAction(&_ImportFromRtlAction);
        _ImportFromRtlAction.setToolTip(tr("Import from RTL(Verilog, VHDL...)"));
        _ImportFromRtlAction.setStatusTip(tr("Import from RTL(Verilog, VHDL...)"));
        connect(&_ImportFromRtlAction, SIGNAL(triggered()), this, SLOT(slotImportFromRtlAction()), Qt::UniqueConnection);
#endif
    }

    //-----------------------------------------------------------------------------
    // Function: PortsView::ProgressItemNameColumn()
    // Date: 03.09.2026
    // Wire/Transactional Name column (not the leading row-number column).
    //-----------------------------------------------------------------------------
    int PortsView::ProgressItemNameColumn() const
    {
        return nameColumn_;
    }

    //-----------------------------------------------------------------------------
    // Function: PortsView::~PortsView()
    //-----------------------------------------------------------------------------
    PortsView::~PortsView() 
    {
    }

    //-----------------------------------------------------------------------------
    // Function: PortsView::onCreateBus()
    //-----------------------------------------------------------------------------
    void PortsView::onCreateNewBus()
    {
        QStringList selectedPorts;
        foreach(QModelIndex const& portIndex, selectedIndexes())
        {   
            QString portName = portIndex.sibling(portIndex.row(), nameColumn_).data().toString();
            if (!selectedPorts.contains(portName))
            {
                selectedPorts.append(portName);
            }
        }

        emit createBus(selectedPorts);
    }

    //-----------------------------------------------------------------------------
    // Function: PortsView::onCreateExistingBus()
    //-----------------------------------------------------------------------------
    void PortsView::onCreateExistingBus()
    {
        QStringList selectedPorts;
        foreach(QModelIndex const& portIndex, selectedIndexes())
        {   
            QString portName = portIndex.sibling(portIndex.row(), nameColumn_).data().toString();
            if (!selectedPorts.contains(portName))
            {
                selectedPorts.append(portName);
            }
        }

        emit createExistingBus(selectedPorts);
    }

    //-----------------------------------------------------------------------------
    // Function: PortsView::contextMenuEvent()
    // Changed: 09.09.2026 — Add row first; Import from RTL below with separator (PortsView only).
    //-----------------------------------------------------------------------------
    void PortsView::contextMenuEvent(QContextMenuEvent* event)
    {
        pressedPoint_ = event->pos();

        QModelIndex index = indexAt(pressedPoint_);

        QMenu menu(this);

#ifdef __AL_AWM_MODIFY__
        //this->setAllowElementCopying(true);
        //this->addElementCopyActionForContextMenu(menu, index);
        if (index.isValid()) {
            menu.addAction(&_CopyAndPasteTheseItemsAction);
            menu.addSeparator();
        }
#endif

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
        }

#ifdef __AL_AWM_MODIFY__
        // Changed: 09.09.2026 — Place Import from RTL below Add row (and row edit actions), with separator.
        menu.addSeparator();
        menu.addAction(&_ImportFromRtlAction);
#endif
    
        if (index.isValid())
        {
            menu.addSeparator();
            QMenu* createMenu = menu.addMenu(tr("New bus interface"));
            createMenu->addAction(&createBus_);    
            createMenu->addAction(&createExistingBus_);           
        }

        if (busInterface_->itemCount() > 0)
        {
            menu.addSeparator();

            QMenu* portsFromBusMenu = menu.addMenu(tr("Create ports from..."));
            for (auto name : busInterface_->getItemNames())
            {
                QString busName = QString::fromStdString(name);
                std::vector<std::string> busAbstractions =
                    busInterface_->getAbstractionReferences(busName.toStdString());
                if (busAbstractions.empty() || busAbstractions.size() == 1)
                {
                    QAction* busAction(new QAction(busName, this));
                    portsFromBusMenu->addAction(busAction);

                    connect(busAction, SIGNAL(triggered()), this, SLOT(onCreatePortsFromBus()), Qt::UniqueConnection);
                }
                else
                {
                    QMenu* selectAbstractionMenu = portsFromBusMenu->addMenu(busName);
                    for (auto abstraction : busAbstractions)
                    {
                        QAction* abstractionAction(new QAction(QString::fromStdString(abstraction), this));
                        abstractionAction->setData(QVariant(busName));

                        selectAbstractionMenu->addAction(abstractionAction);
                        connect(abstractionAction, SIGNAL(triggered()),
                            this, SLOT(onCreatePortsFromAbstraction()), Qt::UniqueConnection);
                    }
                }
            }
        }

        this->AddImportExportCsvActionsForContextMenu(menu);
        this->AddImportExportExcelActionsForContextMenu(menu);

        menu.exec(event->globalPos());

        event->accept();
    }

    //-----------------------------------------------------------------------------
    // Function: PortsView::onCreatePortsFromBus()
    //-----------------------------------------------------------------------------
    void PortsView::onCreatePortsFromBus()
    {
        QAction* senderAction = dynamic_cast<QAction*>(QObject::sender());
        if (senderAction)
        {
            std::string busName = senderAction->text().toStdString();
            QString abstractionVLNV =
                QString::fromStdString(busInterface_->getAbstractionReferenceString(busName));

            emit createPortsFromAbstraction(busName, abstractionVLNV);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: PortsView::onCreatePortsFromAbstraction()
    //-----------------------------------------------------------------------------
    void PortsView::onCreatePortsFromAbstraction()
    {
        QAction* senderAction = dynamic_cast<QAction*>(QObject::sender());
        if (senderAction)
        {
            std::string busName = senderAction->data().toString().toStdString();
            QString abstractionVLNV = senderAction->text();

            emit createPortsFromAbstraction(busName, abstractionVLNV);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: PortsView::mousePressEvent()
    //-----------------------------------------------------------------------------
    void PortsView::mousePressEvent(QMouseEvent* event)
    {
        AL_UI_BASE::EditableTableView::mousePressEvent(event);

        QModelIndex currentIndex = indexAt(pressedPoint_);
        if (!currentIndex.isValid())
        {
            emit(changeExtensionsEditorItem(currentIndex));
        }
    }

    //-----------------------------------------------------------------------------
    // Function: PortsView::currentChanged()
    //-----------------------------------------------------------------------------
    void PortsView::currentChanged(const QModelIndex &current, const QModelIndex &previous)
    {
        emit(changeExtensionsEditorItem(current));

        AL_UI_BASE::EditableTableView::currentChanged(current, previous);
    }

#ifdef __AL_AWM_MODIFY__
    void PortsView::slotCopyAndPasteTheseItemsAction()
    {
        QStringList portNames;
        QModelIndexList indexes = selectedIndexes();

        for (const QModelIndex& index : indexes)
        {
            // Get the name from NAME_COLUMN (assuming that's where names are stored)
            QModelIndex nameIndex = index.sibling(index.row(), 1);
            if (nameIndex.isValid())
            {
                QString name = nameIndex.data(Qt::DisplayRole).toString();
                if (!name.isEmpty())
                {
                    //ALOGD(name);// names.append(name);
                    portNames.append(name);
                }
            }
        }

        //emit signalCopyAndPasteTheseItemsAction(indexes);
        emit AwmSignal2::GetInst()->signalComponentEditorPortWireModelCopyAndPasteThesePorts(portNames);
    }

    //-----
    // Function: PortsView::slotImportFromRtlAction()
    // Changed: 09.09.2026 — Forward to EditableTableView signal for PortsEditor handling.
    //-----
    void PortsView::slotImportFromRtlAction()
    {
        AL_UI_BASE::EditableTableView::slotImportFromRtlAction();
    }

#endif

    //-----
    // Function: PortsView::ExportPortsModelToExcel()
    // Date: 03.09.2026
    // Writes all view columns with Metro header; expression columns use DisplayRole.
    // Changed: 03.09.2026 — Report determinate % per data row.
    //-----
    void PortsView::ExportPortsModelToExcel(QXlsx::Document& xlsx, QList<int> const& displayRoleColumns,
        MetroProgressController* progress)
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
        const QXlsx::Format headerFormat = createPortsExcelHeaderFormat();

        for (int column = 0; column < columnCount; ++column)
        {
            const QString header = itemModel->headerData(column, Qt::Horizontal, Qt::DisplayRole)
                .toString();
            xlsx.write(1, column + 1, header, headerFormat);
        }

        xlsx.setRowHeight(1, 36.0);

        for (int row = 0; row < rowCount; ++row)
        {
            for (int column = 0; column < columnCount; ++column)
            {
                xlsx.write(row + 2, column + 1,
                    readPortsExportCellText(itemModel, row, column, displayRoleColumns));
            }

            ReportImportProgress(progress, row + 1, rowCount,
                QStringLiteral("Exporting"), ProgressItemName(itemModel, row));
        }

        for (int column = 0; column < columnCount; ++column)
        {
            double width = 18.0;
            if (column == nameColumn_)
            {
                width = 24.0;
            }
            else if (column == columnCount - 1)
            {
                width = 40.0;
            }

            xlsx.setColumnWidth(column + 1, width);
        }
    }

    //-----
    // Function: PortsView::ImportPortsModelFromExcel()
    // Date: 03.09.2026
    // Reads all columns from row 2; skips row-number setData; ad-hoc uses CheckStateRole.
    //-----
    void PortsView::ImportPortsModelFromExcel(QXlsx::Document& xlsx, MetroProgressController* progress,
        int expectedColumnCount, int rowNumberColumn, int adHocColumn)
    {
        QAbstractTableModel* targetModel = resolvePortsSourceTableModel(model());
        if (!targetModel)
        {
            MetroMessageDialog::ShowError(this, tr("Error importing file"),
                tr("Could not import Excel: invalid model"));
            return;
        }

        const int columnCount = targetModel->columnCount(QModelIndex());
        if (columnCount != expectedColumnCount)
        {
            MetroMessageDialog::ShowError(this, tr("Error importing file"),
                tr("Could not import Excel: invalid formatting"));
            return;
        }

        if (xlsx.dimension().lastColumn() != expectedColumnCount)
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
            items.reserve(columnCount);

            for (int column = 0; column < columnCount; ++column)
            {
                items.append(xlsx.read(row, column + 1).toString());
            }

            if (isPortsImportRowEmpty(items))
            {
                continue;
            }

            rowsToBeAdded.append(items);
        }

        ApplyImportedPortRows(rowsToBeAdded, targetModel, progress, columnCount, rowNumberColumn, adHocColumn);
    }

    //-----
    // Function: PortsView::ExportPortsModelToCsv()
    // Date: 03.09.2026
    // Writes all view columns as ';' CSV matching Excel export layout.
    // Changed: 03.09.2026 — Report determinate % per data row.
    //-----
    void PortsView::ExportPortsModelToCsv(QTextStream& stream, QList<int> const& displayRoleColumns,
        MetroProgressController* progress)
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

        if (columnCount <= 0)
        {
            return;
        }

        for (int column = 0; column < columnCount; ++column)
        {
            const QString header = itemModel->headerData(column, Qt::Horizontal, Qt::DisplayRole)
                .toString().simplified();
            writePortsCsvCell(stream, header, column == columnCount - 1);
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
                writePortsCsvCell(stream,
                    readPortsExportCellText(itemModel, row, column, displayRoleColumns),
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

    //-----
    // Function: PortsView::ImportPortsModelFromCsv()
    // Date: 03.09.2026
    // Reads ';' CSV (skips header); same column layout as Excel export.
    //-----
    void PortsView::ImportPortsModelFromCsv(QTextStream& stream, MetroProgressController* progress,
        int expectedColumnCount, int rowNumberColumn, int adHocColumn)
    {
        QString headers = stream.readLine();
        Q_UNUSED(headers);

        QAbstractTableModel* targetModel = resolvePortsSourceTableModel(model());
        if (!targetModel)
        {
            MetroMessageDialog::ShowError(this, tr("Error importing file"),
                tr("Could not import CSV: invalid model"));
            return;
        }

        const int columnCount = targetModel->columnCount(QModelIndex());
        if (columnCount != expectedColumnCount)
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

            if (csvItems.size() != expectedColumnCount)
            {
                MetroMessageDialog::ShowError(this, tr("Error importing file"),
                    tr("Could not import CSV: invalid formatting"));
                return;
            }

            QStringList items;
            items.reserve(columnCount);

            for (int column = 0; column < columnCount; ++column)
            {
                items.append(stripPortsCsvQuotedField(csvItems.at(column)));
            }

            if (isPortsImportRowEmpty(items))
            {
                continue;
            }

            rowsToBeAdded.append(items);
        }

        ApplyImportedPortRows(rowsToBeAdded, targetModel, progress, columnCount, rowNumberColumn, adHocColumn);
    }

    //-----
    // Function: PortsView::ApplyImportedPortRows()
    // Date: 03.09.2026
    // Clear-and-replace with progress; skip row-number column; ad-hoc CheckStateRole.
    // Changed: 14.09.2026 — Batch mode: suppress per-row tree/contentChanged; disable view updates.
    //-----
    void PortsView::ApplyImportedPortRows(QList<QStringList> const& rowsToBeAdded,
        QAbstractTableModel* targetModel, MetroProgressController* progress,
        int columnCount, int rowNumberColumn, int adHocColumn)
    {
        int const clearTotal = CountSourceModelRows();
        int const importTotal = rowsToBeAdded.size();
        int const grandTotal = clearTotal + importTotal;
        if (grandTotal <= 0)
        {
            ReportImportProgress(progress, 1, 1);
            return;
        }

        auto* portsModel = qobject_cast<PortsModel*>(targetModel);
        bool const updatesWereEnabled = updatesEnabled();
        setUpdatesEnabled(false);
        if (portsModel)
        {
            portsModel->SetImportBatchMode(true);
        }

        ClearAllImportedRows(progress, 0, grandTotal);
        if (IsImportProgressCanceled(progress))
        {
            if (portsModel)
            {
                portsModel->SetImportBatchMode(false);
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

            for (int column = 0; column < columnCount; ++column)
            {
                if (column == rowNumberColumn)
                {
                    continue;
                }

                QModelIndex index = targetModel->index(rowCount - 1, column, QModelIndex());
                if (column == adHocColumn)
                {
                    const Qt::CheckState checkState = isPortsAdHocCheckedText(row.at(column))
                        ? Qt::Checked
                        : Qt::Unchecked;
                    targetModel->setData(index, checkState, Qt::CheckStateRole);
                    continue;
                }

                targetModel->setData(index, row.at(column), Qt::EditRole);
            }

            ++done;
            if (!ReportImportProgress(progress, done, grandTotal,
                QStringLiteral("Importing"), ProgressItemName(targetModel, rowCount - 1)))
            {
                break;
            }
        }

        // Changed: 14.09.2026 — One filter/count/contentChanged after the fill loop.
        if (portsModel)
        {
            portsModel->EndImportBatch();
        }
        setUpdatesEnabled(updatesWereEnabled);
        viewport()->update();
    }

}; // end of 'namespace AL_UI'