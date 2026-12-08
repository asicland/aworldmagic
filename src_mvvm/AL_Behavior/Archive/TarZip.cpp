#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/Archive/TarZip.h>
#include <AL_Behavior/Archive/ZipCryptoWriter.h>

#include "xlsxzipwriter_p.h"
#include "xlsxzipreader_p.h"

namespace AL_Behavior
{
    namespace Archive
    {
        namespace
        {
            // Forward-slash zip path with no leading ./ or /. Added: 14.09.2026
            QString NormalizeZipPath(QString archivePath)
            {
                archivePath.replace(QLatin1Char('\\'), QLatin1Char('/'));
                while (archivePath.startsWith(QStringLiteral("./")))
                {
                    archivePath = archivePath.mid(2);
                }
                while (archivePath.startsWith(QLatin1Char('/')))
                {
                    archivePath = archivePath.mid(1);
                }
                return archivePath;
            }

            // Windows bsdtar; Linux GNU tar invoked directly (not csh). Added: 14.09.2026
            QString TarExecutable()
            {
#if (AWM_OS==AWM_OS_WIN)
                return QStringLiteral("C:/Windows/System32/tar.exe");
#else
                return QStringLiteral("tar");
#endif
            }

            // Run system tar; capture stderr on non-zero exit. Added: 14.09.2026
            bool RunTar(QStringList const& arguments, QString& errorMessage)
            {
                QProcess process;
                process.start(TarExecutable(), arguments);
                if (!process.waitForFinished(-1))
                {
                    errorMessage = QStringLiteral("Failed to run tar: %1")
                        .arg(process.errorString());
                    return false;
                }
                if (process.exitStatus() != QProcess::NormalExit || process.exitCode() != 0)
                {
                    QString const stderrText =
                        QString::fromLocal8Bit(process.readAllStandardError()).trimmed();
                    errorMessage = stderrText.isEmpty()
                        ? QStringLiteral("tar failed with exit code %1.").arg(process.exitCode())
                        : stderrText;
                    return false;
                }
                return true;
            }

            // zip basename without .zip — used for stem.tar / stem.json. Added: 14.09.2026
            QString ZipStem(QString const& zipPath)
            {
                return QFileInfo(zipPath).completeBaseName();
            }

            // Require format/kind pair for G-Lib vs Project. Added: 14.09.2026
            bool ValidateKindAndFormat(
                QString const& kind,
                QString const& format,
                QString& errorMessage)
            {
                if (kind == AL_Interface::BehaviorArchive_TarZip::KindGlobalLibrary())
                {
                    if (format != AL_Interface::BehaviorArchive_TarZip::FormatGlibTarZip())
                    {
                        errorMessage = QStringLiteral(
                            "Invalid archive: format does not match Global Library.");
                        return false;
                    }
                    return true;
                }
                if (kind == AL_Interface::BehaviorArchive_TarZip::KindProject())
                {
                    if (format != AL_Interface::BehaviorArchive_TarZip::FormatProjectTarZip())
                    {
                        errorMessage = QStringLiteral(
                            "Invalid archive: format does not match Project.");
                        return false;
                    }
                    return true;
                }
                errorMessage = QStringLiteral("Invalid archive: unknown kind '%1'.").arg(kind);
                return false;
            }

            // Fill tarFileName/version then require a known kind/format pair. Added: 14.09.2026
            bool FinalizeSpecJson(
                QJsonObject& jsonObject,
                QString const& tarFileName,
                QString& errorMessage)
            {
                jsonObject.insert(QStringLiteral("tarFileName"), tarFileName);
                if (!jsonObject.contains(QStringLiteral("version")))
                {
                    jsonObject.insert(QStringLiteral("version"), 1);
                }
                QString const kind = jsonObject.value(QStringLiteral("kind")).toString();
                QString const format = jsonObject.value(QStringLiteral("format")).toString();
                if (kind.isEmpty() || format.isEmpty())
                {
                    errorMessage = QStringLiteral(
                        "Invalid archive: specification JSON is missing kind or format.");
                    return false;
                }
                return ValidateKindAndFormat(kind, format, errorMessage);
            }

