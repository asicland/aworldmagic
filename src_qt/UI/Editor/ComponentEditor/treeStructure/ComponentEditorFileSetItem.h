//-----------------------------------------------------------------------------
// File: FileSetEditor.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 10.05.2012
//
// Description:
// The item for a single file set in the component editor's navigation tree.
//-----------------------------------------------------------------------------

#pragma once

#include "ComponentEditorItem.h"













namespace AL_UI
{

    class ReferenceCounter;
    //-----------------------------------------------------------------------------
    //! The item for a single file set in the component editor's navigation tree.
    //-----------------------------------------------------------------------------
    class ComponentEditorFileSetItem : public ComponentEditorItem
    {
	    Q_OBJECT

    public:

	    /*!
         *  The constructor.
	     *
	     *      @param [in] fileSet                 The file set being edited.
	     *      @param [in] model                   The model that owns the items.
	     *      @param [in] libHandler              The instance that manages the library.
	     *      @param [in] component               The component being edited.
         *      @param [in] referenceCounter        The counter for parameter references.
         *      @param [in] parameterFinder         Finder used to identify parameters.
         *      @param [in] expressionParser        Parser used to calculate expressions.
         *      @param [in] expressionFormatter     Formatter used to format expressions.
         *      @param [in] validator               The validator for checking file set validity.
         *      @param [in] fileValidator           The validator for checking child item (file) validity.
         *      @param [in] fileSetInterface        Interface for accessing file sets.
	     *      @param [in] parent                  The parent item.
         */
        ComponentEditorFileSetItem(QSharedPointer<AL_IPXACTModels::FileSet> fileSet,
            ComponentEditorTreeModel* model,
            AL_KactusAPI::LibraryInterface* libHandler,
            QSharedPointer<AL_IPXACTModels::Component> component,
            QSharedPointer<ReferenceCounter> referenceCounter,
            QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
            QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
            QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
            QSharedPointer<AL_KactusAPI::Validator::FileSetValidator> validator,
            QSharedPointer<AL_KactusAPI::Validator::FileValidator> fileValidator,
            AL_KactusAPI::FileSetInterface* fileSetInterface,
            ComponentEditorItem* parent);

        //! The destructor.
	    virtual ~ComponentEditorFileSetItem();

	    /*!
         *  Get the tool tip for the item.
	     * 
	     *      @return The text for the tool tip to print to user.
	     */
	    virtual QString getTooltip() const;

	    /*!
         *  Get the text to be displayed to user in the tree for this item.
	     *
	     *      @return QString Contains the text to display.
	     */
	    virtual QString text() const;

	    /*!
         *  Check the validity of this item and sub items.
	     *
	     *      @return bool True if item is in valid state.
	     */
	    virtual bool isValid() const;

	    /*!
         *  Get The editor of this item.
	     *
	     *      @return The editor to use for this item.
	     */
	    virtual ItemEditor* editor();

	    /*!
         *  Add a new child to the item.
	     *
	     *      @param [in] index   The index to add the child into.
	     */
	    virtual void createChild(int index);

        /*!
         *  Handles the addition of a file outside the editor.
         */
        void onFileAdded(AL_IPXACTModels::File* file);

        /*!
         *  Returns the file set corresponding to this item.
         */
        AL_IPXACTModels::FileSet const* getFileSet() const;

    signals:
    
        /*!
         *  Indicates the removal of an item.
         *
         *      @param [in] index   The index of the removed item.
         */
        void childRemoved(int index);

        /*!
         *  Handle the name change of a file.
         *
         *      @param [in] oldName     Old name of the selected file.
         *      @param [in] newName     The new name for the selected file.
         */
        void fileRenamed(std::string const& oldName, std::string const& newName);

    private:

        //! No copying. No assignment.
	    ComponentEditorFileSetItem(const ComponentEditorFileSetItem& other);
	    ComponentEditorFileSetItem& operator=(const ComponentEditorFileSetItem& other);
    
	    //! The file set being edited.
	    QSharedPointer<AL_IPXACTModels::FileSet> fileSet_;

	    //! Contains the files of the file set.
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::File> > > files_;

        //! The validator for checking file set validity.
        QSharedPointer<AL_KactusAPI::Validator::FileSetValidator> filesetValidator_;

        //! The validator for checking child validity.
        QSharedPointer<AL_KactusAPI::Validator::FileValidator> fileValidator_;

        //! Formatter used to change parameter ids to parameter names.
        QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser_;

        //! Interface for accessing file sets.
        AL_KactusAPI::FileSetInterface* fileSetInterface_;
    };

}; // end of 'namespace AL_UI'

