#include <UI/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
//-----------------------------------------------------------------------------
// File: GeneralSettingsPage.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 13.6.2011
//
// Description:
// General settings property page.
//-----------------------------------------------------------------------------

#include "GeneralSettingsPage.h"

namespace AL_UI2
{

    //-----------------------------------------------------------------------------
    // Function: GeneralSettingsPage()
    //-----------------------------------------------------------------------------
    GeneralSettingsPage::GeneralSettingsPage(QSettings& settings):
    SettingsPage(settings),
    usernameEdit_(new QLineEdit(this))
    {
    #ifdef __AL_AWM_MODIFY__
        QString username = AwmConst::Inst()->GetUserID();
    #else
        QString username = settings.value("General/Username", AL_KactusAPI::Utils::getCurrentUser()).toString();
    #endif
        usernameEdit_->setText(username);

        // Setup the layout.
        QFormLayout* layout = new QFormLayout(this);
        layout->addRow(tr("User name:"), usernameEdit_);
        layout->addRow(tr("Settings file:"), new QLabel(settings.fileName(), this));
    }

    //-----------------------------------------------------------------------------
    // Function: validate()
    //-----------------------------------------------------------------------------
    bool GeneralSettingsPage::validate()
    {
        Q_ASSERT(prevalidate());

        // Check for a valid username.
        if (usernameEdit_->text().isEmpty())
        {
            QMessageBox msgBox(QMessageBox::Warning, QCoreApplication::applicationName(),
                               tr("The user name must be set."), QMessageBox::Ok, this);
            msgBox.exec();
            return false;
        }

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: apply()
    //-----------------------------------------------------------------------------
    void GeneralSettingsPage::apply()
    {
        // Save the settings.
        settings().setValue("General/Username", usernameEdit_->text());
    }

}; // end of 'namespace AL_UI'
