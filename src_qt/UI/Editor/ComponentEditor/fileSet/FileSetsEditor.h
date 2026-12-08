//-----------------------------------------------------------------------------
// File: FileSetsEditor.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 25.5.2012
//
// Description:
// The editor to add/remove/edit file sets of a component.
//-----------------------------------------------------------------------------

#pragma once

#include "FileSetsModel.h"
#include "dependencyAnalysis/FileDependencyEditor.h"

#include <UI/Editor/ComponentEditor/ItemEditor.h>
#include <UI/Views/EditableTableView/EditableTableView.h>

namespace AL_IPXACTModels
{
    class File;
}


namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! The editor to add/remove/edit file sets of a component.
    //-----------------------------------------------------------------------------
    class FileSetsEditor : public ItemEditor
    {
        Q_OBJECT

    public:

        /*! The constructor
         *
         *      @param [in] component           The component being edited.
         *      @param [in] libInterface        The library interface.
         *      @param [in] parameterFinder     Finder used to identify parameters.
         *      @param [in] fileSetInterface    Interface for accessing file sets.
         */
        FileSetsEditor(QSharedPointer<AL_IPXACTModels::Component> component,
            AL_KactusAPI::LibraryInterface* libInterface,
            QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
            AL_KactusAPI::FileSetInterface* fileSetInterface);
    
        //! The destructor
        virtual ~FileSetsEditor() = default;


        //! No copying
        FileSetsEditor(const FileSetsEditor& other) = delete;
        FileSetsEditor& operator=(const FileSetsEditor& other) = delete;

        //! Reload the information from the model to the editor.
        virtual void refresh();

    signals:
        //! Emitted when a file has been added to any file set.
        void fileAdded(AL_IPXACTModels::File* file);

        //! Emitted when the files have been updated.
        void filesUpdated();

        //! Emitted when the file dependencies have changed.
        void dependenciesChanged();

    public slots:
        /*!
         *  Refreshes the dependency model.
         */
        void refreshDependencyModel();

    protected:
        //! Handler for widget's show event
        virtual void showEvent(QShowEvent* event);

    private:

        //! Sets the widget layout.
        void setupLayout();

        //! Splitter for the fileset table and dependency graph.
        QSplitter splitter_;
    
        //! The view to display the file sets.
        AL_UI_BASE::EditableTableView view_;

        //! The model that manages the file set objects for the view.
        FileSetsModel model_;

        //! The proxy to do the sorting.
        QSortFilterProxyModel proxy_;

        //! The file dependency editor.
        FileDependencyEditor dependencyEditor_;

        //! If true, the widget has not yet been shown at all.
        bool firstShow_;

        //! Interface for accessing file sets.
        AL_KactusAPI::FileSetInterface* fileSetInterface_;

        //! The editable file sets.
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::FileSet> > > availableFileSets_;
    };

}; // end of 'namespace AL_UI'

