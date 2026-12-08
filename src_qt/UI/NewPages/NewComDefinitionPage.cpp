#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: NewComDefinitionPage.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 17.4.2012
//
// Description:
// New COM definition page.
//-----------------------------------------------------------------------------

#include "NewComDefinitionPage.h"



#include <UI/Widgets/vlnvEditor/VLNVEditor.h>



namespace AL_UI2
{

    //-----------------------------------------------------------------------------
    // Function: NewComDefinitionPage()
    //-----------------------------------------------------------------------------
    NewComDefinitionPage::NewComDefinitionPage(AL_KactusAPI::LibraryInterface* libInterface, QWidget* parentDlg):
    NewPage(libInterface, VLNV::COMDEFINITION, tr("New COM definition"), tr("Creates a communication definition"),
        parentDlg)
    {
        QVBoxLayout* topLayout = dynamic_cast<QVBoxLayout*>(layout());
        topLayout->addStretch(1);
    }

    //-----------------------------------------------------------------------------
    // Function: ~NewComDefinitionPage()
    //-----------------------------------------------------------------------------
    NewComDefinitionPage::~NewComDefinitionPage()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: validate()
    //-----------------------------------------------------------------------------
    bool NewComDefinitionPage::validate()
    {
        // Check if the VLNV already exists.    
        bool validVLNV = NewPage::validate();

        if (!validVLNV)
        {        
            showErrorForReservedVLVN(vlnvEditor_->getVLNV());     
        }

        return validVLNV;
    }

    //-----------------------------------------------------------------------------
    // Function: apply()
    //-----------------------------------------------------------------------------
    void NewComDefinitionPage::apply()
    {
        emit createComDefinition(vlnvEditor_->getVLNV(), selectedPath());
    }

}; // end of 'namespace AL_UI'