#pragma once

namespace AL_Interface
{
    /*!
     * Pack/unpack a password ZIP that holds only `{stem}.tar` + `{stem}.json`.
     * Added: 14.09.2026
     *
     * G-Lib and Project share this API so tar argv, zip membership, JSON
     * presence, and kind/format checks live in one Behavior implementation.
     */
    class AL_INTERFACE_EXPORT BehaviorArchive_TarZip
    {
    public:
        explicit BehaviorArchive_TarZip();
        virtual ~BehaviorArchive_TarZip() = default;

        /*!
         * JSON `kind` for Global Library archives.
         * Added: 14.09.2026
         * Changed: 14.09.2026 — Inline so UI/Model do not import these from AL_Interface.dll.
         */
        static QString KindGlobalLibrary()
        {
            return QStringLiteral("globalLibrary");
        }
        /*!
         * JSON `kind` for Project archives.
         * Added: 14.09.2026
         * Changed: 14.09.2026 — Inline so UI/Model do not import these from AL_Interface.dll.
         */
        static QString KindProject()
        {
            return QStringLiteral("project");
        }
        /*!
         * JSON `format` for Global Library tar+zip archives.
         * Added: 14.09.2026
         * Changed: 14.09.2026 — Inline so UI/Model do not import these from AL_Interface.dll.
         */
        static QString FormatGlibTarZip()
        {
            return QStringLiteral("awm-glib-tarzip");
        }
        /*!
         * JSON `format` for Project tar+zip archives.
         * Added: 14.09.2026
         * Changed: 14.09.2026 — Inline so UI/Model do not import these from AL_Interface.dll.
         */
        static QString FormatProjectTarZip()
        {
            return QStringLiteral("awm-project-tarzip");
        }

        /*!
         * Create `{stem}.tar` from sourceDir (tar -C sourceDir .) and zip it
         * with `{stem}.json`. stem is the zip basename.
         * Added: 14.09.2026
         *
         * Caller fills G-Lib/Project fields on jsonObject (format, kind,
         * entries or projectFolderName). This call sets tarFileName and
         * version, then writes only those two files into zipPath.
         *
         * @param [in] sourceDir Directory whose contents become the tar root.
         * @param [in] zipPath Destination .zip path.
         * @param [in] password ZipCrypto password; empty writes a plain ZIP.
         * @param [in,out] jsonObject Spec written as `{stem}.json`.
         * @param [out] errorMessage Failure text when returning false.
         * @return True when the zip contains stem.tar and stem.json.
         */
        virtual bool PackDirectory(
            QString const& sourceDir,
            QString const& zipPath,
            QString const& password,
            QJsonObject& jsonObject,
            QString& errorMessage) = 0;

        /*!
         * Create `{stem}.tar` as `tar -C parentDir folderName` then zip with JSON.
         * Added: 14.09.2026
         *
         * @param [in] parentDir Directory that contains folderName.
         * @param [in] folderName Single top-level folder stored in the tar.
         * @param [in] zipPath Destination .zip path.
         * @param [in] password ZipCrypto password; empty writes a plain ZIP.
         * @param [in,out] jsonObject Spec written as `{stem}.json`.
         * @param [out] errorMessage Failure text when returning false.
         * @return True when the zip contains stem.tar and stem.json.
         */
        virtual bool PackNamedFolder(
            QString const& parentDir,
            QString const& folderName,
            QString const& zipPath,
            QString const& password,
            QJsonObject& jsonObject,
            QString& errorMessage) = 0;

        /*!
         * Read the zip spec JSON, reject a missing or wrong-kind spec, then
         * extract tarFileName into destDir. Does not extract tar when JSON fails.
         * Added: 14.09.2026
         *
         * @param [in] zipPath Source .zip path.
         * @param [in] destDir Directory passed to tar -xf -C.
         * @param [in] password ZipCrypto password; unused for plain ZIPs.
         * @param [in] expectedKind KindGlobalLibrary() or KindProject().
         * @param [out] outJson Parsed spec object on success.
         * @param [out] errorMessage Failure text when returning false.
         * @return True when JSON matched expectedKind and tar extracted.
         */
        virtual bool UnpackToDirectory(
            QString const& zipPath,
            QString const& destDir,
            QString const& password,
            QString const& expectedKind,
            QJsonObject& outJson,
            QString& errorMessage) = 0;

        /*!
         * Read and validate the zip specification JSON without extracting the tar.
         * Added: 15.09.2026
         *
         * Used by Project Import to resolve projectFolderName and reject bad ZIPs
         * before UnpackToDirectory.
         *
         * @param [in] zipPath Source .zip path.
         * @param [in] password ZipCrypto password; unused for plain ZIPs.
         * @param [in] expectedKind KindGlobalLibrary() or KindProject().
         * @param [out] outJson Parsed spec object on success.
         * @param [out] errorMessage Failure text when returning false.
         * @return True when JSON matched expectedKind.
         */
        virtual bool ReadSpecJson(
            QString const& zipPath,
            QString const& password,
            QString const& expectedKind,
            QJsonObject& outJson,
            QString& errorMessage) = 0;

        /*!
         * Copy sourceDir into destDir (Linux `cp -a` preserves symlinks).
         * Added: 14.09.2026
         *
         * @param [in] sourceDir Existing directory to copy.
         * @param [in] destDir Destination directory (created if needed).
         * @param [out] errorMessage Failure text when returning false.
         * @return True when the tree was copied.
         */
        virtual bool CopyTree(
            QString const& sourceDir,
            QString const& destDir,
            QString& errorMessage) = 0;

        /*!
         * True when any zip entry has the traditional ZipCrypto flag.
         * Added: 14.09.2026
         *
         * @param [in] zipPath Source .zip path.
         * @return True when a password is required to extract files.
         */
        virtual bool ArchiveIsEncrypted(QString const& zipPath) const = 0;
    };

}; // end of 'namespace AL_Interface'
