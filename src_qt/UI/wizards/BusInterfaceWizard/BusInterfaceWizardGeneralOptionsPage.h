//-----------------------------------------------------------------------------
// File: BusInterfaceWizardGeneralOptionsPage.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Esko Pekkarinen
// Date: 25.11.2013
//
// Description:
// Bus interface wizard page for bus interface general options.
//-----------------------------------------------------------------------------

#pragma once






#include <UI/Editor/ComponentEditor/busInterfaces/general/BusIfGeneralTab.h>



class BusInterface;




class AbstractionTypeValidator;

namespace AL_UI
{
    class BusInterfaceWizard;
    //-----------------------------------------------------------------------------
    //! General options page for the interface wizard.
    //-----------------------------------------------------------------------------
    class BusInterfaceWizardGeneralOptionsPage : public QWizardPage
    {
        Q_OBJECT

    public:

        /*!
         *  The constructor.
         *
         *      @param [in] component               The component whose bus interface is being edited.
         *      @param [in] busIf                   The bus interface being edited.
         *      @param [in] lh                      The component library handler.
         *      @param [in] absDefEditable          The editability of abstract definition.
         *      @param [in] parameterFinder         The parameter finder.
         *      @param [in] expressionFormatter     The expression formatter.
         *      @param [in] busValidator            Validator for bus interfaces.
         *      @param [in] busInterface            Interface for accessing bus interfaces.
         *      @param [in] parent                  The parent wizard.
         */
        BusInterfaceWizardGeneralOptionsPage(QSharedPointer<AL_IPXACTModels::Component> component,
            QSharedPointer<AL_IPXACTModels::BusInterface> busIf,
            AL_KactusAPI::LibraryInterface* lh,
            bool absDefEditable,
            QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
            QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
            QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
            AL_KactusAPI::BusInterfaceInterface* busInterface,
            BusInterfaceWizard* parent);

        /*!
         *  Destructor.
         */
        ~BusInterfaceWizardGeneralOptionsPage() final = default;

        /*!
         *  Returns the ID of the next page.
         */
        virtual int nextId() const;

        /*!
         *  Initializes the page.
         */
        void initializePage();

        /*!
         * Checks if all the required fields on the page are valid.
         *
         *      @return True, if all fields are valid, otherwise false.
         */
        virtual bool isComplete() const;    

    signals:

        /*!
         *  Increase the number of references made to a specific parameter.
         *
         *      @param [in] id  The id of the parameter whose reference count is to be increased.
         */
        void increaseReferences(QString id);

        /*!
         *  Decrease the number of references made to a specific parameter.
         *
         *      @param [in] id  The id of the parameter whose reference count is to be decreased.
         */
        void decreaseReferences(QString id);

    private:
        // Disable copying.
        BusInterfaceWizardGeneralOptionsPage(BusInterfaceWizardGeneralOptionsPage const& rhs);
        BusInterfaceWizardGeneralOptionsPage& operator=(BusInterfaceWizardGeneralOptionsPage const& rhs);

        /*!
         *  Checks if all the mandatory fields are filled in.
         *
         *      @return True, if mandatory fields are filled, otherwise false.
         */
        bool mandatoryFieldsAreFilledIn() const;

        /*!
         * Sets the page layout.
         */
        void setupLayout();
   
        /*!
         *  Check if a valid reference to an existing abstraction definition is found.
         *
         *      @return True, if a valid abstraction definition is found, false otherwise.
         */
        bool abstractionReferenceIsFound() const;

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The component whose bus interface is being edited.
        QSharedPointer<AL_IPXACTModels::Component> component_;

        //! The bus interface being edited.
        QSharedPointer<AL_IPXACTModels::BusInterface> busIf_;

        //! The library handler.
        AL_KactusAPI::LibraryInterface* handler_;

        //! Editor for bus interface general options.
        BusIfGeneralTab* generalTab_;

        //! Interface for accessing bus interfaces.
        AL_KactusAPI::BusInterfaceInterface* busInterface_;
    };

}; // end of 'namespace AL_UI'

