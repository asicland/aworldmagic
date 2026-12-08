//-----------------------------------------------------------------------------
// File: ComponentWizardIntroPage.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 06.06.2013
//
// Description:
// Intro page for the component wizard.
//-----------------------------------------------------------------------------

#pragma once






namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! Intro page for the component wizard.
    //-----------------------------------------------------------------------------
    class AL_UI_EXPORT ComponentWizardIntroPage : public QWizardPage
    {
    public:

        /*!
         *  Constructor.
         *
         *		@param [in, out] component  The component being edited.
         *      @param [in] parent          The parent widget.
         */
        ComponentWizardIntroPage(QSharedPointer<AL_IPXACTModels::Component> component, QWidget* parent);

        /*!
         *  Destructor.
         */
        ~ComponentWizardIntroPage();

        /*!
         *  Returns the ID of the next page.
         */
        virtual int nextId() const;

    private:
        // Disable copying.
        ComponentWizardIntroPage(ComponentWizardIntroPage const& rhs);
        ComponentWizardIntroPage& operator=(ComponentWizardIntroPage const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The label for information.
        QLabel infoLabel_;
    };

}; // end of 'namespace AL_UI'

