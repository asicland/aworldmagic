#pragma once

#include <AL_Behavior/BuildOptionsH.h>
#include <AL_Interface/Behavior_Archive.h>

namespace AL_Behavior
{
    namespace Archive
    {
        /*!
         * System tar then `{stem}.tar` + `{stem}.json` inside a password ZIP.
         * Added: 14.09.2026
         */
        class TarZip : public AL_Interface::BehaviorArchive_TarZip
        {
        public:
            TarZip() = default;

            bool PackDirectory(
                QString const& sourceDir,
                QString const& zipPath,
                QString const& password,
                QJsonObject& jsonObject,
                QString& errorMessage) override;

            bool PackNamedFolder(
                QString const& parentDir,
                QString const& folderName,
                QString const& zipPath,
                QString const& password,
                QJsonObject& jsonObject,
                QString& errorMessage) override;

            bool UnpackToDirectory(
                QString const& zipPath,
                QString const& destDir,
                QString const& password,
                QString const& expectedKind,
                QJsonObject& outJson,
                QString& errorMessage) override;

            /*!
             * Read and validate the zip specification JSON without extracting the tar.
             * Added: 15.09.2026
             */
            bool ReadSpecJson(
                QString const& zipPath,
                QString const& password,
                QString const& expectedKind,
                QJsonObject& outJson,
                QString& errorMessage) override;

            bool CopyTree(
                QString const& sourceDir,
                QString const& destDir,
                QString& errorMessage) override;

            bool ArchiveIsEncrypted(QString const& zipPath) const override;
        };
    }
}
