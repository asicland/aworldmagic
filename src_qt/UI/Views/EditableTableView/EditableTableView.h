//-----------------------------------------------------------------------------
// File: EditableTableView.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Antti Kamppi
// Date: 10.12.2011
//
// Description:
// This view can be used to display contents of a table model and supports adding and removing items.
//-----------------------------------------------------------------------------
#pragma once

#include <UI/BuildOptionsH.h>

namespace QXlsx
{
    class Document;
}

class MetroProgressController;

namespace AL_UI_BASE
{

    //-----------------------------------------------------------------------------
    //! This view can be used to display contents of a table model and supports adding and removing items.
    //-----------------------------------------------------------------------------
    class AL_UI_EXPORT EditableTableView : public QTableView
    {
	    Q_OBJECT

    public:

	    //! The minimum height for the view.
	    static const int MINIMUM_TABLE_HEIGHT = 100;

        //! Number of the column for name.
        static const int NAME_COLUMN = 0; 

	    /*!
         *  The constructor.
	     *
         *      @param [in] parent  Pointer to the owner of this view.
	     */
	    EditableTableView(QWidget *parent);
	
	    /*!
         *  The destructor.
         */
	    virtual ~EditableTableView() = default;

	    /*!
         *  Enable/disable the import/export csv file functionality.
	     *
	     *      @param [in] allow   If true then import/export is enabled.
	     */
	    virtual void setAllowImportExport(bool allow);

        /*!
         *  Checks if import and export are allowed in the table.
         *
         *      @return True, if import and export are allowed, otherwise false.
         */
        bool importExportAllowed() const;

        /*!
         *  Enable / disable the element copying.
         *
         *      @param [in] allow   If true, element copying is allowed.
         */
        void setAllowElementCopying(bool allow);

	    /*!
         *  Set the model class for this view.	 
	     *
	     *      @param [in] model The model displayed by this view.
	     */
	    virtual void setModel(QAbstractItemModel* model);

        /*!
         *  Sets the text visible in the corner button. Both headers must be visible for the text to show.
         *
         *      @param [in] text   The text to set.
         */
        void setCornerButtonText(QString const& text);

        /*!
        *  Sets if the column sizes are fit to content at model load.
        *
        *      @param [in] fit   To fit or not.
        */
        void setFitColumnsToContent(bool fit);

    public slots:

	    /*!
         *  Set the items in the view to be draggable or not.
	     *
	     *      @param [in] draggable   If true the positions of the items can change by dragging.
         */
	    void setItemsDraggable(bool draggable);

	    // Changed: 03.09.2026 — Renamed from onCSVExport; file dialog + QFile open stay here,
	    // model write moved to ExportModelToCsv().
	    /*!
         *  Export table to CSV (file dialog + QFile open). Subclass may override.
         *  Added: 03.09.2026
         *
         *  @param [in] filePath Optional absolute path; empty opens save dialog.
         */
	    virtual void OnExportToCsv(const QString& filePath = QString());

	    // Changed: 03.09.2026 — Renamed from onCSVImport; file dialog + QFile open stay here,
	    // model read moved to ImportModelFromCsv().
	    /*!
         *  Import table from CSV (file dialog + QFile open). Subclass may override.
         *  Added: 03.09.2026
         *
         *  @param [in] filePath Optional absolute path; empty opens file dialog.
         */
	    virtual void OnImportFromCsv(const QString& filePath = QString());

	    // Changed: 03.09.2026 — Renamed from setDefaultImportExportPath to make CSV role explicit.
	    /*!
         *  Set the default absolute path for CSV import/export file dialogs.
         *  Added: 03.09.2026
         *
         *  @param [in] path Absolute path including file name (e.g. .../Parameters.csv).
         */
	    virtual void SetDefaultCsvExportPath(const QString& path);

