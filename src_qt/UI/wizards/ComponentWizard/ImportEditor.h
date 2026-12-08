//-----------------------------------------------------------------------------
// File: ImportEditor.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Antti Kamppi
// Date: 10.6.2013
//
// Description:
// Used to parse source files and generating IP-XACT packages of them.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>

class MetroProgressController;
class MetroComboBox;

namespace AL_UI
{
    class PortsEditor;
    class FileSelector;

    //-----------------------------------------------------------------------------
    //! Used to parse source files and generating IP-XACT packages of them.
    //-----------------------------------------------------------------------------
    class AL_UI_EXPORT ImportEditor : public QWidget
    {
	    Q_OBJECT

    public:

	    /*!
	     *  The constructor.
	     *
         *      @param [in] component               The component being edited.
         *      @param [in] designInterface	    Pointer to the instance which manages the design.
         *      @param [in] libraryInterface	    Pointer to the instance which manages the library.
	     *      @param [in] parameterFinder         The parameter finder.
	     *      @param [in] expressionFormatter     The expression formatter.
         *      @param [in] busInterface            Interface for accessing bus interfaces.
	     *      @param [in] parent                  The owner of this widget.
	     */
        ImportEditor(QSharedPointer<AL_IPXACTModels::Component> component,
                     AL_KactusAPI::LibraryInterface* designInterface,
                     AL_KactusAPI::LibraryInterface* libraryInterface,
                     QSharedPointer <AL_KactusAPI::ComponentParameterFinder> parameterFinder,
                     QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
                     AL_KactusAPI::BusInterfaceInterface* busInterface,
                     QWidget *parent);
	
	    //! The destructor.
	    ~ImportEditor();

	    /*!
         *  Initialize the combo box to select the top-level vhdl vfile.
	     * 
	     *  Display all available VHDL files and if one was previously selected and still available, keep it as
         *  selected.
	     */
	    void initializeFileSelection();

	    /*!
	     *  Checks the validity of model parameter and port editors.
	     *
	     *      @return False if contents of either editor is not valid.
	     */
	    bool checkEditorValidity() const;

    signals:

	    //! Emitted when the contents of the editors change.
	    void contentChanged();

        //! Emitted when a new component is imported.
        void componentChanged(QSharedPointer<AL_IPXACTModels::Component>);

        /*!
         *  Increase the number of references to the selected parameter.
         *
         *      @param [in] id      The selected parameter.
         */
        void increaseReferences(QString const& id);

        /*!
         *  Decrease the number of references to the selected parameter.
         *
         *      @param [in] id      The selected parameter.
         */
        void decreaseReferences(QString const& id);

    private slots:

        //! Called when a source file has been selected.
        void onFileSelected(QString const& filePath, QString const& absolutePath, QSharedPointer<AL_IPXACTModels::FileSet> fileSet);

        /*!
         * FileSelector selection → absolute path for ImportEditor state.
         * Added: 10.09.2026
         */
        void slotFileSelectedFromSelector(QString const& filePath,
            QSharedPointer<AL_IPXACTModels::FileSet> fileSet);

        //! Called when the selected source file should be opened in an editor.
        void onOpenEditor();

        //! Called when the source file should be re-parsed.
        void onRefresh();

        /*!
         *  Handles the file browsing.
         */
        void onBrowseFile();

        /*!
         *  Handle the change in the imported component.
         *
         *      @param [in] index   Index of the new component.
         */
        void onChangeSelectedComponent(int index);

        /*!
         * Apply worker parse/import results on the GUI thread.
         * Added: 10.09.2026
         */
        void slotRtlImportParseFinished();

    private:
	
	    //! No copying.
	    ImportEditor(const ImportEditor& other);    

	    //! No assignment.
	    ImportEditor& operator=(const ImportEditor& other);

        /*!
         *  Finds the file extensions for given file types.
         *
         *      @param [in] possibleFileTypes   The file types whose extensions to find.
         *
         *      @return The file extensions for the file types.
         */
        QStringList fileExtensionsForTypes(QStringList possibleFileTypes) const;

        /*!
         *  Gets the absolute path to the selected source file.
         *
         *      @return The absolute path to the selected source file.
         */
        QString selectedFileAbsolutePath() const;

