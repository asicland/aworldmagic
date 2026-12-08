#pragma once

#include <UI/BuildOptionsH.h>
#include <AL_Comm/Props/AwmProperties.h>

namespace AL_UI
{
    /*!
     * Shared Project Import/Export ZIP file-dialog last directory (QSettings).
     * Added: 15.09.2026
     */
    namespace ProjectZipDialogPath
    {
        //! QSettings key shared by Project Import and Export. Added: 15.09.2026
        inline QString SettingsKey()
        {
            return QStringLiteral("Dialog/Project/Zip/lastDirectory");
        }

        /*!
         * Parent of the open project, or AMagic project root when none is open.
         * Added: 15.09.2026
         */
        inline QString FallbackDirectory()
        {
            QString const projectDir = AwmProperties::Inst()->Project_Default()->Dir();
            if (!projectDir.isEmpty())
            {
                QDir dir(projectDir);
                if (dir.cdUp())
                {
                    QString const parent = dir.absolutePath();
                    if (!parent.isEmpty() && QDir(parent).exists())
                    {
                        return parent;
                    }
                }
            }
            return AwmProperties::Inst()->getDir_AMagic_project();
        }

        /*!
         * Last Import/Export ZIP folder if it still exists; else fallback.
         * Added: 15.09.2026
         */
        inline QString Load(QString const& fallbackDirectory)
        {
            QString const stored = QSettings().value(SettingsKey()).toString();
            if (!stored.isEmpty() && QDir(stored).exists())
            {
                return stored;
            }
            return fallbackDirectory;
        }

        /*!
         * Remember the folder of a chosen ZIP for the next Import/Export dialog.
         * Added: 15.09.2026
         */
        inline void Save(QString const& zipPath)
        {
            QString const directory = QFileInfo(zipPath).absolutePath();
            if (directory.isEmpty() || !QDir(directory).exists())
            {
                return;
            }
            QSettings().setValue(SettingsKey(), directory);
        }
    }
}
