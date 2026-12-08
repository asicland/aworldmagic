#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: FileTypeSettingsDialog.cpp
//-----------------------------------------------------------------------------
// Project: AWorldMagic
// Author: AWorldMagic
// Date: 05.10.2026
//
// Description:
// Modal dialog that hosts the existing File Types settings page.
//-----------------------------------------------------------------------------

#include "FileTypeSettingsDialog.h"

namespace AL_UI2
{

    //-----
    // Function: FileTypeSettingsDialog::FileTypeSettingsDialog()
    // Date: 05.10.2026
    // Host FileTypeSettingsPage with OK/Cancel. OK is wired to accept().
    //-----
    FileTypeSettingsDialog::FileTypeSettingsDialog(QWidget* parent) :
        QDialog(parent),
        _Settings(),
        _Page(new FileTypeSettingsPage(_Settings))
    {
        setWindowTitle(tr("File Types"));

        // OK and Cancel for the hosted settings page. Added: 05.10.2026
        QDialogButtonBox* buttons = new QDialogButtonBox(
            QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
        connect(buttons, &QDialogButtonBox::accepted, this, &FileTypeSettingsDialog::accept);
        connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

        QVBoxLayout* layout = new QVBoxLayout(this);
        layout->addWidget(_Page, 1);
        layout->addWidget(buttons);
        resize(800, 520);
    }

    //-----
    // Function: FileTypeSettingsDialog::accept()
    // Date: 05.10.2026
    // Keep the dialog open when the page is invalid. Apply only after accept.
    //-----
    void FileTypeSettingsDialog::accept()
    {
        if (_Page == nullptr || !_Page->validate())
        {
            return;
        }

        QDialog::accept();
        _Page->apply();
    }

} // namespace AL_UI2
