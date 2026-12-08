//-----------------------------------------------------------------------------
// File: BusInterfaceWizardPortMapPage.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Esko Pekkarinen
// Date: 25.11.2013
//
// Description:
// Bus interface wizard page for defining port maps.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/Editor/ComponentEditor/busInterfaces/portmaps/BusInterfacePortMapTab.h>





class BusInterface;
class BusInterfaceValidator;









namespace AL_UI
{
    class BusInterfaceWizard;

    //-----------------------------------------------------------------------------
    //! Port map page for the bus interface wizard.
    //-----------------------------------------------------------------------------
    class BusInterfaceWizardPortMapPage : public QWizardPage
    {
    Q_OBJECT
public:


    /*!
     *  The constructor.
     *
     *      @param [in] component           The component whose bus interface is being edited.
     *      @param [in] busIf               The bus interface being edited.
     *      @param [in] lh                  The component library handler.
     *      @param [in] physicalPorts       The physical ports selected for mapping.
     *      @param [in] expressionParser    The used expression parser.
     *      @param [in] parameterFinder     The used parameter finder.
     *      @param [in] busInterface        Interface for accessing bus interfaces.
     *      @param [in] portMapInterface    Interface for accessing port maps.
     *      @param [in] parent              The parent wizard.
     */
    BusInterfaceWizardPortMapPage(QSharedPointer<AL_IPXACTModels::Component> component,
        QSharedPointer<AL_IPXACTModels::BusInterface> busIf,
        AL_KactusAPI::LibraryInterface* lh,
        QStringList physicalPorts,
        QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
        QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
        AL_KactusAPI::BusInterfaceInterface* busInterface,
        AL_KactusAPI::PortMapInterface* portMapInterface,
        BusInterfaceWizard* parent);

    /*!
     *  The destructor.
     */
    ~BusInterfaceWizardPortMapPage();

    /*!
     *  Returns the ID of the next page.
     */
    virtual int nextId() const;

    /*!
     *  Initializes the page.
     */
    virtual void initializePage();
    
    /*!
     * Checks if all the required fields on the page are valid.
     *
     *      @return True, if all fields are valid, otherwise false.
     */
    virtual bool isComplete() const;

private slots:
    
    //! Handler for error messages.
    virtual void showErrorMessage(QString const& msg);

private:
    // Disable copying.
    BusInterfaceWizardPortMapPage(BusInterfaceWizardPortMapPage const& rhs);
    BusInterfaceWizardPortMapPage& operator=(BusInterfaceWizardPortMapPage const& rhs);

    /*!
    *  Sets the page layout.
    */
    void setupLayout();

    //-----------------------------------------------------------------------------
    // Data.
    //-----------------------------------------------------------------------------

    //! The component whose interface is being edited.
    QSharedPointer<AL_IPXACTModels::Component> component_;

    //! The target bus interface.
    QSharedPointer<AL_IPXACTModels::BusInterface> busIf_;

    //! The library interface.
    AL_KactusAPI::LibraryInterface* handler_;

    //! The widget for editing port maps.
    BusInterfacePortMapTab portMapTab_;

    //! Interface for accessing bus interfaces.
    AL_KactusAPI::BusInterfaceInterface* busInterface_;
    };

}; // end of 'namespace AL_UI'