        // Changed: 03.09.2026 — Renamed from setDefaultExcelExportPath (PascalCase).
        /*!
         *  Set default absolute path for Excel export save dialog.
         *  Added: 02.09.2026
         *
         *  @param [in] path Absolute path including file name (e.g. .../Export.xlsx).
         */
        void SetDefaultExcelExportPath(QString const& path);

        /*!
         *  Set the Excel worksheet name used for multi-sheet Export.xlsx merge.
         *  Added: 09.09.2026
         *
         *  Empty keeps legacy single-sheet (Sheet1) behavior.
         *
         *  @param [in] sheetName Sanitized or raw name (spaces become '_' on use).
         */
        void SetExcelSheetName(QString const& sheetName);

        /*!
         *  Sanitize a tree/UI label into an Excel sheet name (spaces -> '_').
         *  Added: 09.09.2026
         *
         *  @param [in] label Tree text or Port_maps_ prefix fragment.
         *  @return Sheet name safe for QXlsx.
         */
        static QString SanitizeExcelSheetName(QString const& label);

        /*!
         *  Store the component VLNV string shown after Excel export success.
         *  Added: 09.09.2026
         *
         *  @param [in] componentVlnv VLNV as vendor:library:name:version.
         */
        void SetComponentVlnv(QString const& componentVlnv);

	    /*!
         *  Import table from Excel via QXlsx (file dialog + Document load). Subclass may override.
         *  Added: 02.09.2026
         *
         *  @param [in] filePath Optional absolute path; empty opens file dialog.
         */
	    virtual void OnImportFromExcel(const QString& filePath = QString());

	    /*!
         *  Export table to Excel via QXlsx (file dialog + Document saveAs). Subclass may override.
         *  Added: 02.09.2026
         *
         *  @param [in] filePath Optional absolute path; empty opens save dialog.
         */
	    virtual void OnExportToExcel(const QString& filePath = QString());

    signals:

	    // Changed: 14.10.2026 — Renamed from addItem to signalAddItem. Qt addItem methods are unchanged.
	    /*!
         *  A new item should be added to given index.
	     *
	     *      @param [in] index   The position where new item should be added at.
	     */
	    void signalAddItem(const QModelIndex& index);

	    // Changed: 14.10.2026 — Renamed from removeItem to signalRemoveItem. Qt removeItem methods are unchanged.
	    /*!
         *  An item should be removed from the model.
	     * 
	     *  @param [in] index   Identifies the item that should be removed.
	     */
	    void signalRemoveItem(const QModelIndex& index);

        /*!
         *  Every model row should be removed in one bulk operation.
         *  Added: 10.09.2026
         *
         *  Prefer beginResetModel / clear / endResetModel in the connected model.
         *  ClearAllImportedRows emits this when at least one receiver is connected.
         */
        void removeAllItems();

	    /*!
         *  Move item to another position.
	     *
	     *      @param [in] originalPos     Identifies the item that should be moved.
	     *      @param [in] newPos          The new position the item should be moved to.
	     */
	    void moveItem(const QModelIndex& originalPos, const QModelIndex& newPos);

        /*!
         *  Copy the selected rows.
         *
         *      @param [in] indexList   List of selected indexes containing the copied rows.
         */
        void copyRows(QModelIndexList indexList);

        /*!
         *  Paste the copied rows.
         */
        void pasteRows();


        /*!
         *  Copy and Paste Paste the copied rows.
         */
        void signalCopyAndPasteTheseItemsAction(QModelIndexList const& indexList);
        void signalImportFromRtlAction(QModelIndexList const& indexList);

    protected:

	    //! Handler for mouse move events
	    virtual void mouseMoveEvent(QMouseEvent* e);

	    //! Handler for mouse double click events
	    virtual void mouseDoubleClickEvent(QMouseEvent* event);

	    //! Handler for mouse press events
	    virtual void mousePressEvent(QMouseEvent* event);

	    //! Handler for mouse release events
	    virtual void mouseReleaseEvent(QMouseEvent* event);

