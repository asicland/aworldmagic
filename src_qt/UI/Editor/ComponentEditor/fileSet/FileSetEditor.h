//-----------------------------------------------------------------------------
// File: FileSetEditor.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 03.02.2011
//
// Description:
// FileSetEditor is an editor used to edit the details of a FileSet.
//-----------------------------------------------------------------------------
#pragma once

#include "GroupManager.h"

#include <UI/Editor/ComponentEditor/ItemEditor.h>
#include <UI/Editor/ComponentEditor/fileSet/file/FilesEditor.h>
#include <UI/Editor/ComponentEditor/fileBuilders/FileBuildersEditor.h>
#include <UI/Widgets/nameGroupEditor/NameGroupEditor.h>
#include <UI/Widgets/listManager/DirListManager.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! FileSetEditor is a widget to edit the details of a FileSet.
    //-----------------------------------------------------------------------------
    class FileSetEditor : public ItemEditor
    {
	    Q_OBJECT

    public:

	    /*!
         *  The constructor.
	     *
	     *      @param [in] handler                 Pointer to the instance that manages the library.
	     *      @param [in] component               Pointer to the component model that is being edited.
         *      @param [in] fileSet                 The edited fileset.
         *      @param [in] parameterFinder         Finder used to identify parameters.
         *      @param [in] expressionParser        Parser used to calculate expressions.
         *      @param [in] expressionFormatter     Formatter used to format expressions.
         *      @param [in] fileSetInterface        Interface for accessing file sets.
	     *      @param [in] parent                  Pointer to the owner of this widget.
	     */
        FileSetEditor(AL_KactusAPI::LibraryInterface* handler,
            QSharedPointer<AL_IPXACTModels::Component> component,
            QSharedPointer<AL_IPXACTModels::FileSet> fileSet,
            QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
            QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
            QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
            AL_KactusAPI::FileSetInterface* fileSetInterface,
            QWidget *parent);

	    //! The destructor.
	    virtual ~FileSetEditor();

	    //! Reload the information from the model to the editor.
	    virtual void refresh();

    protected:

	    //! Handler for widget's show event.
	    virtual void showEvent(QShowEvent* event);

    signals:

        /*!
         *  Handle the name change of a file.
         *
         *      @param [in] oldName     Old name of the selected file.
         *      @param [in] newName     The new name for the selected file.
         */
        void fileRenamed(std::string const& oldName, std::string const& newName);

    private slots:

	    /*!
         *  Handler for changes in the group manager.
	     */
	    void onGroupsChange();

	    //! Handler for changes in the dependency manager.
	    void onDependenciesChange();

    private:

	    //! No copying. No assignment.
	    FileSetEditor(const FileSetEditor& other);
	    FileSetEditor& operator=(const FileSetEditor& other);

        /*!
         *  Setup the layout for file set editor.
         */
        void setupLayout();

        /*!
         *  Connect the signals.
         */
        void connectSignals();

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! Refers to the location of the base xml-file.
	    QFileInfo baseLocation_;

	    //! Used to edit the name, display name and description.
	    NameGroupEditor nameEditor_;

	    //! Used to manage groups of FileSet.
	    GroupManager groupsEditor_;

	    //! Used to edit the default file builders of file set.
	    FileBuildersEditor fileBuilderEditor_;

	    //! The editor to add/remove/edit the files of file set.
	    FilesEditor files_;

	    //! Used to manage dependencies of the FileSet.
	    DirListManager dependencies_;

        //! Interface for accessing file sets.
        AL_KactusAPI::FileSetInterface* fileSetInterface_;

        //! List of the available file sets.
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::FileSet> > > availableFileSets_;
    };

}; // end of 'namespace AL_UI'


