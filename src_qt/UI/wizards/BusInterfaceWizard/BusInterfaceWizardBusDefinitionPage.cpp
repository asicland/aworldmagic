//-----------------------------------------------------------------------------
// File: BusInterfaceWizardBusDefinitionPage.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Esko Pekkarinen
// Date: 25.11.2013
//
// Description:
// Bus interface wizard page for editing bus and abstraction definitions.
//-----------------------------------------------------------------------------

#include <UI/BuildOptions.h>
#include <UI/Editor/ComponentEditor/ports/PortsDelegate.h>

#include "BusInterfaceWizardBusDefinitionPage.h"
#include "BusInterfaceWizard.h"

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceWizardBusDefinitionPage::BusInterfaceWizardBusDefinitionPage()
    // Changed: 04.09.2026 — Embed Ex2 BusDefinitionEditor; drop portRenamed (Ex2 has no signal).
    //-----------------------------------------------------------------------------
    BusInterfaceWizardBusDefinitionEditorPage::BusInterfaceWizardBusDefinitionEditorPage(QSharedPointer<AL_IPXACTModels::Component> component,
        QSharedPointer<AL_IPXACTModels::BusInterface> busIf, AL_KactusAPI::LibraryInterface* lh, bool editable, BusInterfaceWizard* parent):
    QWizardPage(parent),
        handler_(lh),
        component_(component),
        busIf_(busIf),
        editor_(this, handler_, nullptr),
        editable_(editable)
    {       
        setTitle(tr("Bus Definition"));
        setSubTitle(tr("Verify the options in the bus definition."));
        setFinalPage(false);

        // Changed: 04.09.2026 — Keep portRemoved only; Ex2 has no portRenamed signal.
        connect(&editor_, SIGNAL(portRemoved(QString const&, const General::InterfaceMode)),
            this, SLOT(portRemoved(QString const&, const General::InterfaceMode)), Qt::UniqueConnection);
        
        setupLayout();    
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceWizardBusDefinitionPage::nextId()
    //-----------------------------------------------------------------------------
    int BusInterfaceWizardBusDefinitionEditorPage::nextId() const
    {
        return BusInterfaceWizard::PAGE_ABSDEFINITION;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceWizardBusDefinitionPage::initializePage()
    //-----------------------------------------------------------------------------
    void BusInterfaceWizardBusDefinitionEditorPage::initializePage()
    {   
        editor_.setBusDef(handler_->getModel<AL_IPXACTModels::BusDefinition>(busIf_->getBusType()));
        editor_.setProtection(!editable_);
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceWizardBusDefinitionPage::validatePage()
    //-----------------------------------------------------------------------------
    bool BusInterfaceWizardBusDefinitionEditorPage::validatePage()
    {    
        QVector<QString> errors;
        bool valid = editor_.validate(errors);

        if (!valid)
        {
            QMessageBox warningDialog(QMessageBox::Warning, tr("Warning"),
                tr("Bus definition has the following error(s):\n") + QStringList(errors.toList()).join("\n"),
                QMessageBox::Ok, this);        
            warningDialog.exec();
            return false;
        }

        editor_.save();

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceWizardBusDefinitionPage::setupLayout()
    //-----------------------------------------------------------------------------
    void BusInterfaceWizardBusDefinitionEditorPage::setupLayout()
    {
        QVBoxLayout* topLayout = new QVBoxLayout(this);
        topLayout->addWidget(&editor_);
    }

}; // end of 'namespace AL_UI'