	    //! Handler for context menu events
	    virtual void contextMenuEvent(QContextMenuEvent* event);
    
        /*!
         *  Adds basic actions for the context menu (add, remove, remove all, clear, cut, copy, paste).
         *
         *      @param [in] menu    Menu containing the actions.
         *      @param [in] index   Index of the item at the context menu event position.
         */
        void addBasicActionsForContextMenu(QMenu& menu, QModelIndex const& index);

        /*!
         *  Add actions for copying and pasting elements to the context menu.
         *
         *      @param [in] menu    Menu containing the actions.
         *      @param [in] index   Index of the item at the context menu event position.
         */
        void addElementCopyActionForContextMenu(QMenu& menu, QModelIndex const& index);

        /*!
         *  Add actions for importing and exporting to the context menu.
         *
         *      @param [in] menu    Menu containing the actions.
         */
        void AddImportExportCsvActionsForContextMenu(QMenu& menu);

        /*!
         *  Add Import/Export Excel actions to the context menu.
         *  Added: 02.09.2026
         *
         *  @param [in] menu The context menu for the actions.
         */
        void AddImportExportExcelActionsForContextMenu(QMenu& menu);

        /*!
         *  Fill the model from an already-loaded Excel document. Base stub logs only.
         *  Added: 02.09.2026
         *  Changed: 03.09.2026 — Optional MetroProgressController for determinate import %.
         *
         *  @param [in,out] xlsx Loaded QXlsx document.
         *  @param [in] progress Optional import progress controller (may be nullptr).
         */
        virtual void ImportModelFromExcel(QXlsx::Document& xlsx,
            MetroProgressController* progress = nullptr);

        /*!
         *  Write the model into an Excel document. Base stub logs only.
         *  Added: 02.09.2026
         *  Changed: 03.09.2026 — Optional MetroProgressController for determinate export %.
         *
         *  @param [in,out] xlsx Document to populate before saveAs.
         *  @param [in] progress Optional export progress controller (may be nullptr).
         */
        virtual void ExportModelToExcel(QXlsx::Document& xlsx,
            MetroProgressController* progress = nullptr);

        /*!
         *  Select or create worksheet named sheetName; replace content by delete+add when present.
         *  Added: 09.09.2026
         *
         *  @param [in,out] xlsx Open document (loaded or new).
         *  @param [in] sheetName Target sheet (already sanitized).
         *  @return True when the named sheet is active for write/read.
         */
        bool EnsureExcelSheet(QXlsx::Document& xlsx, QString const& sheetName);

        /*!
         *  Fill the model from an open CSV text stream. Base writes all columns.
         *  Added: 03.09.2026
         *  Changed: 03.09.2026 — Optional MetroProgressController for determinate import %.
         *
         *  @param [in,out] stream Open text stream positioned after optional caller setup.
         *  @param [in] progress Optional import progress controller (may be nullptr).
         */
        virtual void ImportModelFromCsv(QTextStream& stream,
            MetroProgressController* progress = nullptr);

        /*!
         *  Write the model into an open CSV text stream. Base writes all columns.
         *  Added: 03.09.2026
         *  Changed: 03.09.2026 — Optional MetroProgressController for determinate export %.
         *
         *  @param [in,out] stream Open text stream for writing.
         *  @param [in] progress Optional export progress controller (may be nullptr).
         */
        virtual void ExportModelToCsv(QTextStream& stream,
            MetroProgressController* progress = nullptr);

        /*!
         *  Metro warning before import replace (Continue / Cancel).
         *  Added: 03.09.2026
         *  Changed: 03.09.2026 — Red Warning title includes CSV or Excel source.
         *
         *  @param [in] importSourceLabel Short source name ("CSV" or "Excel").
         *  @return True when the user chooses Continue.
         */
        bool ConfirmImportReplace(QString const& importSourceLabel);

