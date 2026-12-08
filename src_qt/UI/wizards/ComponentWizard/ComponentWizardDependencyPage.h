//-----------------------------------------------------------------------------
// File: ComponentWizardDependencyPage.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 06.06.2013
//
// Description:
// Dependency analysis page for the component wizard.
//-----------------------------------------------------------------------------
#pragma once

#include <UI/Views/EditableTableView/EditableTableView.h>
#include <UI/Editor/ComponentEditor/fileSet/FileSetsModel.h>
#include <UI/Editor/ComponentEditor/fileSet/dependencyAnalysis/FileDependencyEditor.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! Files page for the component wizard.
    //-----------------------------------------------------------------------------
    class AL_UI_EXPORT ComponentWizardDependencyPage : public QWizardPage
    {
    public:

        /*!
         *  The constructor.
         *
         *      @param [in] component           The component.
         *      @param [in] parameterFinder     Finder used to identify parameters.
         *      @param [in] componentPath       Path to the component.
         *      @param [in] fileSetInterface    Interface for accessing file sets.
         *      @param [in] parent              The parent wizard.
         */
        ComponentWizardDependencyPage(QSharedPointer<AL_IPXACTModels::Component> component,
            QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
            QString const& componentPath,
            AL_KactusAPI::FileSetInterface* fileSetInterface,
            QWidget* parent);

        /*!
         *  Destructor.
         */
        ~ComponentWizardDependencyPage();

        /*!
         *  Returns the ID of the next page.
         */
        virtual int nextId() const;

        /*!
         *  Initializes the page.
         */
        virtual void initializePage();

        /*!
         *  Returns true if the scan has finished; otherwise false.
         */
        virtual bool isComplete() const;

    private:
        // Disable copying.
        ComponentWizardDependencyPage(ComponentWizardDependencyPage const& rhs);
        ComponentWizardDependencyPage& operator=(ComponentWizardDependencyPage const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The target component.
        QSharedPointer<AL_IPXACTModels::Component> component_;

        //! Splitter for the fileset table and dependency graph.
        QSplitter splitter_;

        //! \brief The view to display the file sets.
        AL_UI_BASE::EditableTableView view_;

        //! \brief The model that manages the file set objects for the view.
        FileSetsModel model_;

        //! \brief The proxy to do the sorting
        QSortFilterProxyModel proxy_;

        //! The source directories editor.
        FileDependencyEditor editor_;

        //! Interface for accessing file sets.
        AL_KactusAPI::FileSetInterface* fileSetInterface_;

        //! List of editable file sets.
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::FileSet> > > availableFileSets_;
    };

}; // end of 'namespace AL_UI'


