//-----------------------------------------------------------------------------
// File: NewPage.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Esko Pekkarinen
// Date: 28.8.2013
//
// Description:
// Base class for all New pages.
//-----------------------------------------------------------------------------

#pragma once





#include <UI/Dialogs/propertyPageDialog/PropertyPageView.h>

namespace AL_UI
{
    class VLNVEditor;
    class LibrarySelectorWidget;
};


namespace AL_UI2
{
    class ProjectSelectorWidget;

    //-----------------------------------------------------------------------------
    //! NewPage class.
    //-----------------------------------------------------------------------------
    class AL_UI2_EXPORT NewPage : public PropertyPageView
    {
        Q_OBJECT

    public:
        /*!
         *  Constructor.
         *
         *      @param [in] libInterface The library interface.
         *      @param [in] parentDlg    The parent dialog.
         */
        NewPage(AL_KactusAPI::LibraryInterface* libInterface, VLNV::IPXactType vlnvType, QString title = QString(), 
            QString description = QString(), QWidget* parentDlg = 0);

        /*!
         *  Destructor.
         */
        ~NewPage();

        /*!
         *  Pre-validates the contents of the page. This is used for enabling/disabling the OK button.
         *
         *      @return True, if the contents are valid and OK button should be enabled.
         *              False, if the contents are invalid and OK button should be disabled.
         *
         *      @remarks Must not show any message boxes.
         */
        virtual bool prevalidate() const;

        /*!
         *  Validates the contents of the page thoroughly.
         *
         *      @return True, if the contents are valid. False, if they are invalid.
         *
         *      @remarks Showing message boxes for errors is allowed.
         */
        virtual bool validate();

        /*!
         *  Called when the page is to be changed and this page would be hidden.
         *
         *      @return False, if the page change should be rejected. Otherwise true.
         */
        virtual bool onPageChange();
    
    public slots:

        /*!
         *  Updates the directory based on the VLNV.
         */
        void updateDirectory();

    protected:
    
        /*!
         *  Checks if the given VLNV is not found in the library.
         *
         *      @param [in] vlnv   The VLNV to check.
         *
         *      @return True, if the VLNV is not already in the library, otherwise false.
         */
        bool isUnusedVLNV(VLNV const& vlnv) const;

        /*!
         *  Gets the selected path within the library.
         *
         *      @return The selected path.
         */
        QString selectedPath() const;

        /*!
         *  Shows an error message for a VLNV already found in the library.
         *
         *      @param [in] vlnv    The reserved VLNV.     
         */
        void showErrorForReservedVLVN(VLNV const& vlnv);

        QString type2Show(VLNV::IPXactType const& type);

        //! VLNV editor.
        AL_UI::VLNVEditor* vlnvEditor_;

        //! The library interface.
        AL_KactusAPI::LibraryInterface* libInterface_;

    private:
        // Disable copying.
        NewPage(NewPage const& rhs);
        NewPage& operator=(NewPage const& rhs);

        /*!
         *  Sets the basic layout for the page.
         */
        void setupLayout();

        //! Project selector.
        ProjectSelectorWidget* projectSelector_;

        //! Library selector.
        AL_UI::LibrarySelectorWidget* librarySelector_;

        //! Page title.
        QLabel* titleLabel_;
    
        //! Page description.
        QLabel* descLabel_;

    };

    //-----------------------------------------------------------------------------

}; // end of 'namespace AL_UI'