        /*!
         *  Metro warning before removing every table row (Continue / Cancel).
         *  Added: 03.09.2026
         *
         *  @return True when the user chooses Continue.
         */
        bool ConfirmRemoveAllRows();

        /*!
         *  Remove every model row (bulk removeAllItems when connected; else per-row removeItem).
         *  Added: 03.09.2026
         *  Changed: 03.09.2026 — Optional progress reports clear work units into grand total.
         *  Changed: 03.09.2026 — Stop if a row cannot be removed (locked).
         *  Changed: 10.09.2026 — Prefer one-shot removeAllItems; report clear work once.
         *  Changed: 10.09.2026 — Always try removeAllItems; fall back to per-row if rows remain.
         *
         *  @param [in] progress Optional progress controller (may be nullptr).
         *  @param [in] progressOffset Already-completed work units before clear.
         *  @param [in] progressGrandTotal Clear + import work units (0 skips reporting).
         */
        void ClearAllImportedRows(MetroProgressController* progress = nullptr,
            int progressOffset = 0,
            int progressGrandTotal = 0);

        /*!
         *  Show determinate Metro Progress, clear rows, run importWork; no done Message.
         *  Added: 03.09.2026
         *  Changed: 03.09.2026 — Pass MetroProgressController so import reports real %.
         *  Changed: 03.09.2026 — Title is Import from CSV or Import from Excel.
         *  Changed: 09.09.2026 — Completion Message moved to ShowImportCompletedMessage (caller).
         *  Changed: 10.09.2026 — Break button; no WaitCursor; returns false when Break stops import.
         *
         *  @param [in] importWork Callable that fills the empty table; receives progress.
         *  @param [in] title Progress card title.
         *  @return True when import finished without Break; false when Break stopped it.
         */
        bool RunImportWithProgress(std::function<void(MetroProgressController*)> importWork,
            QString const& title);

        /*!
         *  Show determinate Metro Progress, run exportWork, then close Progress.
         *  Added: 03.09.2026
         *  Changed: 03.09.2026 — Title is Export to CSV or Export to Excel.
         *
         *  Does not show the completion Message; caller shows it only after a successful write.
         *
         *  @param [in] exportWork Callable that writes the file; receives progress.
         *  @param [in] title Progress card title.
         */
        void RunExportWithProgress(std::function<void(MetroProgressController*)> exportWork,
            QString const& title);

        /*!
         *  Show Metro Busy and remove every table row in one bulk clear.
         *  Added: 03.09.2026
         *  Changed: 03.09.2026 — Title is Remove All Rows; subtitle lists item and n / N (p%).
         *  Changed: 10.09.2026 — MetroBusyDialog + removeAllItems; no per-row Progress.
         *
         *  Does not show a completion Message.
         */
        void RunRemoveAllWithProgress();

        /*!
         *  Metro Affirmative Message after a successful CSV/Excel export.
         *  Added: 03.09.2026
         *  Changed: 09.09.2026 — Virtual; pass exported path so subclasses can show VLNV/file.
         *  Changed: 09.09.2026 — Shared rich Excel dialog (VLNV, file, sheet); CSV stays short.
         *  Changed: 09.09.2026 — Delegates to ShowIoCompletedMessage (CSV and Excel same width).
         *
         *  @param [in] exportedFilePath Absolute path written by the export (may be empty).
         */
        virtual void ShowExportCompletedMessage(QString const& exportedFilePath);

        /*!
         *  Metro Affirmative Message after a successful CSV/Excel import.
         *  Added: 09.09.2026
         *
         *  Same wide card layout as export (VLNV, file, sheet for .xlsx).
         *
         *  @param [in] importedFilePath Absolute path read by the import.
         */
        void ShowImportCompletedMessage(QString const& importedFilePath);

