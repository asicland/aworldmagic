//-----------------------------------------------------------------------------
// File: FileTypeSettingsDialog.h
//-----------------------------------------------------------------------------
// Project: AWorldMagic
// Author: AWorldMagic
// Date: 05.10.2026
//
// Description:
// Modal dialog that hosts the existing File Types settings page.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>
#include "FileTypeSettingsPage.h"

namespace AL_UI2
{

    /*!
     * Modal dialog for the File Types settings table.
     * Added: 05.10.2026
     *
     * OK validates and applies the hosted FileTypeSettingsPage into QSettings.
     * Cancel leaves stored file-type settings unchanged.
     */
    class AL_UI2_EXPORT FileTypeSettingsDialog : public QDialog
    {
        Q_OBJECT

    public:
        /*!
         * Constructor.
         * Added: 05.10.2026
         *
         * @param [in] parent Parent widget. Typically the main window.
         */
        explicit FileTypeSettingsDialog(QWidget* parent = nullptr);

        /*!
         * Destructor.
         */
        ~FileTypeSettingsDialog() override = default;

        FileTypeSettingsDialog(FileTypeSettingsDialog const& rhs) = delete;
        FileTypeSettingsDialog& operator=(FileTypeSettingsDialog const& rhs) = delete;

    private:
        //! Application settings store shared with the hosted page. Added: 05.10.2026
        QSettings _Settings;

        //! File type table. OK writes this page into _Settings. Added: 05.10.2026
        FileTypeSettingsPage* _Page;

    public slots:
        /*!
         * Validate the page, then apply it and close.
         * Added: 05.10.2026
         */
        void accept() override;
    };

} // namespace AL_UI2