        /*!
         *  Scrolls the source displayer to the first highlighted line, if any.
         */
        void scrollSourceDisplayToFirstHighlight() const;

        //! Creates the layout for the editor.            
        void setupLayout();

        /*!
         * Widen component combo to fit names, and set tooltip to the full current text.
         * Added: 10.09.2026
         */
        void UpdateComponentSelectorChrome();

        /*!
         *  Get the filters for file browsing.
         *
         *      @return List of filters combined with white space.
         */
        QString getFileBrowsingFilters() const;

        /*!
         *  Check if a file exists in the file selector.
         *
         *      @param [in] filePath    Path of the selected file.
         *
         *      @return True, if the file exists in the file selector, false otherwise.
         */
        bool fileExistsInFileSelector(QString const& filePath) const;

        /*!
         *  Change the available importable components.
         */
        void changeAvailableComponents();

        /*!
         * Run construct/run on a worker and show MetroBusyDialog until finished.
         * Added: 10.09.2026
         *
         * @param [in] rebuildComponentList True for file/Refresh; false for combo-only.
         */
        void StartRtlImportParse(bool rebuildComponentList);

        /*!
         * Apply imported component to the ports editor and emit change signals.
         * Added: 10.09.2026
         *
         * @param [in] importedComponent Component from ImportRunner::run.
         */
        void ApplyImportedComponent(QSharedPointer<AL_IPXACTModels::Component> importedComponent);

        /*!
         * Enable/disable file, refresh, combo, and dialog OK/Cancel during parse.
         * Added: 10.09.2026
         *
         * @param [in] enabled True when the user may change the import source.
         */
        void SetParseUiEnabled(bool enabled);

        /*!
         * Worker result for Import from RTL parse/import.
         * Added: 10.09.2026
         */
        struct RtlImportParseResult
        {
            QStringList ComponentNames;
            QString SelectedComponentName;
            QSharedPointer<AL_IPXACTModels::Component> ImportComponent;
            bool RebuildComponentList = false;
        };

        //-----------------------------------------------------------------------------
        //! Data.
        //-----------------------------------------------------------------------------

        //! Splitter for source file view and editors.
        QSplitter splitter_;

	    //! Path to the XML file containing the target component.
	    QString componentXmlPath_;

        //! The original component.
        QSharedPointer<AL_IPXACTModels::Component> component_;

        //! The imported component.
        QSharedPointer<AL_IPXACTModels::Component> importComponent_ ;

        //! Top-level source file relative path from component XML file.
        QString selectedSourceFile_;

        QString selectedSourceAbsolutePath_;

	    //! The file set where the selectedSourceFile_ belongs to.
	    QSharedPointer<AL_IPXACTModels::FileSet> selectedFileSet_;

	    //! Editor for the imported ports.
	    PortsEditor* portEditor_;

        //! Used to select the top-level source file.
        FileSelector* fileSelector_;

        //! Button for opening an editor for the selected source file.
        QPushButton* editButton_;

        //! Button for refreshing ports and model parameters from the selected file.
        QPushButton* refreshButton_;

        //! Button for browsing the imported file.
        QPushButton* browseButton_;

        //! Used to selected the imported component (Metro floating watermark).
        //! Changed: 10.09.2026 — MetroComboBox instead of bare QComboBox.
        MetroComboBox* componentSelector_;

        //! Tabs for displaying imported source files.
        QTabWidget* sourceDisplayTabs_;

        //! Runner for all available import parsers.
        AL_KactusAPI::ImportRunner* runner_;

        //! Widget for showing notifications from import plugins.
        QWidget* messageBox_;

        //! The available component views.
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::View> > > componentViews_;

        //! Completes when worker construct/run finishes. Added: 10.09.2026
        QFutureWatcher<RtlImportParseResult> _ParseWatcher;

        //! MetroBusyDialog controller while Verilog parse runs. Added: 10.09.2026
        MetroProgressController* _ParseBusy = nullptr;

        //! True while QtConcurrent parse/import is running. Added: 10.09.2026
        bool _ParseInProgress = false;
    };

}; // end of 'namespace AL_UI'