        /*!
         *  Shared wide Metro Affirmative card for Import/Export completion.
         *  Added: 09.09.2026
         *
         *  Body: success line, blank, optional VLNV, file path, sheet name for .xlsx.
         *
         *  @param [in] title Card title (e.g. Import from Excel).
         *  @param [in] successLine First body line.
         *  @param [in] filePath Absolute path for the body (may be empty).
         */
        void ShowIoCompletedMessage(QString const& title,
            QString const& successLine,
            QString const& filePath);

        /*!
         *  Update Progress bar to done/total and optionally the status message.
         *  Added: 03.09.2026
         *  Changed: 03.09.2026 — Optional verb and item name for the subtitle.
         *  Changed: 03.09.2026 — Two-line subtitle: "Verb name" then "n/N   p%".
         *  Changed: 10.09.2026 — processEvents allows Break; returns false when canceled.
         *  Changed: 10.09.2026 — Throttle UI updates (every N rows / ~50ms) to speed bulk import.
         *
         *  @param [in] progress Progress controller (ignored when nullptr).
         *  @param [in] done Completed work units.
         *  @param [in] total Total work units.
         *  @param [in] statusVerb Empty skips SetMessage (bar only).
         *  @param [in] itemName Row label used when statusVerb is set; empty becomes "row".
         *  @return False when progress is null or Break was pressed; otherwise true.
         */
        bool ReportImportProgress(MetroProgressController* progress, int done, int total,
            QString const& statusVerb = QString(),
            QString const& itemName = QString());

        /*!
         *  True when Break was pressed on a live Progress controller.
         *  Added: 10.09.2026
         *  Changed: 10.09.2026 — nullptr means no Progress (not canceled); only IsCanceled() counts.
         *
         *  @param [in] progress Import Progress controller (may be nullptr).
         */
        bool IsImportProgressCanceled(MetroProgressController* progress) const;

        /*!
         *  Model column used as the Progress subtitle item name.
         *  Added: 03.09.2026
         *
         *  @return Column index (base: NAME_COLUMN).
         */
        virtual int ProgressItemNameColumn() const;

        /*!
         *  DisplayRole text of the progress name column for a row.
         *  Added: 03.09.2026
         *
         *  @param [in] model Table model (view or source).
         *  @param [in] row Row index in that model.
         *  @return Name text, or empty when the cell is missing.
         */
        QString ProgressItemName(QAbstractItemModel* model, int row) const;

        /*!
         *  Source-model row count used for clear progress work units.
         *  Added: 03.09.2026
         *
         *  @return Row count of the source model, or 0.
         */
        int CountSourceModelRows() const;

        /*!
         *  Counts the number of rows in a list of indexes.
         *
         *      @param [in] indexes   The indexes to count.
         *
         *      @return The number of rows in the indexes.
         */
        int countRows(QModelIndexList const& indexes);

        /*!
         *  Handler for intercepting events.
         *
         *      @param [in] target   The target for the event.
         *      @param [in] event    The event to intercept or pass to target.
         *
         *      @return True, if the event is filtered and not passed to target, otherwise false.
         */
        virtual bool eventFilter(QObject* target, QEvent* event);

	    //! The point where mouse was clicked
	    QPoint pressedPoint_;

	    //! Action to add new item
	    QAction addAction_;
#ifdef __AL_AWM_MODIFY__
        QAction _CopyAndPasteTheseItemsAction;
        QAction _ImportFromRtlAction;
#endif

	    //! Action to remove item
	    QAction removeAction_;

        //! Action to remove every table row. Added: 03.09.2026
        QAction _RemoveAllRowsAction;

        //! Action to cut item
        QAction cutAction_;

	    //! Action to copy item
	    QAction copyAction_;

	    //! Action to paste item
	    QAction pasteAction_;

	    //! Action to clear selected cells
	    QAction clearAction_;

private:
	    //! Action to import from CSV. Changed: 03.09.2026 — Renamed from _ImportCsvAction.
	    QAction _ImportFromCsvAction;

