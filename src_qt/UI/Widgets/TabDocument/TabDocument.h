//-----------------------------------------------------------------------------
// File: TabDocument.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 4.5.2011
//
// Description:
// Tab document base class.
//-----------------------------------------------------------------------------
#pragma once

#include <UI/BuildOptionsH.h>
#include <UI/Common/IEditProvider.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! TabDocument class.
    //-----------------------------------------------------------------------------
    class AL_UI_EXPORT TabDocument : public QWidget
    {
        Q_OBJECT

    public:
    
        //-----------------------------------------------------------------------------
        //! DocSupportFlags enumeration.
        //-----------------------------------------------------------------------------
        enum DocSupportFlags
        {
            DOC_ZOOM_SUPPORT = 0x01,
            DOC_DRAW_MODE_SUPPORT = 0x02,
            DOC_PRINT_SUPPORT = 0x04,
            DOC_PROTECTION_SUPPORT = 0x08,
            DOC_EDIT_SUPPORT = 0x10,
            DOC_VISIBILITY_CONTROL_SUPPORT = 0x20,
        };

	    enum SupportedWindows {
            OUTPUTWINDOW            = 0x001,
            CONSOLEWINDOW           = 0x002,
            REPORTWINDOW            = 0x004,
            LIBRARYWINDOW           = 0x008,
            CONFIGURATIONWINDOW     = 0x010,
            CONNECTIONWINDOW        = 0x020,
            INTERFACEWINDOW         = 0x040,
            INSTANCEWINDOW          = 0x080,
            SYSTEM_DETAILS_WINDOW   = 0x100,
            CONTEXT_HELP_WINDOW     = 0x200,
            ADHOC_WINDOW            = 0x800,
            DESIGNPARAMETERSWINDOW  = 0x1000,
            VENDOREXTENSIONWINDOW   = 0x2000,
            TEXTEDITORWINDOW        = 0x4000,
            WELCOMEWINDOW           = 0x8000
	    };

        // Changed: 05.10.2026 — IO is split into Bus and AbsDef for Global Library and Project Library.
        // Changed: 05.10.2026 — PROJECT_DESIGN is PROJECT_DESIGN_COMPONENT for a component opened from the Project Design tree.
        // Changed: 05.10.2026 — IO, Component, and text editor are split by the opened source location.
        // DESIGN is PROJECT_DESIGN. SCHEMATIC is PROJECT_DESIGN_SCHEMATIC.
        enum WhatWindowIsThis {
            PROJECT_LIBRARY_BUS,
            PROJECT_LIBRARY_ABSDEF,
            GLOBAL_LIBRARY_BUS,
            GLOBAL_LIBRARY_ABSDEF,
            PROJECT_LIBRARY_COMPONENT,
            GLOBAL_LIBRARY_COMPONENT,
            PROJECT_DESIGN_COMPONENT,
            PROJECT_DESIGN_SCHEMATIC,
            PROJECT_LIBRARY_TEXTEDITOR,
            PROJECT_DESIGN_TEXTEDITOR,
            GLOBAL_LIBRARY_TEXTEDITOR,
            WELCOME
        };

        /*!
         *  Constructor.
         *
         *      @param [in] parent        The parent widget.
         *      @param [in] flags         The document support flags.
         *      @param [in] minZoomLevel  The minimum zoom level.
	     *      @param [in] maxZoomLevel  The maximum zoom level.
	     */
	    TabDocument(QWidget* parent, unsigned int flags = 0,
		            int minZoomLevel = 100, int maxZoomLevel = 100);

	    /*!
         *  Destructor.
         */
        virtual ~TabDocument();

	    /*!
         *  Get the VLNV that can be used to identify the document.
	     *
	     *  return The VLNV that identifies the document.
         */
	    virtual VLNV getIdentifyingVLNV() const = 0;

        /*!
         *  Applies the current settings into use.
         */
        virtual void applySettings(QSettings& settings);

        /*!
         *  Changes the state of a visibility control.
         *
         *      @param [in] name   The name of the visibility control.
         *      @param [in] state  The new state for the visibility control.
         */
        virtual void setVisibilityControlState(QString const& name, bool state);

        /*!
         *  Refreshes the document view.
         */
        virtual void refresh();

        /*!
         *  Fits the document fully in view. Supported only if the document can be zoomed.
         */
        virtual void fitInView();

        /*!
         *  Sets the zoom level.
         *
         *      @param [in] level The zoom level in percents.
         */
        virtual void setZoomLevel(int level);

        /*!
         *  Sets the draw mode of the document.
         *
         *      @param [in] mode The draw mode.
         *
         *      @remarks Proper implementation is required if the document is a diagram.
         */
        virtual void setMode(EDrawMode mode);

        /*!
         *  Sets the protection state of the document.
         *
         *      @param [in] locked True for locked state; false for unlocked.
         */
        virtual void setProtection(bool locked);

        /*!
         *  Sets the state that the document has previously been unlocked.
         */
        void setPreviouslyUnlocked();

        /*!
         *  Returns the name of the document.
         */
        virtual QString getDocumentName() const;

        /*!
         *  Returns the current zoom level in percents.
         */
        int getZoomLevel() const;

        /*!
         *  Returns the maximum allowed zoom level.
         */
        int getMaxZoomLevel() const;

        /*!
         *  Returns the minimum allowed zoom level.
         */
        int getMinZoomLevel() const;

        /*!
         *  Check Is Suuport this mode
         */
        virtual bool isSupportedDrawModes(EDrawMode mode);

        /*!
         *  Returns true if the document is protected (i.e. in locked state).
         */
        bool isProtected() const;

        /*!
         *  Returns the document flags.
         */
        unsigned int getFlags() const;
    
        /*!
         *  Returns true if the document has been modified but not saved.
         */
        bool isModified() const;

	    /*!
         *  Ask the user if file should be saved or not
	     *
	     *      return True if user wants to save a file.
         */
	    bool askSaveFile() const;

	    /*!
         *  Get the vlnv of the current component
	     *
	     *      return Base class returns invalid vlnv.
         */
	    virtual VLNV getDocumentVLNV() const;

        /*!
         * Absolute path of the IP-XACT file for this tab, or empty.
         * Added: 19.10.2026
         *
         * Component, Bus, AbsDef, and HW Design editors return
         * LibraryInterface::getPath of the identifying VLNV. Text editors
         * keep the file path in getDocumentName().
         *
         * @return Absolute XML path, or empty when this document has none.
         */
        virtual QString DocumentXmlPath() const;

        /*!
         * True when the tab Open XML menu should use the Project Library signal.
         * Added: 30.10.2026
         *
         * Project Design contains() is true for a Project Library VLNV while
         * getPath() stays empty. The design Open XML slot then returns without
         * opening a file. A design-tree component editor overrides this when
         * the file actually lives in the Project Library.
         *
         * @return False for every document except that library-backed editor.
         */
        virtual bool OpenXmlUsesProjectLibrary() const;

        /*!
         *  Adds a related VLNV.
         *
         *      @param [in] vlnv The VLNV to add.
         *
         *      @remarks The occurrences of each unique VLNV are calculated internally.
         */
        void addRelatedVLNV(VLNV const& vlnv);

        /*!
         *  Removes a related VLNV.
         *
         *      @param [in] vlnv The VLNV to remove.
         */
        void removeRelatedVLNV(VLNV const& vlnv);    

        /*!
         *  Clears the list of related VLNVs.
         */
        void clearRelatedVLNVs();

        /*!
         *  Returns the list of related VLNVs.
         */
        QList<VLNV> getRelatedVLNVs() const;

        QString getTitle() const;

        /*!
         *  Returns the edit provider.
         *
         *      @return Base class implementation returns null.
         *
         *      @remarks Edit support should be queried with getFlags().
         */
        virtual QSharedPointer<IEditProvider> getEditProvider() const;

	    /*!
         *  Get the bit fields that define which windows are supported by this tab.
	     *
	     *      return unsigned int which contains the bit fields specifying supported windows.
         */
	    virtual unsigned int getSupportedWindows() const;
        virtual unsigned int getWhatWindowIsThis() const;

        /*!
         * Store which source location this document was opened from.
         * Added: 05.10.2026
         *
         * @param [in] kind Window kind of the opened source.
         */
        void SetWhatWindowIsThis(WhatWindowIsThis kind);

        /*!
         * True when this document is one of the three text-editor kinds.
         * Added: 05.10.2026
         */
        bool IsTextEditor() const;

        /*!
         *  Returns true if the document has previously been unlocked.
         */
        bool isPreviouslyUnlocked() const;

        /*!
         *  Returns the supported visibility controls.
         */
        QMap<QString, bool> const& getVisibilityControls() const;

        virtual void gotoLineTextDocument(int lineNum);

    public slots:

        /*!
         *  Validates the document against the IP-XACT standard.
         *
         *      @param [out] errorList Error message list for reporting standard violations.
         *
         *      @return True if the document is valid. False if there were any violations.
         */
        virtual bool validate(QVector<QString>& errorList);

        //! Saves the document and resets the modified state.
        virtual bool save();

	    //! Saves the document as new object and resets the modified state.
	    virtual bool saveAs();

        //! Prints the document, if the document supports printing. Support can be queried with getFlags().
        virtual void print();

        /*!
         *  Exports a screenshot of the document as an image file.
         */
        virtual bool exportImage();

        /*!
         *  Marks the document modified.
         *  Added: 14.10.2026
         *
         *  content-changed has no arguments. The pointer-to-member connect uses this
         *  overload. The bool overload keeps the previous modified/unmodified behavior.
         */
        void slotSetModified();

        // Changed: 14.10.2026 — Renamed from setModified. AWM slot prefix.
        // QTextDocument::setModified and QLineEdit::setModified belong to other classes.
        /*!
         *  Sets the document modified/unmodified.
         *
         *      @param [in] modified True if the document should be set modified; otherwise false.
         */
        void slotSetModified(bool modified);

        // Changed: 15.10.2026 — A visible document refreshes immediately. A hidden tab still waits for showEvent.
        /*!
         *  Requests the document to be refreshed when shown the next time.
         */
        void requestRefresh();

    signals:
        // Changed: 14.10.2026 — Renamed from contentChanged. AWM signal prefix.
	    //! \brief Emitted when contents of the widget change
        void signalContentChanged();

        void inputMessage(QString const& message);
        void noticeMessage(QString const& message);
        void errorMessage(QString const& message);
        void undefinedMessage(QString const& message);
        
        // Changed: 14.10.2026 — Renamed from titleChanged. AWM signal prefix.
        // Qt Quick titleChanged() takes no TabDocument* and is a different class.
        //! Emitted when the title of the document changes.
        void signalTitleChanged(TabDocument* document, QString const& newTitle);

	    //! \brief Emitted when the tab document is refreshed.
	    void refreshed();

        // Changed: 14.10.2026 — Renamed from modifiedChanged. AWM signal prefix.
        // QQuickTextDocument::modifiedChanged() has no bool and is a different class.
	    //! \brief Emitted when the modified state changes.
	    void signalModifiedChanged(bool modified);

	    //! \brief Emitted when a design editor should be opened for given hierarchical view.
	    void openDesign(const VLNV& componentVLNV, const QString& viewName);

	    //! \brief Emitted when a bus editor should be opened for given bus.
	    void openBus(const VLNV& busdefVLNV);

        //! \brief Emitted when a abstraction editor should be opened for given bus.
        void openAbsDef(const VLNV& absdefVLNV);

	    //! \brief Emitted when a COM definition should be opened in an editor.
	    void openComDefinition(const VLNV& comdefVLNV);

	    //! \brief Emitted when a SW design should be opened in an editor.
	    void openSWDesign(const VLNV& componentVLNV, const QString& viewName);

	    //! \brief Emitted when a system design should be opened in an editor.
	    void openSystemDesign(const VLNV& componentVLNV, const QString& viewName);

        /*!
         *  Change the vendor extensions of the vendor extensions editor.
         *
         *      @param [in] containingID    ID for the vendor extensions editor.
         *      @param [in] extensionItem   The item containing the selected vendor extensions.
         */
        void changeVendorExtensions(QString const& containingID, QSharedPointer<AL_IPXACTModels::Extendable> extensionItem);

    protected:
        /*!
         *  Sets the name of the document.
         *
         *      @param [in] name The name of the document.
         */
        void setDocumentName(QString const& name);

        /*!
         *  Sets the type of the document. If not empty, the name of the tab will be shown as: DocName [DocType]
         *
         *      @param [in] type The type name.
         */
        void setDocumentType(QString const& type);

        /*!
         *  Adds a new visibility control to the document.
         *
         *      @param [in] name   The name of the new visibility control.
         *      @param [in] state  The initial state of the visibility control.
         */
        void addVisibilityControl(QString const& name, bool state);

        /*!
         *  Shows the document and asks to refresh it if refresh was requested.
         */
        virtual void showEvent(QShowEvent* event);

        //! \brief Contains the bit fields that define which windows are supported for this tab.
	    unsigned int supportedWindows_;

        // Changed: 05.10.2026 — Kind of the opened source. Zero until the creator sets it.
        unsigned int whatWindowIsThis_;


    private slots:

        //! Handles the refresh request.
        void handleRefreshRequest();

    private:
        // Disable copying.
        TabDocument(TabDocument const& rhs);
        TabDocument& operator=(TabDocument const& rhs);

        /*!
         *  Updates the tab title.
         */
        void updateTabTitle();

        /*!
         *  Sets the tab title of this document.
         *
         *      @param [in] title The title text.
         */
        void setTabTitle(QString const& title);
    
        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! Document flags.
        unsigned int flags_;

        //! Boolean flag for 'modified' state.
        bool modified_;

        //! The protection state (locked/unlocked).
        bool locked_;

        //! The zoom level as a percentage.
        int zoomLevel_;

        //! Maximum zoom level.
        int maxZoomLevel_;

        //! Minimum zoom level.
        int minZoomLevel_;

        //! The document title.
        QString title_;

        //! The name of the document.
        QString docName_;

        //! The document type name.
        QString docType_;

        //! If true, the document has been previously unlocked.
        bool previouslyUnlocked_;

        //! Visibility control map.
        QMap<QString, bool> visibilityControls_;

        //! Related VLNV registry.
        QMap<VLNV, unsigned int> relatedVLNVs_;

        //! If true, the document must be refreshed when shown the next time.
        bool refreshRequested_;
    };

    //-----------------------------------------------------------------------------

}; // end of 'namespace AL_UI'