            // Write only stem.tar + stem.json into zipPath. Added: 14.09.2026
            bool WriteTarJsonZip(
                QString const& zipPath,
                QString const& password,
                QString const& tarFileName,
                QByteArray const& tarBytes,
                QString const& jsonFileName,
                QByteArray const& jsonBytes,
                QString& errorMessage)
            {
                QString const zipParent = QFileInfo(zipPath).absolutePath();
                if (!zipParent.isEmpty() && !QDir().mkpath(zipParent))
                {
                    errorMessage = QStringLiteral("Cannot create folder: %1").arg(zipParent);
                    return false;
                }
                bool const useCrypto = !password.isEmpty();
                if (useCrypto)
                {
                    ZipCryptoWriter writer(zipPath, password);
                    if (writer.Error())
                    {
                        errorMessage = QStringLiteral("Cannot create ZIP file: %1").arg(zipPath);
                        return false;
                    }
                    writer.AddFile(tarFileName, tarBytes);
                    writer.AddFile(jsonFileName, jsonBytes);
                    writer.Close();
                    if (writer.Error())
                    {
                        errorMessage = QStringLiteral("ZIP writer error: %1").arg(zipPath);
                        return false;
                    }
                    return true;
                }

                QXlsx::ZipWriter writer(zipPath);
                if (writer.error())
                {
                    errorMessage = QStringLiteral("Cannot create ZIP file: %1").arg(zipPath);
                    return false;
                }
                writer.addFile(tarFileName, tarBytes);
                writer.addFile(jsonFileName, jsonBytes);
                writer.close();
                if (writer.error())
                {
                    errorMessage = QStringLiteral("ZIP writer error: %1").arg(zipPath);
                    return false;
                }
                return true;
            }

            // Read a zip entry as bytes; map wrong password to a clear error. Added: 14.09.2026
            struct ZipOpen
            {
                std::unique_ptr<ZipCryptoReader> cryptoReader;
                std::unique_ptr<QXlsx::ZipReader> plainReader;
                bool encrypted = false;

                bool Open(QString const& zipPath, QString const& password, QString& errorMessage)
                {
                    encrypted = ZipCryptoReader::ArchiveIsEncrypted(zipPath);
                    if (encrypted)
                    {
                        cryptoReader = std::make_unique<ZipCryptoReader>(zipPath, password);
                        if (!cryptoReader->Exists())
                        {
                            errorMessage = QStringLiteral("Cannot open ZIP file: %1").arg(zipPath);
                            return false;
                        }
                        return true;
                    }
                    plainReader = std::make_unique<QXlsx::ZipReader>(zipPath);
                    if (!plainReader->exists())
                    {
                        errorMessage = QStringLiteral("Cannot open ZIP file: %1").arg(zipPath);
                        return false;
                    }
                    return true;
                }

                QStringList FilePaths() const
                {
                    return encrypted ? cryptoReader->FilePaths() : plainReader->filePaths();
                }

                QByteArray FileData(QString const& archivePath, QString& errorMessage)
                {
                    if (encrypted)
                    {
                        QByteArray const data = cryptoReader->FileData(archivePath);
                        if (cryptoReader->PasswordRejected())
                        {
                            errorMessage = QStringLiteral("Incorrect ZIP password.");
                            return QByteArray();
                        }
                        if (cryptoReader->Error())
                        {
                            errorMessage = QStringLiteral("Failed to extract ZIP entry: %1")
                                .arg(archivePath);
                            return QByteArray();
                        }
                        return data;
                    }
                    return plainReader->fileData(archivePath);
                }
            };

            // Windows recursive copy (files and directories). Added: 14.09.2026
            bool CopyTreeWindows(
                QString const& sourceDir,
                QString const& destDir,
                QString& errorMessage)
            {
                QDir source(sourceDir);
                if (!source.exists())
                {
                    errorMessage = QStringLiteral("Source folder not found: %1").arg(sourceDir);
                    return false;
                }
                if (!QDir().mkpath(destDir))
                {
                    errorMessage = QStringLiteral("Cannot create folder: %1").arg(destDir);
                    return false;
                }

                QDirIterator it(
                    sourceDir,
                    QDir::Files | QDir::Dirs | QDir::Hidden | QDir::NoDotAndDotDot,
                    QDirIterator::Subdirectories);
                while (it.hasNext())
                {
                    it.next();
                    QFileInfo const info = it.fileInfo();
                    QString const relativePath = source.relativeFilePath(info.filePath());
                    QString const destPath = QDir(destDir).filePath(relativePath);
                    if (info.isDir())
                    {
                        if (!QDir().mkpath(destPath))
                        {
                            errorMessage = QStringLiteral("Cannot create folder: %1").arg(destPath);
                            return false;
                        }
                        continue;
                    }
                    if (!QDir().mkpath(QFileInfo(destPath).absolutePath()))
                    {
                        errorMessage = QStringLiteral("Cannot create folder: %1")
                            .arg(QFileInfo(destPath).absolutePath());
                        return false;
                    }
                    if (QFile::exists(destPath) && !QFile::remove(destPath))
                    {
                        errorMessage = QStringLiteral("Cannot overwrite file: %1").arg(destPath);
                        return false;
                    }
                    if (!QFile::copy(info.filePath(), destPath))
                    {
                        errorMessage = QStringLiteral("Cannot copy file: %1").arg(info.filePath());
                        return false;
                    }
                }
                return true;
            }
        }

