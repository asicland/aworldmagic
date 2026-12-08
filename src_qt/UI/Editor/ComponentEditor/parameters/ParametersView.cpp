#include <UI/BuildOptions.h>
#include <AL_Theme/Widgets/Dialogs/MetroMessageDialog.h>
//-----------------------------------------------------------------------------
// File: ParametersView.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Mikko Teuho
// Date: 04.10.2017
//
// Description:
// View used to display parameters.
//-----------------------------------------------------------------------------
#include "ParametersView.h"
#include <UI/Editor/ComponentEditor/parameters/ParameterColumns.h>

#include "xlsxdocument.h"
#include "xlsxformat.h"

namespace
{
    //! Returns true for model columns written to the Parameters Excel export file. Added: 02.09.2026
    bool isParameterExcelExportColumn(int modelColumn)
    {
        return modelColumn != AL_UI::ParameterColumns::USAGE_COUNT
            && modelColumn != AL_UI::ParameterColumns::ID;
    }

    //! Metro light header cell format for Parameters Excel export. Added: 02.09.2026
    QXlsx::Format createParameterExcelHeaderFormat()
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

    //! Resolves the source table model when the view uses a sort/filter proxy. Added: 02.09.2026
    QAbstractTableModel* resolveSourceTableModel(QAbstractItemModel* viewModel)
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

    //! Expression columns exported with DisplayRole (parameter names, not uuid ids). Added: 02.09.2026
    bool isParameterExcelFormattedExpressionColumn(int modelColumn)
    {
        return modelColumn == AL_UI::ParameterColumns::VALUE
            || modelColumn == AL_UI::ParameterColumns::BITWIDTH_LEFT
            || modelColumn == AL_UI::ParameterColumns::BITWIDTH_RIGHT
            || modelColumn == AL_UI::ParameterColumns::ARRAY_LEFT
            || modelColumn == AL_UI::ParameterColumns::ARRAY_RIGHT;
    }

    //! Reads cell text for Excel export; expression columns use DisplayRole like the Parameters table UI.
    //! Added: 02.09.2026
    QString readParameterExcelExportCellText(QAbstractItemModel* itemModel, int row, int column)
    {
        QModelIndex index = itemModel->index(row, column, QModelIndex());

        if (isParameterExcelFormattedExpressionColumn(column))
        {
            return index.data(Qt::DisplayRole).toString();
        }

        QString data = index.data(Qt::EditRole).toString();

        if (data.isEmpty())
        {
            data = index.data(Qt::DisplayRole).toString();
        }

        return data;
    }

    //! Returns true when every cell in the row is empty after trim. Added: 02.09.2026
    bool isRowEmpty(QStringList const& row)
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

    //! Fixed export column width (1-based export column index). Added: 02.09.2026
    //! Widths taken from user-adjusted arm.com_cpu_CORTEXM3INTEGRATION_r2p1_Parameter.xlsx.
    double parameterExcelExportColumnWidth(int exportColumn)
    {
        static constexpr double widths[] = {
            40.36328125, // NAME
            18.36328125, // DISPLAY_NAME
            41.0,        // DESCRIPTION
            10.36328125, // TYPE
            59.81640625, // VALUE
            6.0,         // CHOICE
            5.81640625,  // MINIMUM
            7.0,         // MAXIMUM
            7.0,         // RESOLVE
            20.0,        // BITWIDTH_LEFT
            21.0,        // BITWIDTH_RIGHT
            15.0,        // ARRAY_LEFT
            16.0,        // ARRAY_RIGHT
        };

        static constexpr int widthCount = static_cast<int>(sizeof(widths) / sizeof(widths[0]));

        if (exportColumn < 1 || exportColumn > widthCount)
        {
            return -1.0;
        }

        return widths[exportColumn - 1];
    }

    //! Applies fixed column widths to exported Excel columns. Added: 02.09.2026
    void applyParameterExcelExportColumnWidths(QXlsx::Document& xlsx, int exportColumnCount)
    {
        for (int exportCol = 1; exportCol <= exportColumnCount; ++exportCol)
        {
            const double width = parameterExcelExportColumnWidth(exportCol);

            if (width > 0.0)
            {
                xlsx.setColumnWidth(exportCol, width);
            }
        }
    }

