//-----------------------------------------------------------------------------
// File: BusInterfaceWizardBusDefinitionPage.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Esko Pekkarinen
// Date: 25.11.2013
//
// Description:
// Bus interface wizard page for editing bus and abstraction definitions.
//-----------------------------------------------------------------------------

#pragma once




#include <UI/Editor/BusDefinitionEditorEx2/BusDefinitionEditor.h>





class AbstractionDefinition;
class BusDefinition;
class BusInterface;




class PortAbstraction;


namespace AL_UI
{

    class BusInterfaceWizard;
    //-----------------------------------------------------------------------------
    //! Bus editor page for the interface wizard.
    //-----------------------------------------------------------------------------
    class BusInterfaceWizardBusDefinitionEditorPage : public QWizardPage
    {
        Q_OBJECT
    public:

        /*!
         *  The constructor.
         *
         *      @param [in] component       The component whose bus interface is being edited.
         *      @param [in] busIf           The bus interface being edited.
         *      @param [in] lh              The component library handler.
         *      @param [in] parent          The parent wizard.
         */
        BusInterfaceWizardBusDefinitionEditorPage(QSharedPointer<AL_IPXACTModels::Component> component,
            QSharedPointer<AL_IPXACTModels::BusInterface> busIf, AL_KactusAPI::LibraryInterface* lh, bool editable,
            BusInterfaceWizard* parent);

        /*!
         *  Destructor.
         */
        ~BusInterfaceWizardBusDefinitionEditorPage() final = default;

        // Disable copying.
        BusInterfaceWizardBusDefinitionEditorPage(BusInterfaceWizardBusDefinitionEditorPage const& rhs) = delete;
        BusInterfaceWizardBusDefinitionEditorPage& operator=(BusInterfaceWizardBusDefinitionEditorPage const& rhs) = delete;

        /*!
         *  Returns the ID of the next page.
         */
        virtual int nextId() const;

        /*!
         *  Initializes the page.
         */
        virtual void initializePage();

        /*!
         *  Validates the page.
         */
        virtual bool validatePage();

    private:

        /*!
        *  Sets the page layout.
        */
        void setupLayout();


        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The library handler.
        AL_KactusAPI::LibraryInterface* handler_;

        //! The component whose bus interface is being edited.
        QSharedPointer<AL_IPXACTModels::Component> component_;

        //! The bus interface being edited.
        QSharedPointer<AL_IPXACTModels::BusInterface> busIf_;

        //! The editor for bus definition. Changed: 04.09.2026 — Ex2 AL_UI_BUSDEF_EDITOR.
        AL_UI_BUSDEF_EDITOR::BusDefinitionEditor editor_;

        //! Flag for indicating changes on the page. 
        bool editable_ = false;
    };

}; // end of 'namespace AL_UI'

