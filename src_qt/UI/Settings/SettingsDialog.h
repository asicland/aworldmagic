//-----------------------------------------------------------------------------
// File: SettingsDialog.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 10.6.2011
//
// Description:
// Settings dialog.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/Dialogs/propertyPageDialog/PropertyPageDialog.h>



namespace AL_UI2
{

    //-----------------------------------------------------------------------------
    //! SettingsDialog class.
    //-----------------------------------------------------------------------------
    class AL_UI2_EXPORT SettingsDialog : public PropertyPageDialog
    {
        Q_OBJECT

    public:
        /*!
         *  Constructor.
         *
         *      @param [in] parent    The parent widget.
         */
        SettingsDialog(QWidget* parent = 0);

        /*!
         *  Destructor.
         */
        virtual ~SettingsDialog() = default;

        // Disable copying.
        SettingsDialog(SettingsDialog const& rhs) = delete;
        SettingsDialog& operator=(SettingsDialog const& rhs) = delete;

        /*!
         * Save size and position, then close. Covers OK, Cancel, and the title-bar close.
         * Added: 05.10.2026
         *
         * @param [in] result QDialog::Accepted or QDialog::Rejected.
         */
        void done(int result) override;

    private:
        /*!
         * Restore the saved dialog size, or the default size when none is stored.
         * Changed: 05.10.2026 — Ignore the saved position so the dialog opens centered on the main window.
         * Added: 05.10.2026
         *
         * Dialog/Settings/geometry still holds a full geometry blob. After restoreGeometry(),
         * WA_Moved is cleared so QDialog::setVisible centers the dialog on its parent.
         */
        void restoreDialogGeometry();

        /*!
         * Store the current geometry under Dialog/Settings/geometry.
         * Changed: 05.10.2026 — The next open reuses the size only; the stored position is not applied.
         * Added: 05.10.2026
         *
         * saveGeometry() records position as well, but restoreDialogGeometry() discards it.
         */
        void saveDialogGeometry() const;

        //! The settings store.
        QSettings settings_;
    };

}; // end of 'namespace AL_UI'

//-----------------------------------------------------------------------------

