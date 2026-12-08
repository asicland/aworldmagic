//-----------------------------------------------------------------------------
// File: ExportSWDialog.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Joni-Matti Maatta
// Date: 14.8.2012
//
// Description:
// Dialog for exporting SW from system design.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/Widgets/vlnvEditor/VLNVEditor.h>
#include <UI/Widgets/LibrarySelectorWidget/LibrarySelectorWidget.h>








namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Dialog for configuring settings how to switch HW for a system design.
    //-----------------------------------------------------------------------------
    class ExportSWDialog : public QDialog
    {
        Q_OBJECT

    public:
        /*!
         *  Constructor.
         *
         *      @param [in] lh         The library interface.
         *      @param [in] parent     The parent widget.
         */
        ExportSWDialog(AL_KactusAPI::LibraryInterface* lh, QWidget* parent);

        /*!
         *  Destructor.
         */
        ~ExportSWDialog();

        /*!
         *  Returns the base VLNV for sysdesign and sysdesigncfg.
         */
        VLNV getVLNV() const;

        /*!
         *  Returns the selected path for new IP-XACT objects.
         */
        QString getPath() const;

    private slots:
        /*!
         *  Called when the user presses OK button.
         */
        virtual void accept();

        /*!
         *  Updates the directory based on the current VLNV.
         */
        void updateDirectory();

        /*!
         *  Validates the contents of the dialog and enables/disables the OK button based on the validation result.
         */
        void validate();

    private:
        // Disable copying.
        ExportSWDialog(ExportSWDialog const& rhs);
        ExportSWDialog& operator=(ExportSWDialog const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The library interface.
        AL_KactusAPI::LibraryInterface* lh_;

        //! The new HW component.
        QSharedPointer<AL_IPXACTModels::Component> component_;

        //! Label for information text.
        QLabel* infoLabel_;

        //! VLNV editor for system component VLNV.
        VLNVEditor* vlnvEdit_;

        //! The editor to select the directory to save to. 
        LibrarySelectorWidget* directoryEditor_;

        //! Button box for OK and Cancel buttons.
        QDialogButtonBox* buttonBox_;

        //! The layout for the UI widgets.
        QVBoxLayout* layout_;
    };

    //-----------------------------------------------------------------------------

};// end of 'namespace AL_UI'

