#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: NewSWComponentPage.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 24.8.2011
//
// Description:
// New SW component page.
//-----------------------------------------------------------------------------

#include "NewSWComponentPage.h"






#include <UI/Widgets/vlnvEditor/VLNVEditor.h>



namespace AL_UI2
{

    //-----------------------------------------------------------------------------
    // Function: NewSWComponentPage()
    //-----------------------------------------------------------------------------
    NewSWComponentPage::NewSWComponentPage(AL_KactusAPI::LibraryInterface* libInterface, QWidget* parentDlg):
    NewPage(libInterface, VLNV::COMPONENT, tr("New SW Component"), tr("Creates a SW component"), parentDlg)
    {
        vlnvEditor_->setImplementationFilter(true, AL_IPXACTModels::KactusAttribute::SW);

        QVBoxLayout* topLayout = dynamic_cast<QVBoxLayout*>(layout());
        topLayout->addStretch(1);
    }

    //-----------------------------------------------------------------------------
    // Function: ~NewSWComponentPage()
    //-----------------------------------------------------------------------------
    NewSWComponentPage::~NewSWComponentPage()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: validate()
    //-----------------------------------------------------------------------------
    bool NewSWComponentPage::validate()
    {
        bool valid = NewPage::validate();

        // Check if the VLNV already exists.
        if (!valid)
        {        
            showErrorForReservedVLVN(vlnvEditor_->getVLNV());
        }

        return valid;
    }

    //-----------------------------------------------------------------------------
    // Function: apply()
    //-----------------------------------------------------------------------------
    void NewSWComponentPage::apply()
    {
        emit createSWComponent(vlnvEditor_->getVLNV(), selectedPath());
    }

}; // end of 'namespace AL_UI'