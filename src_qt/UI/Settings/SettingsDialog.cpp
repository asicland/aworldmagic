#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: SettingsDialog.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 10.6.2011
//
// Description:
// Settings dialog.
//-----------------------------------------------------------------------------

#include "SettingsDialog.h"

#include "GeneralSettingsPage.h"
#if CODEEDITORSETTINGSPAGE_SUPPORT_20240103 == 1
#include "CodeEditorSettingsPage.h"
#endif
#include "NamingPolicySettingsPage.h"
#include "PluginSettingsPage.h"
#include "FileTypeSettingsPage.h"
#include "K2EnvVariableSettingsPage.h"
#include "ComponentEditorSettingsPage.h"

namespace AL_UI2
{

    //-----------------------------------------------------------------------------
    // Function: SettingsDialog()
    //-----------------------------------------------------------------------------
    SettingsDialog::SettingsDialog(QWidget* parent): 
    PropertyPageDialog(QSize(24, 24), 1, VIEW_LIST, APPLY_ALL, parent)
    {
        setWindowTitle(tr("Settings"));

        addPage(QIcon(":resources/Res/configuration.png"), tr("General"),
            new GeneralSettingsPage(settings_));

        addPage(QIcon(":resources/Res/naming-policy.png"), tr("Naming Policies"),
            new NamingPolicySettingsPage(settings_));

    #if CODEEDITORSETTINGSPAGE_SUPPORT_20240103 == 1
        addPage(QIcon(":resources/Res/settings-code_editor.png"), tr("Code Editor"),
                new CodeEditorSettingsPage(settings_));
    #endif

        addPage(QIcon(":resources/Res/settings-visibilities.png"), tr("Component Editor Visibilities"),
            new ComponentEditorSettingsPage(settings_));

        addPage(QIcon(":resources/Res/settings-file_types.png"), tr("File Types"),
                new FileTypeSettingsPage(settings_));

        addPage(QIcon(":resources/Res/settings-plugins.png"), tr("Plugins"),
                new PluginSettingsPage(settings_));

         addPage(QIcon(":resources/Res/settings-environment_vars.png"), tr("Environment variables"),
		     new K2EnvVariableSettingsPage(settings_));

        finalizePages();
        restoreDialogGeometry();
    }

    //-----
    // Function: SettingsDialog::done()
    // Date: 05.10.2026
    // Persist geometry before OK, Cancel, or the title-bar close hides the dialog.
    //-----
    void SettingsDialog::done(int result)
    {
        saveDialogGeometry();
        PropertyPageDialog::done(result);
    }

    //-----
    // Function: SettingsDialog::restoreDialogGeometry()
    // Changed: 05.10.2026 — Keep the saved size and clear WA_Moved so the dialog
    // is centered on the main window instead of the last screen position.
    // Date: 05.10.2026
    // Load Dialog/Settings/geometry. First open uses the default size.
    //-----
    void SettingsDialog::restoreDialogGeometry()
    {
        const QByteArray geometry = QSettings().value(
            QStringLiteral("Dialog/Settings/geometry")).toByteArray();
        if (!geometry.isEmpty() && restoreGeometry(geometry))
        {
            // Changed: 05.10.2026 — restoreGeometry() sets WA_Moved, which pins the
            // last position. Clear it so QDialog centers on the parent main window.
            setAttribute(Qt::WA_Moved, false);
            return;
        }

        // Changed: 05.10.2026 — sizeHint width and minimumHeight collapsed the
        // dialog. Default matches the General page size in the reference layout.
        resize(1450 / 2, 880 / 2);
    }

    //-----
    // Function: SettingsDialog::saveDialogGeometry()
    // Changed: 05.10.2026 — Geometry is still stored, but the next open reuses size only.
    // Date: 05.10.2026
    // Store current size and position for the next Settings dialog open.
    //-----
    void SettingsDialog::saveDialogGeometry() const
    {
        QSettings().setValue(QStringLiteral("Dialog/Settings/geometry"), saveGeometry());
    }

}; // end of 'namespace AL_UI'