        //-----
        // Function: TarZip::PackDirectory()
        // Date: 14.09.2026
        // tar -cf stem.tar -C sourceDir . then zip only stem.tar + stem.json.
        //-----
        bool TarZip::PackDirectory(
            QString const& sourceDir,
            QString const& zipPath,
            QString const& password,
            QJsonObject& jsonObject,
            QString& errorMessage)
        {
            if (sourceDir.isEmpty() || !QDir(sourceDir).exists())
            {
                errorMessage = QStringLiteral("Source folder not found: %1").arg(sourceDir);
                return false;
            }
            if (zipPath.isEmpty())
            {
                errorMessage = QStringLiteral("ZIP path is empty.");
                return false;
            }

            QString const stem = ZipStem(zipPath);
            if (stem.isEmpty())
            {
                errorMessage = QStringLiteral("ZIP file name is empty: %1").arg(zipPath);
                return false;
            }
            QString const tarFileName = stem + QStringLiteral(".tar");
            QString const jsonFileName = stem + QStringLiteral(".json");
            if (!FinalizeSpecJson(jsonObject, tarFileName, errorMessage))
            {
                return false;
            }

            QTemporaryDir tempDir;
            if (!tempDir.isValid())
            {
                errorMessage = QStringLiteral("Cannot create temporary directory.");
                return false;
            }
            QString const tarPath = tempDir.filePath(tarFileName);
            QStringList tarArgs;
            tarArgs << QStringLiteral("-cf") << tarPath
                << QStringLiteral("-C") << sourceDir
                << QStringLiteral(".");
            if (!RunTar(tarArgs, errorMessage))
            {
                return false;
            }

            QFile tarFile(tarPath);
            if (!tarFile.open(QIODevice::ReadOnly))
            {
                errorMessage = QStringLiteral("Cannot read tar file: %1").arg(tarPath);
                return false;
            }
            QByteArray const tarBytes = tarFile.readAll();
            tarFile.close();
            QByteArray const jsonBytes =
                QJsonDocument(jsonObject).toJson(QJsonDocument::Indented);
            return WriteTarJsonZip(
                zipPath, password, tarFileName, tarBytes, jsonFileName, jsonBytes, errorMessage);
        }

        //-----
        // Function: TarZip::PackNamedFolder()
        // Date: 14.09.2026
        // tar -cf stem.tar -C parentDir folderName then zip stem.tar + stem.json.
        //-----
        bool TarZip::PackNamedFolder(
            QString const& parentDir,
            QString const& folderName,
            QString const& zipPath,
            QString const& password,
            QJsonObject& jsonObject,
            QString& errorMessage)
        {
            if (parentDir.isEmpty() || !QDir(parentDir).exists())
            {
                errorMessage = QStringLiteral("Parent folder not found: %1").arg(parentDir);
                return false;
            }
            if (folderName.isEmpty())
            {
                errorMessage = QStringLiteral("Project folder name is empty.");
                return false;
            }
            QString const sourceFolder = QDir(parentDir).filePath(folderName);
            if (!QDir(sourceFolder).exists())
            {
                errorMessage = QStringLiteral("Project folder not found: %1").arg(sourceFolder);
                return false;
            }
            if (zipPath.isEmpty())
            {
                errorMessage = QStringLiteral("ZIP path is empty.");
                return false;
            }

            QString const stem = ZipStem(zipPath);
            if (stem.isEmpty())
            {
                errorMessage = QStringLiteral("ZIP file name is empty: %1").arg(zipPath);
                return false;
            }
            QString const tarFileName = stem + QStringLiteral(".tar");
            QString const jsonFileName = stem + QStringLiteral(".json");
            if (!jsonObject.contains(QStringLiteral("projectFolderName")))
            {
                jsonObject.insert(QStringLiteral("projectFolderName"), folderName);
            }
            if (!FinalizeSpecJson(jsonObject, tarFileName, errorMessage))
            {
                return false;
            }

            QTemporaryDir tempDir;
            if (!tempDir.isValid())
            {
                errorMessage = QStringLiteral("Cannot create temporary directory.");
                return false;
            }
            QString const tarPath = tempDir.filePath(tarFileName);
            QStringList tarArgs;
            tarArgs << QStringLiteral("-cf") << tarPath
                << QStringLiteral("-C") << parentDir
                << folderName;
            if (!RunTar(tarArgs, errorMessage))
            {
                return false;
            }

            QFile tarFile(tarPath);
            if (!tarFile.open(QIODevice::ReadOnly))
            {
                errorMessage = QStringLiteral("Cannot read tar file: %1").arg(tarPath);
                return false;
            }
            QByteArray const tarBytes = tarFile.readAll();
            tarFile.close();
            QByteArray const jsonBytes =
                QJsonDocument(jsonObject).toJson(QJsonDocument::Indented);
            return WriteTarJsonZip(
                zipPath, password, tarFileName, tarBytes, jsonFileName, jsonBytes, errorMessage);
        }

