#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: NewSWDesignPage.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 14.11.2011
//
// Description:
// New software design page.
//-----------------------------------------------------------------------------

#include "NewSWDesignPage.h"
#include <UI/Widgets/vlnvEditor/VLNVEditor.h>


namespace AL_UI2
{

    //-----------------------------------------------------------------------------
    // Function: NewSWDesignPage()
    //-----------------------------------------------------------------------------
    NewSWDesignPage::NewSWDesignPage(AL_KactusAPI::LibraryInterface* libInterface, QWidget* parentDlg):
    NewPage(libInterface, VLNV::COMPONENT, tr("New SW Design"), tr("Creates a hierarchical SW design"), parentDlg)
    {    
        // Create the VLNV editor.
        vlnvEditor_->setImplementationFilter(true, AL_IPXACTModels::KactusAttribute::SW);

        QVBoxLayout* topLayout = dynamic_cast<QVBoxLayout*>(layout());
        topLayout->addStretch(1);
    }

    //-----------------------------------------------------------------------------
    // Function: ~NewSWDesignPage()
    //-----------------------------------------------------------------------------
    NewSWDesignPage::~NewSWDesignPage()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: validate()
    //-----------------------------------------------------------------------------
    bool NewSWDesignPage::validate()
    {
        // Check if the VLNV already exists.
        VLNV vlnv = vlnvEditor_->getVLNV();
        bool validVLNV = NewPage::validate();

        VLNV designVLNV(VLNV::DESIGN, vlnv.getVendor(), vlnv.getLibrary(),
            vlnv.getName().remove(".comp") + ".design", vlnv.getVersion());

        // Check if any of the VLNVs already exists.
        if (!validVLNV)
        {
            showErrorForReservedVLVN(vlnv);
            return false;
        }

        if (!isUnusedVLNV(designVLNV))
        {
            showErrorForReservedVLVN(designVLNV);       
            return false;
        }

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: apply()
    //-----------------------------------------------------------------------------
    void NewSWDesignPage::apply()
    {
        emit createSWDesign(vlnvEditor_->getVLNV(), selectedPath());
    }


}; // end of 'namespace AL_UI'