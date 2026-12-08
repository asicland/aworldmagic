#include <UI/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
//-----------------------------------------------------------------------------
// File: ComponentWizardGeneralInfoPage.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Esko Pekkarinen
// Date: 25.06.2013
//
// Description:
// General component information page for the component wizard.
//-----------------------------------------------------------------------------

#include "ComponentWizardGeneralInfoPage.h"
#include "ComponentWizardPages.h"



namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ComponentWizardGeneralInfoPage::ComponentWizardGeneralInfoPage()
    //-----------------------------------------------------------------------------
    ComponentWizardGeneralInfoPage::ComponentWizardGeneralInfoPage(QSharedPointer<AL_IPXACTModels::Component> component,
        QWidget* parent):
    QWizardPage(parent),
        component_(component),
        authorEditor_(this),
        descriptionEditor_(this)
    {
        setTitle(tr("General information"));
        setSubTitle(tr("Fill in the general information of the component to create."));
        setFinalPage(true);

        Q_ASSERT(component);

        // Pre-assign username to author field.
        QSettings settings;
#ifdef __AL_AWM_MODIFY__
        authorEditor_.setText(AwmConst::Inst()->GetUserID());
#else
        authorEditor_.setText(settings.value("General/Username", AL_KactusAPI::Utils::getCurrentUser()).toString());
#endif

        setupLayout();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentWizardGeneralInfoPage::~ComponentWizardGeneralInfoPage()
    //-----------------------------------------------------------------------------
    ComponentWizardGeneralInfoPage::~ComponentWizardGeneralInfoPage()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ComponentWizardGeneralInfoPage::nextId()
    //-----------------------------------------------------------------------------
    int ComponentWizardGeneralInfoPage::nextId() const
    {
        return ComponentWizardPages::FILE_DEPENDENCY;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentWizardGeneralInfoPage::isComplete()
    //-----------------------------------------------------------------------------
    bool ComponentWizardGeneralInfoPage::isComplete() const
    {
        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentWizardGeneralInfoPage::validatePage()
    //-----------------------------------------------------------------------------
    bool ComponentWizardGeneralInfoPage::validatePage()
    {
        component_->setDescription(descriptionEditor_.toPlainText());
        component_->setAuthor(authorEditor_.text());

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentWizardGeneralInfoPage::setupLayout()
    //-----------------------------------------------------------------------------
    void ComponentWizardGeneralInfoPage::setupLayout()
    {
        QVBoxLayout* topLayout = new QVBoxLayout(this);

        QFormLayout* formLayout = new QFormLayout();     
        formLayout->addRow(tr("&Author:"), &authorEditor_);
        formLayout->addRow(tr("&Description:"), &descriptionEditor_);

        topLayout->addLayout(formLayout);  
    }

}; // end of 'namespace AL_UI'