        //-----
        // Function: TarZip::ReadSpecJson()
        // Date: 15.09.2026
        // Require exactly one root *.json; validate kind/format; do not extract tar.
        //-----
        bool TarZip::ReadSpecJson(
            QString const& zipPath,
            QString const& password,
            QString const& expectedKind,
            QJsonObject& outJson,
            QString& errorMessage)
        {
            outJson = QJsonObject();
            if (zipPath.isEmpty() || !QFile::exists(zipPath))
            {
                errorMessage = QStringLiteral("ZIP file not found: %1").arg(zipPath);
                return false;
            }

            ZipOpen zip;
            if (!zip.Open(zipPath, password, errorMessage))
            {
                return false;
            }

            QStringList const archivePaths = zip.FilePaths();
            QStringList jsonArchivePaths;
            for (QString const& archivePath : archivePaths)
            {
                QString const normalized = NormalizeZipPath(archivePath);
                if (normalized.contains(QLatin1Char('/')))
                {
                    continue;
                }
                if (normalized.endsWith(QStringLiteral(".json"), Qt::CaseInsensitive))
                {
                    jsonArchivePaths.append(archivePath);
                }
            }
            if (jsonArchivePaths.isEmpty())
            {
                errorMessage = QStringLiteral(
                    "Invalid archive: specification JSON is missing.");
                return false;
            }
            if (jsonArchivePaths.size() != 1)
            {
                errorMessage = QStringLiteral(
                    "Invalid archive: specification JSON must be a single file.");
                return false;
            }

            QByteArray const jsonBytes = zip.FileData(jsonArchivePaths.first(), errorMessage);
            if (jsonBytes.isEmpty() && !errorMessage.isEmpty())
            {
                return false;
            }
            QJsonParseError parseError;
            QJsonDocument const jsonDoc = QJsonDocument::fromJson(jsonBytes, &parseError);
            if (parseError.error != QJsonParseError::NoError || !jsonDoc.isObject())
            {
                errorMessage = QStringLiteral("Invalid archive: specification JSON is missing.");
                return false;
            }

            QJsonObject const root = jsonDoc.object();
            QString const kind = root.value(QStringLiteral("kind")).toString();
            QString const format = root.value(QStringLiteral("format")).toString();
            if (kind.isEmpty() || format.isEmpty())
            {
                errorMessage = QStringLiteral("Invalid archive: specification JSON is missing.");
                return false;
            }
            if (!ValidateKindAndFormat(kind, format, errorMessage))
            {
                return false;
            }
            if (kind != expectedKind)
            {
                errorMessage = QStringLiteral("Archive kind mismatch: expected %1, found %2.")
                    .arg(expectedKind, kind);
                return false;
            }

            outJson = root;
            return true;
        }

