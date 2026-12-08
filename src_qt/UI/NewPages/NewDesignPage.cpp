#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: NewDesignPage.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 9.6.2011
//
// Description:
// New design property page.
//-----------------------------------------------------------------------------

#include "NewDesignPage.h"



#include <UI/Widgets/vlnvEditor/VLNVEditor.h>
#include <UI/Widgets/kactusAttributeEditor/KactusAttributeEditor.h>



namespace AL_UI2
{

    //-----------------------------------------------------------------------------
    // Function: NewDesignPage()
    //-----------------------------------------------------------------------------
    NewDesignPage::NewDesignPage(AL_KactusAPI::LibraryInterface* libInterface, QWidget* parentDlg):
    NewPage(libInterface, VLNV::COMPONENT, tr("New HW Design"), tr("Creates a hierarchical HW design"), parentDlg),
        attributeEditor_(new AL_UI::KactusAttributeEditor(this))
    {
        connect(attributeEditor_, SIGNAL(productHierarchyChanged()), this, SLOT(onProductHierarchyChanged()));

        // Create the VLNV editor.
        vlnvEditor_->setImplementationFilter(true, AL_IPXACTModels::KactusAttribute::HW);

        // Setup the layout.
        QVBoxLayout* widgetLayout = dynamic_cast<QVBoxLayout*>(layout());
        Q_ASSERT(widgetLayout);
        widgetLayout->insertWidget(3, attributeEditor_);   
        widgetLayout->addStretch(1);

        onProductHierarchyChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: ~NewDesignPage()
    //-----------------------------------------------------------------------------
    NewDesignPage::~NewDesignPage()
    {
    }


    //-----------------------------------------------------------------------------
    // Function: validate()
    //-----------------------------------------------------------------------------
    bool NewDesignPage::validate()
    {
        VLNV vlnv = vlnvEditor_->getVLNV();
        bool validVLNV = NewPage::validate();

        VLNV designVLNV(VLNV::DESIGN, vlnv.getVendor(), vlnv.getLibrary(),
            vlnv.getName().remove(".comp") + ".design", vlnv.getVersion());
        VLNV desConfVLNV(VLNV::DESIGNCONFIGURATION, vlnv.getVendor(), vlnv.getLibrary(),
            vlnv.getName().remove(".comp") + ".designcfg", vlnv.getVersion());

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

        if (!isUnusedVLNV(desConfVLNV))
        {
            showErrorForReservedVLVN(desConfVLNV);
            return false;
        }    

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: apply()
    //-----------------------------------------------------------------------------
    void NewDesignPage::apply()
    {
        emit createDesign(attributeEditor_->getProductHierarchy(), attributeEditor_->getFirmness(),
            attributeEditor_->getTags(), vlnvEditor_->getVLNV(), selectedPath());
    }

    //-----------------------------------------------------------------------------
    // Function: onPageChange()
    //-----------------------------------------------------------------------------
    bool NewDesignPage::onPageChange()
    {
        // Discard the VLNV and reset the attributes.
    #if PRODUCTHIERARCHY_IP_ONLY_20231229 == 0
        attributeEditor_->setAttributes(AL_IPXACTModels::KactusAttribute::FLAT, AL_IPXACTModels::KactusAttribute::TEMPLATE, QVector<AL_IPXACTModels::TagData>());
    #else
        attributeEditor_->setAttributes(AL_IPXACTModels::KactusAttribute::IP, AL_IPXACTModels::KactusAttribute::TEMPLATE, QVector<AL_IPXACTModels::TagData>());
    #endif
        onProductHierarchyChanged();
        return NewPage::onPageChange();
    }

    //-----------------------------------------------------------------------------
    // Function: onProductHierarchyChanged()
    //-----------------------------------------------------------------------------
    void NewDesignPage::onProductHierarchyChanged()
    {
        // Update the VLNV's library field if it is either empty or any of the predefined ones.
        VLNV vlnv = vlnvEditor_->getVLNV();

        if (vlnv.getLibrary().isEmpty())
        {
            vlnv.setLibrary(AL_IPXACTModels::KactusAttribute::hierarchyToString(attributeEditor_->getProductHierarchy()).toLower());
        }
        else
        {
            for (unsigned int i = 0; i < AL_IPXACTModels::KactusAttribute::KTS_PRODHIER_COUNT; ++i)
            {
                if (vlnv.getLibrary().toLower() ==
                    AL_IPXACTModels::KactusAttribute::hierarchyToString(static_cast<AL_IPXACTModels::KactusAttribute::ProductHierarchy>(i)).toLower())
                {
                    vlnv.setLibrary(AL_IPXACTModels::KactusAttribute::hierarchyToString(attributeEditor_->getProductHierarchy()).toLower());
                    break;
                }
            }
        }

        vlnvEditor_->setVLNV(vlnv);
    }

}; // end of 'namespace AL_UI'