    //! Counts model columns written by / expected by Parameters Excel import/export. Added: 02.09.2026
    int parameterExcelExportColumnCount(int modelColumnCount)
    {
        int exportColumnCount = 0;

        for (int modelColumn = 0; modelColumn < modelColumnCount; ++modelColumn)
        {
            if (isParameterExcelExportColumn(modelColumn))
            {
                ++exportColumnCount;
            }
        }

        return exportColumnCount;
    }

    //! Strips surrounding quotes from a CSV field if present. Added: 03.09.2026
    QString stripCsvQuotedField(QString item)
    {
        if (item.startsWith(QLatin1Char('"')) && item.endsWith(QLatin1Char('"')))
        {
            item = item.mid(1, item.length() - 2);
        }

        return item;
    }

    //! Writes one CSV cell with optional multiline quoting and separator. Added: 03.09.2026
    void writeCsvCell(QTextStream& stream, QString const& data, bool isLastColumn)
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
}

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ParametersView::ParametersView()
    //-----------------------------------------------------------------------------
    ParametersView::ParametersView(QWidget* parent):
        AL_UI_BASE::EditableTableView(parent),
        recalculateReferencesAction_(tr("Recalculate references"), this)
    {
        setupActions();
    }

    //-----------------------------------------------------------------------------
    // Function: ParametersView::~ParametersView()
    //-----------------------------------------------------------------------------
    ParametersView::~ParametersView()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ParametersView::contextMenuEvent()
    //-----------------------------------------------------------------------------
    void ParametersView::contextMenuEvent(QContextMenuEvent* event)
    {
	    pressedPoint_ = event->pos();

	    QModelIndex index = indexAt(pressedPoint_);

	    QMenu menu(this);

        addBasicActionsForContextMenu(menu, index);
        addElementCopyActionForContextMenu(menu, index);
        addRecalculateReferencesActionForContextMenu(menu);
        this->AddImportExportCsvActionsForContextMenu(menu);
        this->AddImportExportExcelActionsForContextMenu(menu);

	    menu.exec(event->globalPos());

	    event->accept();
    }

    //-----------------------------------------------------------------------------
    // Function: ParametersView::addRecalculateReferencesActionForContextMenu()
    //-----------------------------------------------------------------------------
    void ParametersView::addRecalculateReferencesActionForContextMenu(QMenu& menu)
    {
        QModelIndexList indexList = selectedIndexes();
        foreach (QModelIndex currentIndex, indexList)
        {
            if (!currentIndex.isValid() || currentIndex.column() != ParameterColumns::USAGE_COUNT)
            {
                return;
            }
        }

        menu.addSeparator();
        menu.addAction(&recalculateReferencesAction_);
    }

    //-----------------------------------------------------------------------------
    // Function: ParametersView::setupActions()
    //-----------------------------------------------------------------------------
    void ParametersView::setupActions()
    {
        AL_UI_BASE::EditableTableView::setupActions();

        addAction(&recalculateReferencesAction_);
        recalculateReferencesAction_.setToolTip(tr("Recalculate the references made to the parameter"));
        recalculateReferencesAction_.setStatusTip(tr("Recalculate the references made to the parameter"));
        connect(&recalculateReferencesAction_, SIGNAL(triggered()),
            this, SLOT(onRecalculateReferencesAction()), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: ParametersView::onRecalculateReferencesAction()
    //-----------------------------------------------------------------------------
    void ParametersView::onRecalculateReferencesAction()
    {
        QModelIndexList indexes = selectedIndexes();
        QModelIndexList sortedIndexes;
        QSortFilterProxyModel* sortProxy = dynamic_cast<QSortFilterProxyModel*>(model());

        for (int i = 0; i < indexes.size(); ++i)
        {
            QModelIndex newIndex = sortProxy->mapToSource(indexes.at(i));
            sortedIndexes.append(newIndex);
        }

        emit(recalculateReferenceToIndexes(sortedIndexes));
    }

    //-----------------------------------------------------------------------------
    // Function: ParametersView::ImportModelFromExcel()
    // Date: 02.09.2026
    // Changed: 03.09.2026 — Clear after validate; report clear+row progress.
    // Reads 13 export columns from the loaded Document and appends parameter rows.
    //-----------------------------------------------------------------------------
    void ParametersView::ImportModelFromExcel(QXlsx::Document& xlsx,
        MetroProgressController* progress)
    {
        QAbstractTableModel* targetModel = resolveSourceTableModel(model());
        if (!targetModel)
        {
            MetroMessageDialog::ShowError(this, tr("Error importing file"),
                tr("Could not import Excel: invalid model"));
            return;
        }

        const int columnCount = targetModel->columnCount(QModelIndex());
        if (columnCount != ParameterColumns::COLUMN_COUNT)
        {
            MetroMessageDialog::ShowError(this, tr("Error importing file"),
                tr("Could not import Excel: invalid formatting"));
            return;
        }

        // Expected Excel layout matches ExportModelToExcel (13 columns). Added: 02.09.2026
        const int expectedExcelColumnCount = parameterExcelExportColumnCount(columnCount);
        const int excelLastColumn = xlsx.dimension().lastColumn();

        if (excelLastColumn != expectedExcelColumnCount)
        {
            MetroMessageDialog::ShowError(this, tr("Error importing file"),
                tr("Could not import Excel: invalid formatting"));
            return;
        }

        QList<QStringList> rowsToBeAdded;
        const int lastRow = xlsx.dimension().lastRow();

        for (int row = 2; row <= lastRow; ++row)
        {
            // One entry per model column; non-export columns stay empty. Changed: 02.09.2026
            QStringList items;
            items.reserve(columnCount);
            int exportCol = 0;

            for (int modelColumn = 0; modelColumn < columnCount; ++modelColumn)
            {
                if (!isParameterExcelExportColumn(modelColumn))
                {
                    items.append(QString());
                    continue;
                }

                ++exportCol;
                items.append(xlsx.read(row, exportCol).toString());
            }

            if (isRowEmpty(items))
            {
                continue;
            }

            rowsToBeAdded.append(items);
        }

        // Clear + import share one progress total. Added: 03.09.2026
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

            for (int column = 0; column < columnCount; ++column)
            {
                // Leave Usage count / Parameter id to the model defaults. Changed: 02.09.2026
                if (!isParameterExcelExportColumn(column))
                {
                    continue;
                }

                QModelIndex index = targetModel->index(rowCount - 1, column, QModelIndex());
                targetModel->setData(index, row.at(column), Qt::EditRole);
            }

            ++done;
            if (!ReportImportProgress(progress, done, grandTotal,
                QStringLiteral("Importing"), ProgressItemName(targetModel, rowCount - 1)))
            {
                break;
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ParametersView::ExportModelToExcel()
    // Date: 02.09.2026
    // Writes NAME..ARRAY_RIGHT with Metro light header and fixed column widths.
    // Changed: 03.09.2026 — Report determinate % per data row.
    //-----------------------------------------------------------------------------
    void ParametersView::ExportModelToExcel(QXlsx::Document& xlsx,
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
        const QXlsx::Format headerFormat = createParameterExcelHeaderFormat();

        int exportColumnCount = 0;

        for (int column = 0; column < columnCount; ++column)
        {
            if (!isParameterExcelExportColumn(column))
            {
                continue;
            }

            ++exportColumnCount;
            const QString header = itemModel->headerData(column, Qt::Horizontal, Qt::DisplayRole)
                .toString();
            xlsx.write(1, exportColumnCount, header, headerFormat);
        }

        xlsx.setRowHeight(1, 36.0);

        for (int row = 0; row < rowCount; ++row)
        {
            int exportCol = 0;

            for (int column = 0; column < columnCount; ++column)
            {
                if (!isParameterExcelExportColumn(column))
                {
                    continue;
                }

                ++exportCol;
                xlsx.write(row + 2, exportCol, readParameterExcelExportCellText(itemModel, row, column));
            }

            ReportImportProgress(progress, row + 1, rowCount,
                QStringLiteral("Exporting"), ProgressItemName(itemModel, row));
        }

        if (exportColumnCount > 0)
        {
            applyParameterExcelExportColumnWidths(xlsx, exportColumnCount);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ParametersView::ImportModelFromCsv()
    // Date: 03.09.2026
    // Changed: 03.09.2026 — Clear after validate; report clear+row progress.
    // Reads the same 13 export columns as Excel and appends parameter rows.
    //-----------------------------------------------------------------------------
    void ParametersView::ImportModelFromCsv(QTextStream& stream, MetroProgressController* progress)
    {
        // Skip header row (same layout as ExportModelToCsv). Added: 03.09.2026
        QString headers = stream.readLine();
        Q_UNUSED(headers);

        QAbstractTableModel* targetModel = resolveSourceTableModel(model());
        if (!targetModel)
        {
            MetroMessageDialog::ShowError(this, tr("Error importing file"),
                tr("Could not import CSV: invalid model"));
            return;
        }

        const int columnCount = targetModel->columnCount(QModelIndex());
        if (columnCount != ParameterColumns::COLUMN_COUNT)
        {
            MetroMessageDialog::ShowError(this, tr("Error importing file"),
                tr("Could not import CSV: invalid formatting"));
            return;
        }

        const int expectedCsvColumnCount = parameterExcelExportColumnCount(columnCount);
        QList<QStringList> rowsToBeAdded;

        while (!stream.atEnd())
        {
            QString line = stream.readLine();
            QStringList csvItems = line.split(QLatin1Char(';'));

            if (csvItems.size() != expectedCsvColumnCount)
            {
                MetroMessageDialog::ShowError(this, tr("Error importing file"),
                    tr("Could not import CSV: invalid formatting"));
                return;
            }

            // One entry per model column; non-export columns stay empty. Added: 03.09.2026
            QStringList items;
            items.reserve(columnCount);
            int exportCol = 0;

            for (int modelColumn = 0; modelColumn < columnCount; ++modelColumn)
            {
                if (!isParameterExcelExportColumn(modelColumn))
                {
                    items.append(QString());
                    continue;
                }

                items.append(stripCsvQuotedField(csvItems.at(exportCol)));
                ++exportCol;
            }

            if (isRowEmpty(items))
            {
                continue;
            }

            rowsToBeAdded.append(items);
        }

        // Clear + import share one progress total. Added: 03.09.2026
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

            for (int column = 0; column < columnCount; ++column)
            {
                if (!isParameterExcelExportColumn(column))
                {
                    continue;
                }

                QModelIndex index = targetModel->index(rowCount - 1, column, QModelIndex());
                targetModel->setData(index, row.at(column), Qt::EditRole);
            }

            ++done;
            if (!ReportImportProgress(progress, done, grandTotal,
                QStringLiteral("Importing"), ProgressItemName(targetModel, rowCount - 1)))
            {
                break;
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ParametersView::ExportModelToCsv()
    // Date: 03.09.2026
    // Writes NAME..ARRAY_RIGHT as ';' CSV matching Excel export columns.
    // Changed: 03.09.2026 — Report determinate % per data row.
    //-----------------------------------------------------------------------------
    void ParametersView::ExportModelToCsv(QTextStream& stream, MetroProgressController* progress)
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
        const int exportColumnCount = parameterExcelExportColumnCount(columnCount);

        if (exportColumnCount <= 0)
        {
            return;
        }

        int exportCol = 0;
        for (int column = 0; column < columnCount; ++column)
        {
            if (!isParameterExcelExportColumn(column))
            {
                continue;
            }

            ++exportCol;
            const QString header = itemModel->headerData(column, Qt::Horizontal, Qt::DisplayRole)
                .toString().simplified();
            writeCsvCell(stream, header, exportCol == exportColumnCount);
        }

    #if (QT_VERSION >= QT_VERSION_CHECK(5, 14, 0))
        stream << Qt::endl;
    #else
        stream << endl;
    #endif

        for (int row = 0; row < rowCount; ++row)
        {
            exportCol = 0;

            for (int column = 0; column < columnCount; ++column)
            {
                if (!isParameterExcelExportColumn(column))
                {
                    continue;
                }

                ++exportCol;
                writeCsvCell(stream, readParameterExcelExportCellText(itemModel, row, column),
                    exportCol == exportColumnCount);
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

}; // end of 'namespace AL_UI'