	    //! Action to export to CSV. Changed: 03.09.2026 — Renamed from _ExportCsvAction.
	    QAction _ExportToCsvAction;

        //! Action to import from Excel. Added: 02.09.2026
        QAction _ImportFromExcelAction;

        //! Action to export to Excel. Added: 02.09.2026
        QAction _ExportToExcelAction;

protected:
        //! The action to copy an element.
        QAction copyElementAction_;

        //! The action to paste an element.
        QAction pasteElementAction_;

	    //! Specified if the items can be imported/exported to a csv file.
	    bool importExportEnabled_;

        //! Specifies if the elements can be copied / pasted.
        bool elementCopyIsAllowed_;

        /*!
         *  Set up the actions for the context menu
         */
        virtual void setupActions();

    protected slots:

	    //! Handler for add action
	    virtual void onAddAction();
        virtual void slotCopyAndPasteTheseItemsAction();
        virtual void slotImportFromRtlAction();

	    //! Handler for remove action
	    virtual void onRemoveAction();

        /*!
         *  Handler for remove-all-rows action.
         *  Added: 03.09.2026
         */
        void slotRemoveAllRows();

	    //! Handler for copy action.
	    virtual void onCopyAction();

	    //! Handler for paste action
	    virtual void onPasteAction();

	    //! Handler for cell clear action
	    virtual void onClearAction(); 

        //! Handler for cut action.
        virtual void onCutAction();

        /*!
         *  Handler for element copy action.
         */
        virtual void onCopyElementAction();

    private:

	    //! No copying
	    EditableTableView(const EditableTableView& other);
	    EditableTableView& operator=(const EditableTableView& other);



        /*!
         *  Generates a unique name within the table for the item.
         *
         *      @param [in] original     The original name of the item.
         *
         *      @return Unique name for the item.
         */
        QString getUniqueName(QString const& original);

        /*!
         *  Open/save file dialog with persisted size (QSettings geometry).
         *  Added: 03.09.2026
         *  Changed: 13.09.2026 — Windows native dialog; Linux Qt dialog. Geometry is
         *  restored only for the Linux Qt dialog.
         *
         *  Linux uses DontUseNativeDialog so restoreGeometry is reliable. Geometry is
         *  shared across CSV/Excel import/export dialogs for this view.
         *
         *  @param [in] caption     Dialog window title.
         *  @param [in] defaultPath Default directory and/or file name.
         *  @param [in] filter      Name filter (e.g. "csv-files (*.csv)").
         *  @param [in] acceptMode  AcceptOpen or AcceptSave.
         *
         *  @return Selected absolute path, or empty if cancelled.
         */
        QString SelectImportExportFilePath(QString const& caption, QString const& defaultPath,
            QString const& filter, QFileDialog::AcceptMode acceptMode);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

    private:
	    // Changed: 03.09.2026 — Renamed from defImportExportPath_; pairs with SetDefaultCsvExportPath.
	    //! Default absolute path for CSV import/export file dialogs. Added: 03.09.2026
	    QString _DefaultCsvExportPath;

        //! Default absolute path for Excel export save dialog. Added: 02.09.2026
        QString _DefaultExcelExportPath;

        //! Worksheet name for multi-sheet Export.xlsx merge. Added: 09.09.2026
        QString _ExcelSheetName;

        //! Component VLNV for Excel export success Metro Message. Added: 09.09.2026
        QString _ComponentVlnv;

        //! Last done count when Progress UI was refreshed (import throttle). Added: 10.09.2026
        int _LastImportProgressReportedDone = -1;

        //! Elapsed timer for import Progress UI throttle. Added: 10.09.2026
        QElapsedTimer _ImportProgressThrottleTimer;
    
	    //! Specifies if the items in the view can be dragged from position to another.
	    bool itemsDraggable_;

        //! Specifies if the columns sizes are fit to content on model load.
        bool fitColumnsToContent_;
    };

}; // end of 'namespace AL_UI'


