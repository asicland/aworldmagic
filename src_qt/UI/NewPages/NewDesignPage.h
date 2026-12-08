//-----------------------------------------------------------------------------
// File: NewDesignPage.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 9.6.2011
//
// Description:
// New design property page.
//-----------------------------------------------------------------------------

#pragma once

#include "NewPage.h"




namespace AL_UI
{
    class KactusAttributeEditor;
};

namespace AL_UI2
{
    //-----------------------------------------------------------------------------
    //! NewDesignPage class.
    //-----------------------------------------------------------------------------
    class AL_UI2_EXPORT NewDesignPage : public NewPage
    {
        Q_OBJECT

    public:
        /*!
         *  Constructor.
         *
         *      @param [in] libInterface The library interface.
         *      @param [in] parentDlg    The parent dialog.
         */
        NewDesignPage(AL_KactusAPI::LibraryInterface* libInterface, QWidget* parentDlg);

        /*!
         *  Destructor.
         */
        ~NewDesignPage();


        /*!
         *  Validates the contents of the page thoroughly.
         *
         *      @return True, if the contents are valid. False, if they are invalid.
         *
         *      @remarks Showing message boxes for errors is allowed.
         */
        bool validate();

        /*!
         *  Applies the changes that were done in the page.
         */
        void apply();

        /*!
         *  Called when the page is to be changed and this page would be hidden.
         *
         *      @return False, if the page change should be rejected. Otherwise true.
         */
        bool onPageChange();

    public slots:

        //! Called when the user changes the product hierarchy attribute.
        void onProductHierarchyChanged();
    

    signals:
        //! Signaled when a design should be created.
        void createDesign(AL_IPXACTModels::KactusAttribute::ProductHierarchy prodHier, AL_IPXACTModels::KactusAttribute::Firmness firmness,
            QVector<AL_IPXACTModels::TagData> tags, VLNV const& vlnv, QString const& directory);

    private:
        // Disable copying.
        NewDesignPage(NewDesignPage const& rhs);
        NewDesignPage& operator=(NewDesignPage const& rhs);
  
        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! Attribute editor.
        AL_UI::KactusAttributeEditor* attributeEditor_;
    };

    //-----------------------------------------------------------------------------

}; // end of 'namespace AL_UI'

