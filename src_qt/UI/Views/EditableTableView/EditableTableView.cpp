#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: EditableTableView.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Antti Kamppi
// Date: 10.12.2011
//
// Description:
// This view can be used to display contents of a table model and supports adding and removing items.
//-----------------------------------------------------------------------------
#include "EditableTableView.h"

#include "xlsxdocument.h"

#include <AL_Theme/Widgets/Dialogs/MetroBusyDialog.h>
#include <AL_Theme/Widgets/Dialogs/MetroMessageDialog.h>
#include <AL_Theme/Widgets/Dialogs/MetroProgressDialog.h>
#include <AL_Theme/Widgets/Dialogs/MetroWidgetDialog.h>
#include <UI/Common/AwmFileDialog.h>

namespace AL_UI_BASE
{

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::EditableTableView()
    //-----------------------------------------------------------------------------
    EditableTableView::EditableTableView(QWidget *parent):
    QTableView(parent),
        pressedPoint_(),
        addAction_(tr("Add row"), this),
    #ifdef __AL_AWM_MODIFY__
        _CopyAndPasteTheseItemsAction(tr("Copy and Paste Elements"), this),
        _ImportFromRtlAction(tr("Import from RTL"), this),
    #endif
        removeAction_(tr("Remove row"), this),
        _RemoveAllRowsAction(tr("Remove all rows"), this),
        cutAction_(tr("Cut"), this),
        copyAction_(tr("Copy"), this),
        pasteAction_(tr("Paste"), this),
        clearAction_(tr("Clear"), this),
        _ImportFromCsvAction(tr("Import from CSV"), this),
        _ExportToCsvAction(tr("Export to CSV"), this),
        _ImportFromExcelAction(tr("Import from Excel"), this),
        _ExportToExcelAction(tr("Export to Excel"), this),
        copyElementAction_(tr("Copy element"), this),
        pasteElementAction_(tr("Paste element"), this),
        importExportEnabled_(false),
        elementCopyIsAllowed_(false),
        _DefaultCsvExportPath(),
        _DefaultExcelExportPath(),
        _ExcelSheetName(),
        _ComponentVlnv(),
        itemsDraggable_(true),
        fitColumnsToContent_(true)
    {
        horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
        horizontalHeader()->setStretchLastSection(true);

        verticalHeader()->hide();

        // set the height of a row to be smaller than default
        verticalHeader()->setDefaultSectionSize(fontMetrics().height() + 8);

        QAbstractButton* cornerButton = findChild<QAbstractButton*>();
        if (cornerButton != 0)
        {
            cornerButton->setText(tr("Name"));
            cornerButton->setToolTip(tr("Click to select all"));
            cornerButton->installEventFilter(this);
        }

	    setAlternatingRowColors(true);

	    // words are wrapped in the cells to minimize space usage
	    setWordWrap(true);

	    // user can select several items at a time
    #ifdef __AL_AWM_MODIFY__
        setSelectionMode(QAbstractItemView::ExtendedSelection);
    #else
	    setSelectionMode(QAbstractItemView::ContiguousSelection);
    #endif

	    setEditTriggers(QAbstractItemView::DoubleClicked |QAbstractItemView::SelectedClicked |
		    QAbstractItemView::EditKeyPressed |	QAbstractItemView::AnyKeyPressed);

	    setToolTip(tr("Double click to add a new item."));
	
	    setupActions();

	    setMinimumHeight(MINIMUM_TABLE_HEIGHT);
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::setAllowImportExport()
    //-----------------------------------------------------------------------------
    void EditableTableView::setAllowImportExport(bool allow)
    {
        importExportEnabled_ = allow;
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::importExportAllowed()
    //-----------------------------------------------------------------------------
    bool EditableTableView::importExportAllowed() const
    {
        return importExportEnabled_;
    }

    //-----------------------------------------------------------------------------
    // Function: editabletableview::setAllowElementCopying()
    //-----------------------------------------------------------------------------
    void EditableTableView::setAllowElementCopying(bool allow)
    {
        elementCopyIsAllowed_ = allow;
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::setCornerButtonText()
    //-----------------------------------------------------------------------------
    void EditableTableView::setCornerButtonText(QString const& text)
    {
        QAbstractButton* cornerButton = findChild<QAbstractButton*>();
        if (cornerButton != 0)
        {
            cornerButton->setText(text);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::setFitColumnsToContent()
    //-----------------------------------------------------------------------------
    void EditableTableView::setFitColumnsToContent(bool fit)
    {
        fitColumnsToContent_ = fit;
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::mouseMoveEvent()
    //-----------------------------------------------------------------------------
    void EditableTableView::mouseMoveEvent(QMouseEvent* event)
    {
    #ifdef __AL_AWM_MODIFY__

        QModelIndex selected = indexAt(event->pos());

        if (itemsDraggable_)
        {
            // if left mouse button was pressed 
            if (event->buttons() & Qt::LeftButton)
            {
                // Don't interfere with Ctrl+Click or Shift+Click selection
                if (event->modifiers() & (Qt::ControlModifier | Qt::ShiftModifier))
                {
                    QTableView::mouseMoveEvent(event);
                    return;
                }

                QModelIndex startIndex = indexAt(pressedPoint_);
                QModelIndex thisIndex = selected;

                // if the model is a sort proxy then convert the indexes to source indexes
                QSortFilterProxyModel* sortProxy = dynamic_cast<QSortFilterProxyModel*>(model());
                if (sortProxy)
                {
                    startIndex = sortProxy->mapToSource(startIndex);
                    thisIndex = sortProxy->mapToSource(thisIndex);
                }

                // if the item was dragged to new location
                if (startIndex.isValid() && startIndex != thisIndex)
                {
                    setCursor(QCursor(Qt::ClosedHandCursor));
                    emit moveItem(startIndex, thisIndex);

                    // update the pressed point so the dragging works also when moving further to another index
                    pressedPoint_ = event->pos();
                }
            }
        }

        QTableView::mouseMoveEvent(event);

        // if item is being dragged then do not select an area
        // But preserve Ctrl+Click and Shift+Click selections
        if (itemsDraggable_ && !(event->modifiers() & (Qt::ControlModifier | Qt::ShiftModifier)))
        {
            clearSelection();
            setCurrentIndex(selected);
        }

    #else
        QModelIndex selected = indexAt(event->pos());

	    if (itemsDraggable_)
        {
		    // if left mouse button was pressed 
		    if (event->buttons() & Qt::LeftButton)
            {
			    QModelIndex startIndex = indexAt(pressedPoint_);
			    QModelIndex thisIndex = selected;

			    // if the model is a sort proxy then convert the indexes to source indexes
			    QSortFilterProxyModel* sortProxy = dynamic_cast<QSortFilterProxyModel*>(model());
			    if (sortProxy)
                {
				    startIndex = sortProxy->mapToSource(startIndex);
				    thisIndex = sortProxy->mapToSource(thisIndex);
			    }

			    // if the item was dragged to new location
			    if (startIndex.isValid() && startIndex != thisIndex)
                {
				    setCursor(QCursor(Qt::ClosedHandCursor));
				    emit moveItem(startIndex, thisIndex);

				    // update the pressed point so the dragging works also when moving further to another index
				    pressedPoint_ = event->pos();
			    }
		    }
	    }

	    QTableView::mouseMoveEvent(event);

	    // if item is being dragged then do not select an area
	    if (itemsDraggable_)
        {
		    clearSelection();
		    setCurrentIndex(selected);
	    }
    #endif
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::mouseDoubleClickEvent()
    //-----------------------------------------------------------------------------
    void EditableTableView::mouseDoubleClickEvent(QMouseEvent* event)
    {
	    // if there is no item on the clicked position then a new item should be added
	    QModelIndex index = indexAt(event->pos());
	    if (!index.isValid())
        {
		    // Changed: 14.10.2026 — Emit signalAddItem after the EditableTableView signal rename.
		    emit signalAddItem(index);
		    event->accept();
		    return;
	    }

	    QTableView::mouseDoubleClickEvent(event);
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::mousePressEvent()
    //-----------------------------------------------------------------------------
    void EditableTableView::mousePressEvent(QMouseEvent* event)
    {
    #ifdef __AL_AWM_MODIFY__

        pressedPoint_ = event->pos();

        QModelIndex pressedIndex = indexAt(pressedPoint_);

        // Handle Ctrl+Click for individual item selection
        if ((event->modifiers() & Qt::ControlModifier) && pressedIndex.isValid())
        {
            QItemSelectionModel* selectionModel = this->selectionModel();
            if (selectionModel)
            {
                //ALOGD("CTRL+Click");
                // Toggle selection of the clicked item
                if (selectionModel->isSelected(pressedIndex))
                {
                    //ALOGD("QItemSelectionModel::Deselect");
                    // Deselect if already selected
                    selectionModel->select(pressedIndex, QItemSelectionModel::Deselect);
                }
                else
                {
                    //ALOGD("QItemSelectionModel::Select");
                    // Select the item (adds to existing selection)
                    selectionModel->select(pressedIndex, QItemSelectionModel::Select);
                }
                //ALOGD("setCurrentIndex(pressedIndex);");
                setCurrentIndex(pressedIndex);
            }
            //event->accept();
            //return;
        }

        // Handle Shift+Click for range selection - let QTableView handle it
        // Normal click - let QTableView handle it
        QTableView::mousePressEvent(event);

    #else
	    pressedPoint_ = event->pos();

        /*
	    // if user clicked area that has no item
	    QModelIndex pressedIndex = indexAt(pressedPoint_);
	    if (!pressedIndex.isValid())
        {
		    setCurrentIndex(pressedIndex);
	    }

        */
	    QTableView::mousePressEvent(event);
    #endif
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::mouseReleaseEvent()
    //-----------------------------------------------------------------------------
    void EditableTableView::mouseReleaseEvent(QMouseEvent* event)
    {
	    setCursor(QCursor(Qt::ArrowCursor));
	    QTableView::mouseReleaseEvent(event);
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::contextMenuEvent()
    //-----------------------------------------------------------------------------
    void EditableTableView::contextMenuEvent(QContextMenuEvent* event)
    {
	    pressedPoint_ = event->pos();

	    QModelIndex index = indexAt(pressedPoint_);

	    QMenu menu(this);
        addBasicActionsForContextMenu(menu, index);
        addElementCopyActionForContextMenu(menu, index);
        this->AddImportExportCsvActionsForContextMenu(menu);
        this->AddImportExportExcelActionsForContextMenu(menu);

	    menu.exec(event->globalPos());

	    event->accept();
    }

    //-----------------------------------------------------------------------------
    // Function: editabletableview::addBasicActionsForContextMenu()
    // Changed: 03.09.2026 — Insert Remove all rows immediately after Remove row.
    //-----------------------------------------------------------------------------
    void EditableTableView::addBasicActionsForContextMenu(QMenu& menu, QModelIndex const& index)
    {
        menu.addAction(&addAction_);

        if (index.isValid())
        {
            menu.addAction(&removeAction_);
            menu.addAction(&_RemoveAllRowsAction);
            menu.addAction(&clearAction_);
            menu.addAction(&cutAction_);
            menu.addAction(&copyAction_);
            menu.addAction(&pasteAction_);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: editabletableview::addElementCopyActionForContextMenu()
    //-----------------------------------------------------------------------------
    void EditableTableView::addElementCopyActionForContextMenu(QMenu& menu, QModelIndex const& index)
    {
        bool validIndex = index.isValid();

        if (elementCopyIsAllowed_)
        {
            const QMimeData* clipMimeData = QApplication::clipboard()->mimeData();
            QString modelAcceptedMimeType = model()->mimeTypes().last();

            bool containsMimeData = (clipMimeData->hasImage() && clipMimeData->hasFormat(modelAcceptedMimeType));

            if (validIndex || containsMimeData)
            {
                menu.addSeparator();
                if (validIndex)
                {
                    menu.addAction(&copyElementAction_);
                }
                if (containsMimeData)
                {
                    menu.addAction(&pasteElementAction_);
                }
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: editabletableview::addImportExportActionsForContextMenu()
    //-----------------------------------------------------------------------------
    void EditableTableView::AddImportExportCsvActionsForContextMenu(QMenu& menu)
    {
        if (importExportAllowed())
        {
            menu.addSeparator();
            menu.addAction(&_ImportFromCsvAction);
            menu.addAction(&_ExportToCsvAction);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::AddImportExportExcelActionsForContextMenu()
    // Date: 02.09.2026
    // Adds Excel import/export entries when import/export is enabled for this view.
    //-----------------------------------------------------------------------------
    void EditableTableView::AddImportExportExcelActionsForContextMenu(QMenu& menu)
    {
        if (importExportAllowed())
        {
            menu.addSeparator();
            menu.addAction(&_ImportFromExcelAction);
            menu.addAction(&_ExportToExcelAction);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::SetDefaultExcelExportPath()
    // Changed: 03.09.2026 — Renamed from setDefaultExcelExportPath (PascalCase).
    // Date: 02.09.2026
    // Stores the default absolute path for the Excel export save dialog.
    //-----------------------------------------------------------------------------
    void EditableTableView::SetDefaultExcelExportPath(QString const& path)
    {
        _DefaultExcelExportPath = path;
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::SetExcelSheetName()
    // Date: 09.09.2026
    // Stores the worksheet name for multi-sheet Export.xlsx merge import/export.
    //-----------------------------------------------------------------------------
    void EditableTableView::SetExcelSheetName(QString const& sheetName)
    {
        _ExcelSheetName = sheetName;
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::SetComponentVlnv()
    // Date: 09.09.2026
    // Stores component VLNV for the shared Excel export success Metro Message.
    //-----------------------------------------------------------------------------
    void EditableTableView::SetComponentVlnv(QString const& componentVlnv)
    {
        _ComponentVlnv = componentVlnv;
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::SanitizeExcelSheetName()
    // Date: 09.09.2026
    // Replaces spaces with '_' so sheet names match Component Editor tree labels.
    //-----------------------------------------------------------------------------
    QString EditableTableView::SanitizeExcelSheetName(QString const& label)
    {
        QString sheetName = label;
        sheetName.replace(QLatin1Char(' '), QLatin1Char('_'));
        // Excel sheet name max length is 31. Added: 09.09.2026
        if (sheetName.size() > 31)
        {
            sheetName = sheetName.left(31);
        }
        return sheetName;
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::EnsureExcelSheet()
    // Date: 09.09.2026
    // Select existing sheet (replace via delete+add) or create/rename for write/read.
    //-----------------------------------------------------------------------------
    bool EditableTableView::EnsureExcelSheet(QXlsx::Document& xlsx, QString const& sheetName)
    {
        if (sheetName.isEmpty())
        {
            return true;
        }

        QStringList const names = xlsx.sheetNames();
        if (names.contains(sheetName))
        {
            // QXlsx cannot delete the only sheet; use a temp rename when needed. Changed: 09.09.2026
            if (names.size() == 1)
            {
                QString const tempName = sheetName + QStringLiteral("__tmp");
                if (!xlsx.renameSheet(sheetName, tempName))
                {
                    return false;
                }
                if (!xlsx.addSheet(sheetName))
                {
                    xlsx.renameSheet(tempName, sheetName);
                    return false;
                }
                xlsx.deleteSheet(tempName);
                return xlsx.selectSheet(sheetName);
            }

            xlsx.deleteSheet(sheetName);
            if (!xlsx.addSheet(sheetName))
            {
                return false;
            }
            return xlsx.selectSheet(sheetName);
        }

        if (names.size() == 1 && names.first() == QStringLiteral("Sheet1"))
        {
            // New workbook: rename the default empty sheet. Added: 09.09.2026
            if (!xlsx.renameSheet(QStringLiteral("Sheet1"), sheetName))
            {
                return false;
            }
            return xlsx.selectSheet(sheetName);
        }

        if (!xlsx.addSheet(sheetName))
        {
            return false;
        }
        return xlsx.selectSheet(sheetName);
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::SelectImportExportFilePath()
    // Date: 03.09.2026
    // Non-native QFileDialog with QSettings geometry so CSV/Excel dialogs reopen at last size.
    // Changed: 03.09.2026 — Nav buttons get large standardIcon pixmaps (32px) + matching fixedSize.
    // Changed: 13.09.2026 — Windows native file dialog; Linux Qt dialog, nav icons, geometry.
    //-----------------------------------------------------------------------------
    QString EditableTableView::SelectImportExportFilePath(QString const& caption, QString const& defaultPath,
        QString const& filter, QFileDialog::AcceptMode acceptMode)
    {
        QFileDialog dialog(this, caption);
        dialog.setNameFilter(filter);
        dialog.setAcceptMode(acceptMode);
        dialog.setFileMode(acceptMode == QFileDialog::AcceptSave
            ? QFileDialog::AnyFile
            : QFileDialog::ExistingFile);
        // Changed: 13.09.2026 — Windows native file dialog; Linux Qt dialog with nav icons.
        AL_UI::AwmFileDialog::ApplyPlatformPolicy(dialog);

        if (!defaultPath.isEmpty())
        {
            const QFileInfo fileInfo(defaultPath);
            if (fileInfo.isDir())
            {
                dialog.setDirectory(defaultPath);
            }
            else
            {
                dialog.setDirectory(fileInfo.absolutePath());
                if (!fileInfo.fileName().isEmpty())
                {
                    dialog.selectFile(fileInfo.fileName());
                }
            }
        }

#ifndef Q_OS_WIN
        // Shared key for all EditableTableView CSV/Excel import/export dialogs. Added: 03.09.2026
        // Changed: 13.09.2026 — Geometry persist applies only to the Linux Qt dialog.
        static const QString geometrySettingsKey =
            QStringLiteral("Dialog/EditableTableView/ImportExportFile/geometry");
        const QByteArray savedGeometry = QSettings().value(geometrySettingsKey).toByteArray();
        if (!savedGeometry.isEmpty())
        {
            dialog.restoreGeometry(savedGeometry);
        }
#endif

        const int dialogResult = dialog.exec();
#ifndef Q_OS_WIN
        // Persist size even when cancelled so a resized-then-cancelled dialog is remembered.
        QSettings().setValue(geometrySettingsKey, dialog.saveGeometry());
#endif

        if (dialogResult != QDialog::Accepted)
        {
            return QString();
        }

        const QStringList selectedFiles = dialog.selectedFiles();
        return selectedFiles.isEmpty() ? QString() : selectedFiles.first();
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::OnImportFromExcel()
    // Date: 02.09.2026
    // Opens/loads an .xlsx file then delegates model fill to ImportModelFromExcel().
    // Changed: 03.09.2026 — Open dialog default is Excel path (not Parameters.csv).
    // Changed: 03.09.2026 — Metro warning, Progress, clear-and-replace, done Message.
    // Changed: 09.09.2026 — Select multi-sheet worksheet via _ExcelSheetName when set.
    // Changed: 10.09.2026 — Load QXlsx Document inside Progress (not before Confirm/Progress).
    //-----------------------------------------------------------------------------
    void EditableTableView::OnImportFromExcel(const QString& filePath)
    {
        QString target(filePath);

        if (filePath.isEmpty())
        {
            // Prefer Excel default; fall back to CSV dir + Export.xlsx. Changed: 09.09.2026
            QString defaultPath = _DefaultExcelExportPath;
            if (defaultPath.isEmpty() && !_DefaultCsvExportPath.isEmpty())
            {
                QFileInfo fileInfo(_DefaultCsvExportPath);
                defaultPath = fileInfo.absolutePath() + QStringLiteral("/Export.xlsx");
            }

            // Changed: 03.09.2026 — Persist dialog geometry via SelectImportExportFilePath.
            target = SelectImportExportFilePath(tr("Open file"), defaultPath,
                tr("Excel files (*.xlsx)"), QFileDialog::AcceptOpen);
        }

        if (target.isEmpty())
        {
            return;
        }

        if (!ConfirmImportReplace(QStringLiteral("Excel")))
        {
            return;
        }

        // Changed: 10.09.2026 — Load/sheet errors raised after Progress closes.
        bool loadOk = true;
        bool sheetOk = true;
        QString sheetNameUsed;

        // Changed: 10.09.2026 — Skip success Message when Break stopped import.
        if (RunImportWithProgress([this, target, &loadOk, &sheetOk, &sheetNameUsed](MetroProgressController* progress) {
            if (progress)
            {
                progress->SetMessage(QStringLiteral("Loading Excel..."));
                QApplication::processEvents(QEventLoop::ExcludeUserInputEvents);
            }

            // Document is non-copyable/non-movable; allocate on the heap. Added: 03.09.2026
            auto xlsxPtr = std::make_shared<QXlsx::Document>(target);
            if (!xlsxPtr->load())
            {
                loadOk = false;
                return;
            }

            QString const sheetName = SanitizeExcelSheetName(_ExcelSheetName);
            sheetNameUsed = sheetName;
            if (!sheetName.isEmpty())
            {
                if (!xlsxPtr->selectSheet(sheetName))
                {
                    sheetOk = false;
                    return;
                }
            }

            ImportModelFromExcel(*xlsxPtr, progress);
        }, QStringLiteral("Import from Excel")))
        {
            if (!loadOk)
            {
                MetroMessageDialog::ShowError(this, tr("Error opening file"),
                    tr("Could not open file %1 for reading").arg(target));
                return;
            }
            if (!sheetOk)
            {
                MetroMessageDialog::ShowError(this, tr("Error opening file"),
                    tr("Could not find sheet \"%1\" in file %2").arg(sheetNameUsed, target));
                return;
            }
            ShowImportCompletedMessage(target);
        }
        else if (!loadOk)
        {
            MetroMessageDialog::ShowError(this, tr("Error opening file"),
                tr("Could not open file %1 for reading").arg(target));
        }
        else if (!sheetOk)
        {
            MetroMessageDialog::ShowError(this, tr("Error opening file"),
                tr("Could not find sheet \"%1\" in file %2").arg(sheetNameUsed, target));
        }
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::OnExportToExcel()
    // Date: 02.09.2026
    // Creates a Document via ExportModelToExcel() then saveAs to the chosen path.
    // Changed: 03.09.2026 — Metro Progress while writing; done Message only if saveAs succeeds.
    // Changed: 09.09.2026 — Merge into Export.xlsx: load existing file, replace named sheet only.
    //-----------------------------------------------------------------------------
    void EditableTableView::OnExportToExcel(const QString& filePath)
    {
        QString target(filePath);

        if (filePath.isEmpty())
        {
            QString defaultPath = _DefaultExcelExportPath;
            if (defaultPath.isEmpty() && !_DefaultCsvExportPath.isEmpty())
            {
                QFileInfo fileInfo(_DefaultCsvExportPath);
                defaultPath = fileInfo.absolutePath() + QStringLiteral("/Export.xlsx");
            }

            // Changed: 03.09.2026 — Persist dialog geometry via SelectImportExportFilePath.
            target = SelectImportExportFilePath(tr("Set name and location for Excel file"),
                defaultPath.isEmpty() ? _DefaultCsvExportPath : defaultPath,
                tr("Excel files (*.xlsx)"), QFileDialog::AcceptSave);
        }

        if (target.isEmpty())
        {
            return;
        }

        if (!target.endsWith(QStringLiteral(".xlsx"), Qt::CaseInsensitive))
        {
            target += QStringLiteral(".xlsx");
        }

        bool saved = false;
        QString ensureError;
        RunExportWithProgress([this, target, &saved, &ensureError](MetroProgressController* progress) {
            QXlsx::Document xlsx(target);
            if (QFile::exists(target))
            {
                if (!xlsx.load())
                {
                    ensureError = tr("Could not open file %1 for writing").arg(target);
                    return;
                }
            }

            QString const sheetName = SanitizeExcelSheetName(_ExcelSheetName);
            if (!sheetName.isEmpty())
            {
                if (!EnsureExcelSheet(xlsx, sheetName))
                {
                    ensureError = tr("Could not create or select sheet \"%1\"").arg(sheetName);
                    return;
                }
            }

            ExportModelToExcel(xlsx, progress);
            saved = xlsx.saveAs(target);
        }, QStringLiteral("Export to Excel"));

        if (!ensureError.isEmpty())
        {
            MetroMessageDialog::ShowError(this, tr("Error exporting file"), ensureError);
            return;
        }

        if (!saved)
        {
            MetroMessageDialog::ShowError(this, tr("Error exporting file"),
                tr("Could not open file %1 for writing").arg(target));
            return;
        }

        ShowExportCompletedMessage(target);
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::ImportModelFromExcel()
    // Date: 02.09.2026
    // Changed: 03.09.2026 — Accept optional progress controller (unused in stub).
    // Stub; subclasses override to read the loaded Document into the table model.
    //-----------------------------------------------------------------------------
    void EditableTableView::ImportModelFromExcel(QXlsx::Document& xlsx,
        MetroProgressController* progress)
    {
        Q_UNUSED(xlsx);
        Q_UNUSED(progress);
        qDebug() << "[EditableTableView] ImportModelFromExcel stub — not implemented for this view";
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::ExportModelToExcel()
    // Date: 02.09.2026
    // Changed: 03.09.2026 — Accept optional progress controller (unused in stub).
    // Stub; subclasses override to write the table model into the Document.
    //-----------------------------------------------------------------------------
    void EditableTableView::ExportModelToExcel(QXlsx::Document& xlsx,
        MetroProgressController* progress)
    {
        Q_UNUSED(xlsx);
        Q_UNUSED(progress);
        qDebug() << "[EditableTableView] ExportModelToExcel stub — not implemented for this view";
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::eventFilter()
    //-----------------------------------------------------------------------------
    bool EditableTableView::eventFilter(QObject* target, QEvent* event)
    {
        if (event->type() == QEvent::Paint)
        {
            QAbstractButton* cornerButton = qobject_cast<QAbstractButton*>(target);
            if (cornerButton)
            {
                // paint by hand (borrowed from QTableCornerButton)
                QStyleOptionHeader opt;
                opt.initFrom(cornerButton);

                QStyle::State styleState = QStyle::State_None;

                if (cornerButton->isEnabled())
                {
                    styleState |= QStyle::State_Enabled;
                }
                if (cornerButton->isActiveWindow())
                {
                    styleState |= QStyle::State_Active;
                }
                if (cornerButton->isDown())
                {
                    styleState |= QStyle::State_Sunken;
                }

                opt.state = styleState;
                opt.rect = cornerButton->rect();
                opt.text = cornerButton->text();
                opt.textAlignment = Qt::AlignCenter;
                opt.fontMetrics = horizontalHeader()->fontMetrics();
                opt.position = QStyleOptionHeader::OnlyOneSection;

                QStylePainter painter(cornerButton);
                painter.drawControl(QStyle::CE_Header, opt);
                return true;
            }
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::onAddAction()
    //-----------------------------------------------------------------------------
    void EditableTableView::onAddAction()
    {
	    QModelIndexList indexes = selectedIndexes();
	    QModelIndex posToAdd;

        QSortFilterProxyModel* sortProxy = dynamic_cast<QSortFilterProxyModel*>(model());

	    if (!indexes.isEmpty())
        {
		    std::sort(indexes.begin(), indexes.end());
		    posToAdd = indexes.first();

		    if (sortProxy)
            {
			    posToAdd = sortProxy->mapToSource(posToAdd);
		    }
	    }
    
        int rowsToAdd = qMax(1, countRows(indexes));
	    for (int i = 0; i < rowsToAdd; ++i)
        {
		    // Changed: 14.10.2026 — Emit signalAddItem after the EditableTableView signal rename.
		    emit signalAddItem(posToAdd);
	    }
   
        QModelIndex firstCreatedIndex;
        int nameColumn = NAME_COLUMN;
        if (posToAdd.isValid() && (posToAdd.sibling(posToAdd.row(), NAME_COLUMN).flags() & Qt::ItemIsEditable) == 0)
        {
            nameColumn++;
        }

        if (posToAdd.isValid())
        {
            firstCreatedIndex = posToAdd.sibling(posToAdd.row(), nameColumn); 
            if (sortProxy)
            {
                firstCreatedIndex = sortProxy->mapFromSource(firstCreatedIndex);
            }
        }
        else
        {
            firstCreatedIndex = model()->index(model()->rowCount() - 1, nameColumn);
            if (sortProxy)
            {
                QModelIndex indexOnLastRow = sortProxy->sourceModel()->index(model()->rowCount() - 1, nameColumn);
                firstCreatedIndex = sortProxy->mapFromSource(indexOnLastRow);
            }
        }

        clearSelection();
        setCurrentIndex(firstCreatedIndex);
    }

    #ifdef __AL_AWM_MODIFY__
    void EditableTableView::slotCopyAndPasteTheseItemsAction()
    {
        ALOGD("");
    }

    //-----
    // Function: EditableTableView::slotImportFromRtlAction()
    // Changed: 09.09.2026 — Emit signal so PortsEditor can open MetroImportFromRtlDialog.
    //-----
    void EditableTableView::slotImportFromRtlAction()
    {
        emit signalImportFromRtlAction(selectedIndexes());
    }
    #endif

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::onRemoveAction()
    //-----------------------------------------------------------------------------
    void EditableTableView::onRemoveAction()
    {
        QModelIndexList indexes = selectedIndexes();
        if (indexes.isEmpty())
        {
            return;
        }

        QApplication::setOverrideCursor(Qt::WaitCursor);

        std::sort(indexes.begin(), indexes.end());
        int rowCount = qMax(1, countRows(indexes));

        // Remove as many rows as wanted.
        QSortFilterProxyModel* sortProxy = dynamic_cast<QSortFilterProxyModel*>(model());

        for (int i = 0; i < rowCount; ++i)
        {
            QModelIndex index = indexes.first();
            if (sortProxy != 0)
            {
                index = sortProxy->mapToSource(index);
            }

            // Changed: 14.10.2026 — Emit signalRemoveItem after the EditableTableView signal rename.
            emit signalRemoveItem(index);
        }

        clearSelection();
        setCurrentIndex(QModelIndex());

        QApplication::restoreOverrideCursor();
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::slotRemoveAllRows()
    // Date: 03.09.2026
    // Changed: 10.09.2026 — Warn, then bulk-clear under Metro Busy (not per-row Progress).
    // Warn, then remove every source-model row under Busy.
    //-----------------------------------------------------------------------------
    void EditableTableView::slotRemoveAllRows()
    {
        if (CountSourceModelRows() <= 0)
        {
            return;
        }

        if (!ConfirmRemoveAllRows())
        {
            return;
        }

        RunRemoveAllWithProgress();
    }

    //-----------------------------------------------------------------------------
    // Function: editabletableview::onCutAction()
    //-----------------------------------------------------------------------------
    void EditableTableView::onCutAction()
    {
        QModelIndexList indexes = selectedIndexes();
        if (indexes.isEmpty())
        {
            return;
        }

        QApplication::setOverrideCursor(Qt::WaitCursor);

        std::sort(indexes.begin(), indexes.end());
        int lastColumn = indexes.last().column();

        QString copyText;

        for (QModelIndex const& index : indexes)
        {
            copyText.append(index.data(Qt::EditRole).toString());

            model()->setData(index, QVariant(), Qt::EditRole);

            if (index.column() < lastColumn)
            {
                copyText.append("\t");
            }
            else
            {
                copyText.append("\n");
            }
        }

        QApplication::clipboard()->setText(copyText);
        QApplication::restoreOverrideCursor();
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::setItemsDraggable()
    //-----------------------------------------------------------------------------
    void EditableTableView::setItemsDraggable(bool draggable)
    {
	    itemsDraggable_ = draggable;
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::onCopyAction()
    //-----------------------------------------------------------------------------
    void EditableTableView::onCopyAction()
    {
	    // if nothing was selected then don't copy anything
	    if (!currentIndex().isValid())
        {
		    return;
	    }

	    QApplication::setOverrideCursor(Qt::WaitCursor);

	    QModelIndexList indexes = selectedIndexes();
        std::sort(indexes.begin(), indexes.end());

        int lastColumn = indexes.last().column();
    
        QString copyText;
        for (QModelIndex const& sourceIndex : indexes)
        {
            copyText.append(sourceIndex.data(Qt::EditRole).toString());

            if (sourceIndex.column() < lastColumn)
            {
                copyText.append("\t");
            }
            else
            {
                copyText.append("\n");
            }
        }
	
	    QApplication::clipboard()->setText(copyText);
	    QApplication::restoreOverrideCursor();
    }

    // Changed: 30.10.2026 — One clipboard cell fills every selected editable cell.
    // A single selection or a multi-cell clipboard still pastes the block from the first cell.
    //-----------------------------------------------------------------------------
    // Function: EditableTableView::onPasteAction()
    //-----------------------------------------------------------------------------
    void EditableTableView::onPasteAction()
    {
	    QApplication::setOverrideCursor(Qt::WaitCursor);

	    // find the highest row to start adding to
	    QModelIndexList indexes = selectedIndexes();
	    QModelIndex posToPaste;
	    if (!indexes.isEmpty())
        {
            std::sort(indexes.begin(), indexes.end());
		    posToPaste = indexes.first();
	    }

	    int targetRow = posToPaste.row();
	    int startColumn = posToPaste.column();
    
        QString textType = QStringLiteral("plain");
        QString pasteText = QApplication::clipboard()->text(textType);

	    // Split the string from clip board into rows.
    #if (QT_VERSION >= QT_VERSION_CHECK(5, 11, 0))	
	    QStringList rowsToAdd = pasteText.split("\n", Qt::SkipEmptyParts);
    #else	
        QStringList rowsToAdd = pasteText.split("\n", QString::SkipEmptyParts);     //. not surported Qt5.11. 부터 지원
    #endif	

        bool useDynamicSorting = false;
        QSortFilterProxyModel* proxyModel = qobject_cast<QSortFilterProxyModel*>(model());
        if (proxyModel)
        {
            useDynamicSorting = proxyModel->dynamicSortFilter();
            proxyModel->setDynamicSortFilter(false);
        }

        // Changed: 30.10.2026 — Fill every selected editable cell when the clipboard is one cell.
        // One selected cell, or a clipboard with several cells, keeps the block paste below.
        const bool singleCellClipboard = rowsToAdd.size() == 1 && !rowsToAdd.first().contains(QLatin1Char('\t'));
        if (singleCellClipboard && indexes.size() > 1)
        {
            // Value copied from one cell, applied to each selected cell. Added: 30.10.2026
            QString cellValue = rowsToAdd.first();
            for (QModelIndex const& itemToSet : indexes)
            {
                if (!itemToSet.isValid() || !(model()->flags(itemToSet) & Qt::ItemIsEditable))
                {
                    continue;
                }

                QString valueToSet = cellValue;
                if (itemToSet.column() == NAME_COLUMN && valueToSet.size() > 0)
                {
                    valueToSet = getUniqueName(valueToSet);
                }

                model()->setData(itemToSet, valueToSet, Qt::EditRole);
            }
        }
        else
        {
	        for (QString const& row : rowsToAdd)
            {
		        // New row starts always on same column.
		        int targetColumn = qMax(0, startColumn);

		        // Split the row into columns.
		        QStringList columnsToAdd = row.split("\t");
		        for (QString column : columnsToAdd)
                {
			        QModelIndex itemToSet = model()->index(targetRow, targetColumn, QModelIndex());
			        if (itemToSet.isValid())
                    {
                        // Check for name conflicts.   
                        if (targetColumn == NAME_COLUMN && column.size() > 0)
                        {
                            column = getUniqueName(column);
                        }

                        model()->setData(itemToSet, column, Qt::EditRole);
			        }

			        targetColumn++;
		        }
		
		        if (targetRow >= 0)
                {
			        targetRow++;
		        }
	        }
        }

        if (proxyModel)
        {
            proxyModel->setDynamicSortFilter(useDynamicSorting);
        }

	    QApplication::restoreOverrideCursor();
    }

    //-----------------------------------------------------------------------------
    // Function: editabletableview::onCopyElementAction()
    //-----------------------------------------------------------------------------
    void EditableTableView::onCopyElementAction()
    {
        // if nothing was selected then don't copy anything
        if (!currentIndex().isValid())
        {
            return;
        }

        QApplication::setOverrideCursor(Qt::WaitCursor);

        QModelIndexList indexList = selectedIndexes();
        std::sort(indexList.begin(), indexList.end());

        QSortFilterProxyModel* sortProxy = dynamic_cast<QSortFilterProxyModel*>(model());

        QVector<int> usedRows;

        QModelIndexList singleRowIndexList;
        for (int i = 0; i < indexList.size(); i++)
        {
            QModelIndex index = indexList.at(i);

            if (sortProxy != 0)
            {
                index = sortProxy->mapToSource(index);
            }

            if (!usedRows.contains(index.row()))
            {
                usedRows.append(index.row());
                singleRowIndexList.append(index);
            }
        }

        emit copyRows(singleRowIndexList);

        QApplication::restoreOverrideCursor();
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::onClearAction()
    //-----------------------------------------------------------------------------
    void EditableTableView::onClearAction()
    {	
	    QModelIndexList indexes = selectedIndexes();

	    // clear the contents of each cell
	    for (QModelIndex const& index : indexes)
        {
		    model()->setData(index, QVariant(), Qt::EditRole);
	    }
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::OnExportToCsv()
    // Changed: 03.09.2026 — Renamed from onCSVExport; opens file then calls ExportModelToCsv().
    // Changed: 03.09.2026 — Metro Progress while writing; done Message after a successful open+write.
    //-----------------------------------------------------------------------------
    void EditableTableView::OnExportToCsv(const QString& filePath)
    {
	    QString target(filePath);

	    if (filePath.isEmpty())
        {
            // Changed: 03.09.2026 — Persist dialog geometry via SelectImportExportFilePath.
		    target = SelectImportExportFilePath(tr("Set name and location for csv-file"),
			    _DefaultCsvExportPath, tr("csv-files (*.csv)"), QFileDialog::AcceptSave);
	    }

	    if (target.isEmpty())
        {
		    return;
	    }

	    QFile file(target);

	    // if file can not be opened 
	    if (!file.open(QIODevice::Truncate | QIODevice::WriteOnly))
        {
		    MetroMessageDialog::ShowError(this, tr("Error opening file"), tr("Could not open file %1 for writing").arg(target));
		    return;
	    }

        RunExportWithProgress([this, &file](MetroProgressController* progress) {
            QTextStream stream(&file);
            ExportModelToCsv(stream, progress);
            file.close();
        }, QStringLiteral("Export to CSV"));

        ShowExportCompletedMessage(target);
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::ExportModelToCsv()
    // Date: 03.09.2026
    // Writes all model columns as ';' separated CSV (header + data rows).
    // Changed: 03.09.2026 — Report determinate % per data row.
    //-----------------------------------------------------------------------------
    void EditableTableView::ExportModelToCsv(QTextStream& stream, MetroProgressController* progress)
    {
	    int columnCount = model()->columnCount(QModelIndex());
	    int rowCount = model()->rowCount(QModelIndex());

	    // write the headers
	    for (int i = 0; i < columnCount; i++)
        {
		    stream << model()->headerData(i, Qt::Horizontal, Qt::DisplayRole).toString().simplified() << ";";
	    }
    #if (QT_VERSION >= QT_VERSION_CHECK(5, 14, 0))	
	    stream << Qt::endl;
    #else	
        stream << endl;    //. not surported Qt.5.14 부터 지원
    #endif	

	    // write each row
	    for (int row = 0; row < rowCount; row++)
        {	
		    // write each column
		    for (int column = 0; column < columnCount; column++)
            {
			    QModelIndex index = model()->index(row, column, QModelIndex());
                QString data = index.data(Qt::EditRole).toString();

                if (data.isEmpty())
                {
                    data = index.data(Qt::DisplayRole).toString();
                }

                bool multiline = data.contains(QStringLiteral("\n"));

    #ifdef __AL_AWM_MODIFY__
                /*
                  See Sample code as below :
                    
                        QString line = ";;;;;";
                        QStringList items = line.split(";");
                        qDebug() << items.count();

                        Result: 6        << not 5.

                   Because line.split function  parse after last ';',  Last ';' shound not insert!!
                */
                if (column == (columnCount - 1)) {
                    if (multiline)
                    {
                        stream << "\"" << data << "\"";
                    }
                    else
                    {
                        stream << data;
                    }
                }
                else {
                    if (multiline)
                    {
                        stream << "\"" << data << "\"" << ";";
                    }
                    else
                    {
                        stream << data << ";";
                    }
                }
    #else

                if (multiline)
                {
                    stream << "\"" << data << "\"" << ";";
                }
                else
                {
                    stream << data << ";";
                }
    #endif

			
		    }

    #if (QT_VERSION >= QT_VERSION_CHECK(5, 14, 0))
		    stream << Qt::endl;
    #else		
            stream << endl;    //. not surported Qt.5.14 부터 지원
    #endif
            ReportImportProgress(progress, row + 1, rowCount,
                QStringLiteral("Exporting"), ProgressItemName(model(), row));
	    }
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::OnImportFromCsv()
    // Changed: 03.09.2026 — Renamed from onCSVImport; opens file then calls ImportModelFromCsv().
    // Changed: 03.09.2026 — Metro warning, Progress, clear-and-replace, done Message.
    //-----------------------------------------------------------------------------
    void EditableTableView::OnImportFromCsv(const QString& filePath)
    {
	    QString target(filePath);
	
	    if (filePath.isEmpty())
        {
            // Changed: 03.09.2026 — Persist dialog geometry via SelectImportExportFilePath.
		    target = SelectImportExportFilePath(tr("Open file"), _DefaultCsvExportPath,
                tr("csv-files (*.csv)"), QFileDialog::AcceptOpen);
	    }

	    if (target.isEmpty())
        {
		    return;
	    }
	
	    QFile file(target);

	    // if file can not be opened 
	    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        {
		    MetroMessageDialog::ShowError(this, tr("Error opening file"), tr("Could not open file %1 for reading").arg(target));
		    return;
	    }

        // Changed: 03.09.2026 — Warn, clear existing rows, show Progress, then import.
        if (!ConfirmImportReplace(QStringLiteral("CSV")))
        {
            file.close();
            return;
        }

        // Keep file contents for the deferred Progress tick. Added: 03.09.2026
        const QString csvText = QString::fromUtf8(file.readAll());
        file.close();

        // Changed: 10.09.2026 — Skip success Message when Break stopped import.
        if (RunImportWithProgress([this, csvText](MetroProgressController* progress) {
            QString mutableText = csvText;
            QTextStream stream(&mutableText, QIODevice::ReadOnly);
            ImportModelFromCsv(stream, progress);
        }, QStringLiteral("Import from CSV")))
        {
            ShowImportCompletedMessage(target);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::ConfirmImportReplace()
    // Date: 03.09.2026
    // Changed: 03.09.2026 — Red Warning title: "Warning : Import from CSV|Excel".
    // Changed: 03.09.2026 — Single-line title (SetTitleWordWrap(false)).
    // Changed: 14.09.2026 — Confirm via MetroMessageDialog::ShowWarning.
    // Metro Continue/Cancel warning before replacing all table rows.
    //-----------------------------------------------------------------------------
    bool EditableTableView::ConfirmImportReplace(QString const& importSourceLabel)
    {
        QString const title = QStringLiteral("Warning : Import from %1").arg(importSourceLabel);
        QString const message = QStringLiteral(
            "Importing will delete all current table data and replace it with the contents "
            "of the selected file.\n\nDo you want to continue?");

        return MetroMessageDialog::ShowWarning(
            window(),
            title,
            message,
            QStringLiteral("Continue"),
            QStringLiteral("Cancel")) == EMessageDialogResult::Affirmative;
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::ConfirmRemoveAllRows()
    // Date: 03.09.2026
    // Changed: 14.09.2026 — Confirm via MetroMessageDialog::ShowWarning.
    // Metro Continue/Cancel warning before deleting every table row.
    //-----------------------------------------------------------------------------
    bool EditableTableView::ConfirmRemoveAllRows()
    {
        return MetroMessageDialog::ShowWarning(
            window(),
            QStringLiteral("Warning : Remove all rows"),
            QStringLiteral("This will delete all current table data.\n\nDo you want to continue?"),
            QStringLiteral("Continue"),
            QStringLiteral("Cancel")) == EMessageDialogResult::Affirmative;
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::CountSourceModelRows()
    // Date: 03.09.2026
    // Row count of the source model behind an optional sort proxy.
    //-----------------------------------------------------------------------------
    int EditableTableView::CountSourceModelRows() const
    {
        QAbstractItemModel* viewModel = model();
        if (!viewModel)
        {
            return 0;
        }

        QSortFilterProxyModel* proxyModel = qobject_cast<QSortFilterProxyModel*>(viewModel);
        QAbstractItemModel* sourceModel = proxyModel ? proxyModel->sourceModel() : viewModel;
        return sourceModel ? sourceModel->rowCount(QModelIndex()) : 0;
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::ReportImportProgress()
    // Date: 03.09.2026
    // Changed: 03.09.2026 — Optional verb and item name for "Verb name  —  n / N  (p%)".
    // Changed: 03.09.2026 — Two lines: "Verb name" and "n/N   p%" (no parens; one % sign).
    // Changed: 10.09.2026 — Allow user input so Break works; return false when canceled.
    // Changed: 10.09.2026 — Throttle SetMessage/processEvents (every 8 rows or ~50ms).
    // Maps done/total to MetroProgressController (0.0..1.0) and repaints the dialog.
    //-----------------------------------------------------------------------------
    bool EditableTableView::ReportImportProgress(MetroProgressController* progress, int done, int total,
        QString const& statusVerb, QString const& itemName)
    {
        if (!progress)
        {
            return false;
        }

        if (progress->IsCanceled())
        {
            return false;
        }

        // Changed: 10.09.2026 — Avoid per-row processEvents cost on large imports.
        constexpr int kImportProgressThrottleRows = 8;
        constexpr qint64 kImportProgressThrottleMs = 50;
        bool const isFinal = (total > 0 && done >= total) || (total <= 0);
        if (!_ImportProgressThrottleTimer.isValid())
        {
            _ImportProgressThrottleTimer.start();
            _LastImportProgressReportedDone = -1;
        }
        bool const rowDue = (_LastImportProgressReportedDone < 0)
            || ((done - _LastImportProgressReportedDone) >= kImportProgressThrottleRows);
        bool const timeDue = _ImportProgressThrottleTimer.elapsed() >= kImportProgressThrottleMs;
        if (!isFinal && !rowDue && !timeDue)
        {
            return !progress->IsCanceled();
        }
        _LastImportProgressReportedDone = done;
        _ImportProgressThrottleTimer.restart();

        if (total <= 0)
        {
            progress->SetProgress(1.0);
        }
        else
        {
            progress->SetProgress(static_cast<double>(done) / static_cast<double>(total));
        }

        if (!statusVerb.isEmpty())
        {
            QString const namePart = itemName.trimmed().isEmpty()
                ? QStringLiteral("row")
                : itemName.trimmed();
            int percent = 100;
            if (total > 0)
            {
                percent = qRound((100.0 * static_cast<double>(done)) / static_cast<double>(total));
            }
            progress->SetMessage(QStringLiteral("%1 %2\n%3/%4   %5").arg(statusVerb, namePart)
                .arg(done)
                .arg(total)
                .arg(percent)
                + QLatin1Char('%'));
        }

        // Changed: 10.09.2026 — Include user input so Break on Progress can be clicked.
        QApplication::processEvents();
        return !progress->IsCanceled();
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::IsImportProgressCanceled()
    // Date: 10.09.2026
    // Changed: 10.09.2026 — nullptr is not canceled (Remove All / clear without Progress).
    // Subclasses check Break without including MetroProgressDialog.h (incomplete type).
    //-----------------------------------------------------------------------------
    bool EditableTableView::IsImportProgressCanceled(MetroProgressController* progress) const
    {
        return progress != nullptr && progress->IsCanceled();
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::ProgressItemNameColumn()
    // Date: 03.09.2026
    // Default name column for Progress subtitles.
    //-----------------------------------------------------------------------------
    int EditableTableView::ProgressItemNameColumn() const
    {
        return NAME_COLUMN;
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::ProgressItemName()
    // Date: 03.09.2026
    // DisplayRole of ProgressItemNameColumn() for the given row.
    //-----------------------------------------------------------------------------
    QString EditableTableView::ProgressItemName(QAbstractItemModel* model, int row) const
    {
        if (!model || row < 0)
        {
            return QString();
        }

        int const column = ProgressItemNameColumn();
        if (column < 0 || column >= model->columnCount(QModelIndex()))
        {
            return QString();
        }

        return model->index(row, column, QModelIndex()).data(Qt::DisplayRole).toString();
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::ClearAllImportedRows()
    // Date: 03.09.2026
    // Changed: 03.09.2026 — Optional progressOffset/grandTotal for determinate %.
    // Changed: 03.09.2026 — Stop the loop when removeItem does not shrink the model.
    // Changed: 10.09.2026 — Stop clearing when Break is pressed.
    // Changed: 10.09.2026 — Prefer one-shot removeAllItems when a model is connected.
    // Changed: 10.09.2026 — Always try removeAllItems; if rows remain, fall back to
    // per-row removeItem (covers missing slot / partial bulk clear).
    // Removes every source-model row (bulk when possible; else bottom-up removeItem).
    //-----------------------------------------------------------------------------
    void EditableTableView::ClearAllImportedRows(MetroProgressController* progress,
        int progressOffset,
        int progressGrandTotal)
    {
        QAbstractItemModel* viewModel = model();
        if (!viewModel)
        {
            return;
        }

        QSortFilterProxyModel* proxyModel = qobject_cast<QSortFilterProxyModel*>(viewModel);
        QAbstractItemModel* sourceModel = proxyModel ? proxyModel->sourceModel() : viewModel;
        if (!sourceModel)
        {
            return;
        }

        if (IsImportProgressCanceled(progress))
        {
            return;
        }

        // Snapshot clear work units before any model reset. Added: 10.09.2026
        int const rowsBefore = sourceModel->rowCount(QModelIndex());
        if (rowsBefore <= 0)
        {
            return;
        }

        // Changed: 10.09.2026 — Emit bulk clear first; do not rely on receivers() alone.
        emit removeAllItems();

        if (sourceModel->rowCount(QModelIndex()) <= 0)
        {
            if (progressGrandTotal > 0)
            {
                ReportImportProgress(progress, progressOffset + rowsBefore, progressGrandTotal,
                    QStringLiteral("Removing"), QString());
            }
            return;
        }

        // Work units completed while clearing (into optional grand total). Added: 03.09.2026
        // Changed: 10.09.2026 — Fallback when bulk left rows (or no model slot connected).
        int cleared = rowsBefore - sourceModel->rowCount(QModelIndex());
        while (sourceModel->rowCount(QModelIndex()) > 0)
        {
            if (IsImportProgressCanceled(progress))
            {
                break;
            }

            const int lastRow = sourceModel->rowCount(QModelIndex()) - 1;
            // Changed: 03.09.2026 — Stop if removeItem did not shrink the model (locked row).
            const int rowsNow = sourceModel->rowCount(QModelIndex());
            QString const itemName = ProgressItemName(sourceModel, lastRow);
            // Changed: 14.10.2026 — Emit signalRemoveItem after the EditableTableView signal rename.
            emit signalRemoveItem(sourceModel->index(lastRow, 0, QModelIndex()));
            if (sourceModel->rowCount(QModelIndex()) >= rowsNow)
            {
                break;
            }
            ++cleared;
            if (progressGrandTotal > 0)
            {
                if (!ReportImportProgress(progress, progressOffset + cleared, progressGrandTotal,
                    QStringLiteral("Removing"), itemName))
                {
                    break;
                }
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::RunImportWithProgress()
    // Date: 03.09.2026
    // Changed: 03.09.2026 — Paint Progress before blocking clear/import (no singleShot race).
    // Changed: 03.09.2026 — Determinate % via importWork(progress); clear runs inside import.
    // Changed: 03.09.2026 — Title is Import from CSV or Import from Excel.
    // Changed: 09.09.2026 — ContentSideMarginPx=10; done Message removed (caller shows it).
    // Changed: 10.09.2026 — Break button, no WaitCursor; return false when Break stops import.
    // Determinate Progress while importWork clear+fills; caller shows done Message.
    //-----------------------------------------------------------------------------
    bool EditableTableView::RunImportWithProgress(
        std::function<void(MetroProgressController*)> importWork,
        QString const& title)
    {
        MetroDialogSettings progressSettings;
        progressSettings.ColorScheme = EMetroDialogColorScheme::Theme;
        progressSettings.AnimateShow = false;
        progressSettings.AnimateHide = false;
        // Changed: 10.09.2026 — Break stops import without rollback (partial rows may remain).
        progressSettings.NegativeButtonText = QStringLiteral("Break");
        // Changed: 09.09.2026 — Match Export Progress: avoid 25%|50%|25% narrow body.
        progressSettings.ContentSideMarginPx = 10;

        MetroProgressController* controller = MetroProgressDialog::Show(
            window(),
            title,
            QStringLiteral("Importing..."),
            progressSettings);
        // Start at 0%; import reports real clear+row progress. Changed: 03.09.2026
        controller->SetProgress(0.0);
        controller->SetCancelable(true);
        // Changed: 10.09.2026 — Reset Progress UI throttle for this import run.
        _LastImportProgressReportedDone = -1;
        _ImportProgressThrottleTimer.invalidate();

        // Allow Progress window to paint before GUI-thread import work. Added: 03.09.2026
        QApplication::processEvents(QEventLoop::ExcludeUserInputEvents);

        // Changed: 10.09.2026 — Keep arrow cursor so Break remains clickable.
        importWork(controller);

        bool const completed = controller && !controller->IsCanceled();
        if (completed)
        {
            // Ensure the bar reaches 100% before Close. Added: 03.09.2026
            ReportImportProgress(controller, 1, 1);
        }

        if (controller)
        {
            controller->Close();
        }
        return completed;
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::RunExportWithProgress()
    // Date: 03.09.2026
    // Changed: 03.09.2026 — Title is Export to CSV or Export to Excel.
    // Changed: 09.09.2026 — ContentSideMarginPx so Export Progress body uses full card width.
    // Determinate Progress while exportWork writes; caller shows done Message on success.
    //-----------------------------------------------------------------------------
    void EditableTableView::RunExportWithProgress(
        std::function<void(MetroProgressController*)> exportWork,
        QString const& title)
    {
        MetroDialogSettings progressSettings;
        progressSettings.ColorScheme = EMetroDialogColorScheme::Theme;
        progressSettings.AnimateShow = false;
        progressSettings.AnimateHide = false;
        progressSettings.NegativeButtonText = QStringLiteral("Cancel");
        // Changed: 09.09.2026 — Match BusIF export success Message: avoid 25%|50%|25% narrow body.
        progressSettings.ContentSideMarginPx = 10;

        MetroProgressController* controller = MetroProgressDialog::Show(
            window(),
            title,
            QStringLiteral("Exporting..."),
            progressSettings);
        controller->SetProgress(0.0);

        QApplication::processEvents(QEventLoop::ExcludeUserInputEvents);

        QApplication::setOverrideCursor(Qt::WaitCursor);
        exportWork(controller);
        ReportImportProgress(controller, 1, 1);
        QApplication::restoreOverrideCursor();

        if (controller)
        {
            controller->Close();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::RunRemoveAllWithProgress()
    // Date: 03.09.2026
    // Changed: 03.09.2026 — Title Remove All Rows; per-row subtitle via ClearAllImportedRows.
    // Changed: 10.09.2026 — MetroBusyDialog + bulk ClearAllImportedRows; no per-row %.
    // Busy while every source-model row is removed; no done Message.
    //-----------------------------------------------------------------------------
    void EditableTableView::RunRemoveAllWithProgress()
    {
        MetroDialogSettings busySettings;
        busySettings.ColorScheme = EMetroDialogColorScheme::Theme;
        busySettings.AnimateShow = false;
        busySettings.AnimateHide = false;
        busySettings.ContentSideMarginPx = 10;

        MetroProgressController* controller = MetroBusyDialog::ShowBusy(
            window(),
            QStringLiteral("Remove All Rows"),
            QStringLiteral("Removing..."),
            busySettings);

        QApplication::processEvents(QEventLoop::ExcludeUserInputEvents);

        QApplication::setOverrideCursor(Qt::WaitCursor);
        // Changed: 10.09.2026 — Bulk clear; Busy has no cancel / per-row reporting.
        // Changed: 10.09.2026 — Pass Busy controller (nullptr was wrongly treated as canceled).
        ClearAllImportedRows(controller);
        QApplication::restoreOverrideCursor();

        if (controller)
        {
            controller->Close();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::ShowIoCompletedMessage()
    // Date: 09.09.2026
    // Shared wide Affirmative card for Import/Export CSV and Excel completion.
    //-----------------------------------------------------------------------------
    void EditableTableView::ShowIoCompletedMessage(QString const& title,
        QString const& successLine,
        QString const& filePath)
    {
        MetroDialogSettings doneSettings;
        doneSettings.AffirmativeButtonText = QStringLiteral("OK");
        doneSettings.ColorScheme = EMetroDialogColorScheme::Theme;
        doneSettings.AnimateShow = false;
        doneSettings.AnimateHide = false;
        // Full card width so success text stays on one line. Added: 09.09.2026
        doneSettings.ContentSideMarginPx = 10;

        QStringList bodyLines;
        bodyLines << successLine;
        bodyLines << QString(); // blank line between success and VLNV/path.
        if (!_ComponentVlnv.isEmpty())
        {
            bodyLines << _ComponentVlnv;
        }
        if (!filePath.isEmpty())
        {
            bodyLines << filePath;
        }
        if (filePath.endsWith(QStringLiteral(".xlsx"), Qt::CaseInsensitive))
        {
            QString const sheetName = SanitizeExcelSheetName(_ExcelSheetName);
            if (!sheetName.isEmpty())
            {
                bodyLines << sheetName;
            }
        }

        auto* dialog = new MetroMessageDialog(
            nullptr,
            title,
            bodyLines.join(QLatin1Char('\n')),
            EMessageDialogStyle::Affirmative,
            doneSettings);
        dialog->SetTitleWordWrap(false);

        auto* hostWindow = new MetroWidgetDialog(window());
        hostWindow->SetShrinkToHintOnCenter(false);
        hostWindow->SetDialog(dialog);
        hostWindow->CenterOnOwner();
        QObject::connect(dialog, &MetroBaseDialog::signalFinished, hostWindow, &QDialog::accept);
        hostWindow->exec();
        hostWindow->deleteLater();
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::ShowImportCompletedMessage()
    // Date: 09.09.2026
    // Metro Affirmative OK after a successful CSV or Excel import (wide card).
    //-----------------------------------------------------------------------------
    void EditableTableView::ShowImportCompletedMessage(QString const& importedFilePath)
    {
        bool const isExcel = importedFilePath.endsWith(QStringLiteral(".xlsx"), Qt::CaseInsensitive);
        ShowIoCompletedMessage(
            isExcel ? QStringLiteral("Import from Excel") : QStringLiteral("Import from CSV"),
            QStringLiteral("Import completed successfully."),
            importedFilePath);
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::ShowExportCompletedMessage()
    // Date: 03.09.2026
    // Metro Affirmative OK after a successful CSV or Excel export.
    // Changed: 09.09.2026 — Accept exportedFilePath for subclass overrides.
    // Changed: 09.09.2026 — Shared rich Excel dialog (success, blank, VLNV, file, sheet).
    // Changed: 09.09.2026 — CSV and Excel both use ShowIoCompletedMessage (wide card).
    //-----------------------------------------------------------------------------
    void EditableTableView::ShowExportCompletedMessage(QString const& exportedFilePath)
    {
        bool const isExcel = exportedFilePath.endsWith(QStringLiteral(".xlsx"), Qt::CaseInsensitive);
        ShowIoCompletedMessage(
            isExcel ? QStringLiteral("Export to Excel") : QStringLiteral("Export to CSV"),
            QStringLiteral("Export completed successfully."),
            exportedFilePath);
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::ImportModelFromCsv()
    // Date: 03.09.2026
    // Changed: 03.09.2026 — Clear after validate; report clear+row progress.
    // Reads ';' separated CSV (skips header) and appends rows for all model columns.
    //-----------------------------------------------------------------------------
    void EditableTableView::ImportModelFromCsv(QTextStream& stream, MetroProgressController* progress)
    {
	    // read the headers from the file
	    QString headers = stream.readLine();
        Q_UNUSED(headers);

        // the model containing the actual data
	    QAbstractTableModel* targetModel = NULL;
	    QSortFilterProxyModel* proxyModel = qobject_cast<QSortFilterProxyModel*>(model());
	
	    // if view is connected to proxy model
	    if (proxyModel)
        {
		    targetModel = qobject_cast<QAbstractTableModel*>(proxyModel->sourceModel());
	    }
	    // if view is connected directly to actual model
	    else
        {
		    targetModel = qobject_cast<QAbstractTableModel*>(model());
	    }
	    Q_ASSERT(targetModel);

	    int columnCount = targetModel->columnCount(QModelIndex());
        QList<QStringList> rowsToBeAdded;

        // Validate csv first
        while (!stream.atEnd())
        {
            QString line = stream.readLine();
            QStringList items = line.split(";");

            if (items.size() != columnCount)
            {
                MetroMessageDialog::ShowError(this, tr("Error importing file"), tr("Could not import CSV: invalid formatting"));
                return;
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

        // Add data if csv was valid
        int done = clearTotal;
        for (auto const& row : rowsToBeAdded)
        {
            // Changed: 14.10.2026 — Emit signalAddItem after the EditableTableView signal rename.
            emit signalAddItem(QModelIndex());
            int rowCount = targetModel->rowCount(QModelIndex());

            for (int column = 0; column < columnCount; ++column)
            {
                QString item = row.at(column);
                if (item.startsWith(QLatin1Char('"')) && item.endsWith(QLatin1Char('"')))
                {
                    item = item.mid(1, item.length() - 2);
                }

                QModelIndex index = targetModel->index(rowCount - 1, column, QModelIndex());
                targetModel->setData(index, item, Qt::EditRole);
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
    // Function: EditableTableView::SetDefaultCsvExportPath()
    // Changed: 03.09.2026 — Renamed from setDefaultImportExportPath.
    //-----------------------------------------------------------------------------
    void EditableTableView::SetDefaultCsvExportPath(const QString& path)
    {
	    _DefaultCsvExportPath = path;
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::setModel()
    //-----------------------------------------------------------------------------
    void EditableTableView::setModel(QAbstractItemModel* model)
    {
	    // the base class implementation does most of the work
	    QTableView::setModel(model);

	    // contains info on the used font
	    QFontMetrics fMetrics = fontMetrics();

	    // set the widths for the columns
	    int columnCount = model->columnCount(QModelIndex());
	    for (int i = 0; i < columnCount; ++i)
        {
		    // the width required by the contents of the model
		    int contentSize = 0;
            if (fitColumnsToContent_)
            {
                contentSize = sizeHintForColumn(i);
            }

		    // get the header for the section
		    QString headerText = model->headerData(i, Qt::Horizontal, Qt::DisplayRole).toString();
		    // if the header contains several lines
    #if (QT_VERSION >= QT_VERSION_CHECK(5, 11, 0))		
		    QStringList headerLines = headerText.split("\n", Qt::SkipEmptyParts);
    #else		
            QStringList headerLines = headerText.split("\n", QString::SkipEmptyParts);     //. not surported Qt5.11. 부터 지원
    #endif	
		    int headerSize = 0;

		    // find the line that needs most space
		    for (QString const& headerLine : headerLines)
            {
    #if (QT_VERSION >= QT_VERSION_CHECK(5, 11, 0))		
			    headerSize = qMax(headerSize, fMetrics.horizontalAdvance(headerLine));
    #else			
                headerSize = qMax(headerSize, fMetrics.width(headerLine));     //. not surported Qt5.11. 부터 지원
    #endif
		    }
            headerSize += 45;

            // set the width for the column
            setColumnWidth(i, qMax(contentSize, headerSize));
        }
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::setupActions()
    //-----------------------------------------------------------------------------
    void EditableTableView::setupActions()
    {
        QList<QKeySequence> addRowShortcuts;
    #if (QT_VERSION >= QT_VERSION_CHECK(6, 8, 0))
        addRowShortcuts << QKeySequence::InsertLineSeparator << (Qt::SHIFT | Qt::Key_Return);
    #else
        addRowShortcuts << QKeySequence::InsertLineSeparator << Qt::SHIFT + Qt::Key_Return;
    #endif

        addAction(&addAction_);
        addAction_.setToolTip(tr("Add a new row to table"));
        addAction_.setStatusTip(tr("Add a new row to table"));
        addAction_.setShortcuts(addRowShortcuts);
        addAction_.setShortcutContext(Qt::WidgetWithChildrenShortcut);
        connect(&addAction_, SIGNAL(triggered()), this, SLOT(onAddAction()), Qt::UniqueConnection);

    #ifdef __AL_AWM_MODIFY__
        addAction(&_CopyAndPasteTheseItemsAction);
        _CopyAndPasteTheseItemsAction.setToolTip(tr("Add a new row to table"));
        _CopyAndPasteTheseItemsAction.setStatusTip(tr("Add a new row to table"));
        //_CopyAndPasteTheseItemsAction.setShortcuts(addRowShortcuts);
        //_CopyAndPasteTheseItemsAction.setShortcutContext(Qt::WidgetWithChildrenShortcut);
        connect(&_CopyAndPasteTheseItemsAction, SIGNAL(triggered()), this, SLOT(slotCopyAndPasteTheseItemsAction()), Qt::UniqueConnection);
        // Changed: 09.09.2026 — Import from RTL registration moved to PortsView only
        // (avoid showing/enabling the action on other EditableTableView editors).
    #endif

        addAction(&removeAction_);
        removeAction_.setToolTip(tr("Remove a row from the table"));
        removeAction_.setStatusTip(tr("Remove a row from the table"));    
    #if (QT_VERSION >= QT_VERSION_CHECK(6, 8, 0))
        removeAction_.setShortcut(Qt::SHIFT | Qt::Key_Delete);
    #else
        removeAction_.setShortcut(Qt::SHIFT + Qt::Key_Delete);
    #endif
        removeAction_.setShortcutContext(Qt::WidgetWithChildrenShortcut);
        connect(&removeAction_, SIGNAL(triggered()), this, SLOT(onRemoveAction()), Qt::UniqueConnection);

        addAction(&_RemoveAllRowsAction);
        _RemoveAllRowsAction.setToolTip(tr("Remove every row from the table"));
        _RemoveAllRowsAction.setStatusTip(tr("Remove every row from the table"));
        _RemoveAllRowsAction.setShortcutContext(Qt::WidgetWithChildrenShortcut);
        connect(&_RemoveAllRowsAction, SIGNAL(triggered()), this, SLOT(slotRemoveAllRows()), Qt::UniqueConnection);

        addAction(&cutAction_);
        cutAction_.setToolTip(tr("Cut the contents of a cell from the table"));
        cutAction_.setStatusTip(tr("Cut the contents of a cell from the table"));
        cutAction_.setShortcut(QKeySequence::Cut);
        cutAction_.setShortcutContext(Qt::WidgetWithChildrenShortcut);
        connect(&cutAction_, SIGNAL(triggered()), this, SLOT(onCutAction()), Qt::UniqueConnection);

        addAction(&copyAction_);
        copyAction_.setToolTip(tr("Copy the contents of a cell from the table"));
        copyAction_.setStatusTip(tr("Copy the contents of a cell from the table"));
        copyAction_.setShortcut(QKeySequence::Copy);
        copyAction_.setShortcutContext(Qt::WidgetWithChildrenShortcut);
        connect(&copyAction_, SIGNAL(triggered()), this, SLOT(onCopyAction()), Qt::UniqueConnection);

        addAction(&pasteAction_);
        pasteAction_.setToolTip(tr("Paste the contents of a cell to the table"));
        pasteAction_.setStatusTip(tr("Paste the contents of a cell to the table"));
        pasteAction_.setShortcut(QKeySequence::Paste);
        pasteAction_.setShortcutContext(Qt::WidgetWithChildrenShortcut);
        connect(&pasteAction_, SIGNAL(triggered()), this, SLOT(onPasteAction()), Qt::UniqueConnection);

        addAction(&clearAction_);
        clearAction_.setToolTip(tr("Clear the contents of a cell"));
        clearAction_.setStatusTip(tr("Clear the contents of a cell"));
        clearAction_.setShortcut(QKeySequence::Delete);
        clearAction_.setShortcutContext(Qt::WidgetWithChildrenShortcut);
        connect(&clearAction_, SIGNAL(triggered()),	this, SLOT(onClearAction()), Qt::UniqueConnection);

        addAction(&_ImportFromCsvAction);
        _ImportFromCsvAction.setToolTip(tr("Import from CSV"));
        _ImportFromCsvAction.setStatusTip(tr("Import from CSV"));    
        connect(&_ImportFromCsvAction, SIGNAL(triggered()), this, SLOT(OnImportFromCsv()), Qt::UniqueConnection);

        addAction(&_ExportToCsvAction);
        _ExportToCsvAction.setToolTip(tr("Export to CSV"));
        _ExportToCsvAction.setStatusTip(tr("Export to CSV"));
        connect(&_ExportToCsvAction, SIGNAL(triggered()), this, SLOT(OnExportToCsv()), Qt::UniqueConnection);

        addAction(&_ImportFromExcelAction);
        _ImportFromExcelAction.setToolTip(tr("Import table from Excel"));
        _ImportFromExcelAction.setStatusTip(tr("Import table from Excel"));
        connect(&_ImportFromExcelAction, SIGNAL(triggered()), this, SLOT(OnImportFromExcel()), Qt::UniqueConnection);

        addAction(&_ExportToExcelAction);
        _ExportToExcelAction.setToolTip(tr("Export table to Excel"));
        _ExportToExcelAction.setStatusTip(tr("Export table to Excel"));
        connect(&_ExportToExcelAction, SIGNAL(triggered()), this, SLOT(OnExportToExcel()), Qt::UniqueConnection);

        addAction(&copyElementAction_);
        copyElementAction_.setToolTip(tr("Copy a row from the table"));
        copyElementAction_.setStatusTip(tr("Copy a row from the table"));
        connect(&copyElementAction_, SIGNAL(triggered()), this, SLOT(onCopyElementAction()), Qt::UniqueConnection);

        addAction(&pasteElementAction_);
        pasteElementAction_.setToolTip(tr("Paste a row from the table"));
        pasteElementAction_.setStatusTip(tr("Paste a row from the table"));
        connect(&pasteElementAction_, SIGNAL(triggered()), this, SIGNAL(pasteRows()), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::countRows()
    //-----------------------------------------------------------------------------
    int EditableTableView::countRows(QModelIndexList const& indexes)
    {
        if (indexes.empty())
        {
            return 0;
        }

        int rows = 1;

        int previousRow = indexes.first().row();
        for (QModelIndex const& index : indexes)
        {
            if (index.row() != previousRow)
            {
                rows++;
            }

            previousRow = index.row();
        }

        return rows;
    }

    //-----------------------------------------------------------------------------
    // Function: EditableTableView::getUniqueName()
    //-----------------------------------------------------------------------------
    QString EditableTableView::getUniqueName(QString const& original)
    {
        int rowCount = model()->rowCount();

        QString name = original;    
        int trailingNumber = 1;
    
        bool match =  true;
        while (match)
        {
            match = false;        
            for(int row = 0; row < rowCount; row++)
            {
                QModelIndex index = model()->index(row, NAME_COLUMN);
                if (name == index.data(Qt::DisplayRole).toString())
                {
                    match = true;
                    name = original + "_" + QString::number(trailingNumber);
                    trailingNumber++;
                }
            }       
        }
    
        return name;
    }

}; // end of 'namespace AL_UI'