        //-----
        // Function: TarZip::UnpackToDirectory()
        // Date: 14.09.2026
        // Require exactly one root *.json; abort before tar -xf when spec is missing
        // or kind/format does not match expectedKind.
        // Changed: 15.09.2026 — Spec validation via ReadSpecJson before tar extract.
        //-----
        bool TarZip::UnpackToDirectory(
            QString const& zipPath,
            QString const& destDir,
            QString const& password,
            QString const& expectedKind,
            QJsonObject& outJson,
            QString& errorMessage)
        {
            outJson = QJsonObject();
            if (!ReadSpecJson(zipPath, password, expectedKind, outJson, errorMessage))
            {
                return false;
            }
            if (destDir.isEmpty())
            {
                errorMessage = QStringLiteral("Destination folder is empty.");
                return false;
            }
            if (!QDir().mkpath(destDir))
            {
                errorMessage = QStringLiteral("Cannot create folder: %1").arg(destDir);
                return false;
            }

            ZipOpen zip;
            if (!zip.Open(zipPath, password, errorMessage))
            {
                return false;
            }

            QStringList const archivePaths = zip.FilePaths();
            QString tarFileName = outJson.value(QStringLiteral("tarFileName")).toString();
            if (tarFileName.isEmpty())
            {
                tarFileName = ZipStem(zipPath) + QStringLiteral(".tar");
            }
            tarFileName = NormalizeZipPath(tarFileName);

            QString tarArchivePath;
            for (QString const& archivePath : archivePaths)
            {
                if (NormalizeZipPath(archivePath).compare(tarFileName, Qt::CaseInsensitive) == 0)
                {
                    tarArchivePath = archivePath;
                    break;
                }
            }
            if (tarArchivePath.isEmpty())
            {
                errorMessage = QStringLiteral("Invalid archive: tar file '%1' is missing.")
                    .arg(tarFileName);
                return false;
            }

            QByteArray const tarBytes = zip.FileData(tarArchivePath, errorMessage);
            if (tarBytes.isEmpty())
            {
                if (errorMessage.isEmpty())
                {
                    errorMessage = QStringLiteral("Failed to extract tar file: %1").arg(tarFileName);
                }
                return false;
            }

            QTemporaryDir tempDir;
            if (!tempDir.isValid())
            {
                errorMessage = QStringLiteral("Cannot create temporary directory.");
                return false;
            }
            QString const tarPath = tempDir.filePath(QFileInfo(tarFileName).fileName());
            QFile tarFile(tarPath);
            if (!tarFile.open(QIODevice::WriteOnly | QIODevice::Truncate))
            {
                errorMessage = QStringLiteral("Cannot write tar file: %1").arg(tarPath);
                return false;
            }
            if (tarFile.write(tarBytes) != tarBytes.size())
            {
                errorMessage = QStringLiteral("Failed to write tar file: %1").arg(tarPath);
                return false;
            }
            tarFile.close();

            QStringList tarArgs;
            tarArgs << QStringLiteral("-xf") << tarPath
                << QStringLiteral("-C") << destDir;
            if (!RunTar(tarArgs, errorMessage))
            {
                return false;
            }

            return true;
        }

        //-----
        // Function: TarZip::CopyTree()
        // Date: 14.09.2026
        // Linux cp -a preserves symlinks; Windows copies files via QDirIterator.
        //-----
        bool TarZip::CopyTree(
            QString const& sourceDir,
            QString const& destDir,
            QString& errorMessage)
        {
            if (sourceDir.isEmpty() || !QDir(sourceDir).exists())
            {
                errorMessage = QStringLiteral("Source folder not found: %1").arg(sourceDir);
                return false;
            }
#if (AWM_OS==AWM_OS_WIN)
            return CopyTreeWindows(sourceDir, destDir, errorMessage);
#else
            if (!QDir().mkpath(destDir))
            {
                errorMessage = QStringLiteral("Cannot create folder: %1").arg(destDir);
                return false;
            }
            QString const sourceArg = QDir::cleanPath(sourceDir) + QStringLiteral("/.");
            QProcess process;
            process.start(QStringLiteral("cp"), QStringList()
                << QStringLiteral("-a")
                << sourceArg
                << destDir);
            if (!process.waitForFinished(-1))
            {
                errorMessage = QStringLiteral("Failed to copy folder: %1").arg(sourceDir);
                return false;
            }
            if (process.exitStatus() != QProcess::NormalExit || process.exitCode() != 0)
            {
                QString const stderrText =
                    QString::fromLocal8Bit(process.readAllStandardError()).trimmed();
                errorMessage = stderrText.isEmpty()
                    ? QStringLiteral("Failed to copy folder: %1").arg(sourceDir)
                    : stderrText;
                return false;
            }
            return true;
#endif
        }

        //-----
        // Function: TarZip::ArchiveIsEncrypted()
        // Date: 14.09.2026
        // Central directory GP bit 0; used by Import password UI.
        //-----
        bool TarZip::ArchiveIsEncrypted(QString const& zipPath) const
        {
            return ZipCryptoReader::ArchiveIsEncrypted(zipPath);
        }
    }
}
