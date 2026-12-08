#include <AL_Model/BuildOptions.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Comm/AwmAppLifecycle.h>
#include <AL_Signal2/AwmSignal2.h>



#include <UI/LibraryItemSelectionFactory.h>
#include <UI/Dialogs/ObjectRemoveDialog/ObjectRemoveDialog.h>
#include <UI/Dialogs/ObjectSelectionDialog/ObjectSelectionListItem.h>
#include <UI/wizards/ComponentWizard/ComponentWizard.h>
#include <UI/DrawingBoard/DrawingBoard.h>
#include <UI/Widgets/TabDocument/TabDocument.h>

#include <AL_Theme/Widgets/Dialogs/MetroMessageDialog.h>
#include <AL_Theme/Widgets/Dialogs/MetroPasswordDialog.h>
#include <AL_Theme/Widgets/Dialogs/MetroCopyGLibToGLibDialog.h>
#include <AL_Theme/Widgets/Dialogs/MetroProgressDialog.h>
#include <AL_Theme/Widgets/Dialogs/MetroWidgetDialog.h>

#include <AL_Model/GlobalLibrary.h>
#include <UI/Common/AwmFileDialog.h>
#include <AL_Comm/Behavior/Base.hpp>
#include <AL_Comm/Utils/OpenContainingFolder.h>
#include <AL_Comm/Utils/OpenLocalFile.h>

#include <AL_Behavior/Factory.h>

namespace
{
    // Archive entry prefix vendor/library/name/version. Added: 13.09.2026
    QString ArchivePrefixForVlnv(VLNV const& vlnv)
    {
        return vlnv.getVendor() + QLatin1Char('/')
            + vlnv.getLibrary() + QLatin1Char('/')
            + vlnv.getName() + QLatin1Char('/')
            + vlnv.getVersion();
    }

    // Shared Import/Export ZIP file-dialog start folder. Added: 13.09.2026
    QString const kGlibZipDialogDirectoryKey =
        QStringLiteral("Dialog/GlobalLibrary/Zip/lastDirectory");

    // Last Import/Export ZIP folder if it still exists; else fallback. Added: 13.09.2026
    QString LoadGlibZipDialogDirectory(QString const& fallbackDirectory)
    {
        QString const stored = QSettings().value(kGlibZipDialogDirectoryKey).toString();
        if (!stored.isEmpty() && QDir(stored).exists())
        {
            return stored;
        }
        return fallbackDirectory;
    }

    // Remember the folder of a chosen ZIP so the next Import/Export dialog opens there. Added: 13.09.2026
    void SaveGlibZipDialogDirectory(QString const& zipPath)
    {
        QString const directory = QFileInfo(zipPath).absolutePath();
        if (directory.isEmpty() || !QDir(directory).exists())
        {
            return;
        }
        QSettings().setValue(kGlibZipDialogDirectoryKey, directory);
    }

    // Forward slashes, no leading ./ or /. Added: 13.09.2026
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

    // Append a VLNV once. Added: 13.09.2026
    void AppendUniqueVlnv(QList<VLNV>& list, VLNV const& vlnv)
    {
        if (!vlnv.isValid())
        {
            return;
        }
        if (!list.contains(vlnv))
        {
            list.append(vlnv);
        }
    }

    // Component plus BusDef/AbsDef VLNVs used by its bus interfaces. Added: 13.09.2026
    QList<VLNV> CollectComponentZipVlnvs(
        QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> const& handler,
        VLNV const& componentVlnv)
    {
        QList<VLNV> vlnvs;
        AppendUniqueVlnv(vlnvs, componentVlnv);
        if (handler.isNull())
        {
            return vlnvs;
        }

        QSharedPointer<AL_IPXACTModels::Document const> doc = handler->getModelReadOnly(componentVlnv);
        QSharedPointer<AL_IPXACTModels::Component const> component =
            doc.dynamicCast<AL_IPXACTModels::Component const>();
        if (component.isNull() || component->getBusInterfaces().isNull())
        {
            return vlnvs;
        }

        for (QSharedPointer<AL_IPXACTModels::BusInterface> const& busIf : *component->getBusInterfaces())
        {
            if (busIf.isNull())
            {
                continue;
            }

            VLNV busType = busIf->getBusType();
            if (!busType.isValid())
            {
                continue;
            }
            if (busType.getType() == VLNV::INVALID)
            {
                busType.setType(VLNV::BUSDEFINITION);
            }
            AppendUniqueVlnv(vlnvs, busType);

            QList<VLNV> children;
            handler->getChildren(children, busType);
            for (VLNV const& childVlnv : children)
            {
                if (childVlnv.getType() == VLNV::ABSTRACTIONDEFINITION)
                {
                    AppendUniqueVlnv(vlnvs, childVlnv);
                }
            }

            if (busIf->getAbstractionTypes().isNull())
            {
                continue;
            }
            for (QSharedPointer<AL_IPXACTModels::AbstractionType> const& absType :
                *busIf->getAbstractionTypes())
            {
                if (absType.isNull() || absType->getAbstractionRef().isNull())
                {
                    continue;
                }
                VLNV absVlnv = *absType->getAbstractionRef();
                if (!absVlnv.isValid())
                {
                    continue;
                }
                if (absVlnv.getType() == VLNV::INVALID)
                {
                    absVlnv.setType(VLNV::ABSTRACTIONDEFINITION);
                }
                AppendUniqueVlnv(vlnvs, absVlnv);
            }
        }
        return vlnvs;
    }

    bool IsUnsafeZipEntryPath(QString const& archivePath);

    // Write unique VLNV directories into zipPath. Added: 13.09.2026
    // Changed: 13.09.2026 — Write awm_export_manifest.json listing each VLNV XML path/name.
    // Changed: 13.09.2026 — Optional ZipCrypto password (empty = QXlsx plain ZIP).
    // Changed: 14.09.2026 — Stage VLNV trees, write G-Lib JSON, pack stem.tar+stem.json via TarZip.
    bool ZipVlnvDirectories(
        QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> const& handler,
        QList<VLNV> const& vlnvs,
        QString const& zipPath,
        QString const& password,
        int& fileCount,
        QString& errorMessage)
    {
        QSharedPointer<AL_Interface::BehaviorArchive_TarZip> const archive =
            AL_Behavior::Archive::Factory::TarZip();
        if (archive.isNull())
        {
            errorMessage = QStringLiteral("Archive Behavior is not ready.");
            return false;
        }

        QTemporaryDir stagingDir;
        if (!stagingDir.isValid())
        {
            errorMessage = QStringLiteral("Cannot create temporary directory.");
            return false;
        }

        QMap<QString, QString> canonToPrefix;
        QJsonArray entries;
        fileCount = 0;

        for (VLNV const& vlnv : vlnvs)
        {
            if (handler.isNull() || !handler->contains(vlnv))
            {
                emit AwmSignal::GetInst()->signalLogWork(
                    EWorkType::App,
                    ELogType::Warning,
                    QStringLiteral("Export to ZIP skipped (not in Global Library): %1")
                        .arg(vlnv.toDisplayString()));
                continue;
            }

            QString const sourceDir = handler->getDirectoryPath(vlnv);
            if (sourceDir.isEmpty() || !QDir(sourceDir).exists())
            {
                emit AwmSignal::GetInst()->signalLogWork(
                    EWorkType::App,
                    ELogType::Warning,
                    QStringLiteral("Export to ZIP skipped (folder missing): %1")
                        .arg(vlnv.toDisplayString()));
                continue;
            }

            QString const canon = QDir(sourceDir).canonicalPath();
            QString archivePrefix;
            if (canonToPrefix.contains(canon))
            {
                archivePrefix = canonToPrefix.value(canon);
            }
            else
            {
                archivePrefix = ArchivePrefixForVlnv(vlnv);
                if (IsUnsafeZipEntryPath(archivePrefix))
                {
                    errorMessage = QStringLiteral("Unsafe VLNV folder path: %1").arg(archivePrefix);
                    return false;
                }
                canonToPrefix.insert(canon, archivePrefix);
                emit AwmSignal::GetInst()->signalLogWork(
                    EWorkType::App,
                    ELogType::Info,
                    QStringLiteral("Export to ZIP folder: %1  (%2)")
                        .arg(archivePrefix, sourceDir));

                QString const stagedFolder = stagingDir.filePath(archivePrefix);
                if (!archive->CopyTree(sourceDir, stagedFolder, errorMessage))
                {
                    return false;
                }
            }

            QString const xmlAbs = handler->getPath(vlnv);
            if (xmlAbs.isEmpty() || !QFile::exists(xmlAbs))
            {
                emit AwmSignal::GetInst()->signalLogWork(
                    EWorkType::App,
                    ELogType::Warning,
                    QStringLiteral("Export to ZIP skipped XML (missing): %1")
                        .arg(vlnv.toDisplayString()));
                continue;
            }

            QString xmlRel = QDir(sourceDir).relativeFilePath(xmlAbs);
            xmlRel.replace(QLatin1Char('\\'), QLatin1Char('/'));
            QString const xmlPath = archivePrefix + QLatin1Char('/') + xmlRel;

            QJsonObject entry;
            entry.insert(QStringLiteral("type"), VLNV::IPXactType2String(vlnv.getType()));
            entry.insert(QStringLiteral("vendor"), vlnv.getVendor());
            entry.insert(QStringLiteral("library"), vlnv.getLibrary());
            entry.insert(QStringLiteral("name"), vlnv.getName());
            entry.insert(QStringLiteral("version"), vlnv.getVersion());
            entry.insert(QStringLiteral("folder"), archivePrefix);
            entry.insert(QStringLiteral("xmlFileName"), QFileInfo(xmlAbs).fileName());
            entry.insert(QStringLiteral("xmlPath"), xmlPath);
            entries.append(entry);
        }

        if (entries.isEmpty())
        {
            errorMessage = QStringLiteral("No IP-XACT XML files found to list in the ZIP spec.");
            return false;
        }

        QDirIterator fileIt(
            stagingDir.path(),
            QDir::Files | QDir::Hidden | QDir::NoDotAndDotDot,
            QDirIterator::Subdirectories);
        while (fileIt.hasNext())
        {
            fileIt.next();
            ++fileCount;
        }
        if (fileCount <= 0)
        {
            errorMessage = QStringLiteral("No files found to zip.");
            return false;
        }

        QJsonObject root;
        root.insert(
            QStringLiteral("format"),
            AL_Interface::BehaviorArchive_TarZip::FormatGlibTarZip());
        root.insert(QStringLiteral("version"), 1);
        root.insert(
            QStringLiteral("kind"),
            AL_Interface::BehaviorArchive_TarZip::KindGlobalLibrary());
        root.insert(QStringLiteral("entries"), entries);
        return archive->PackDirectory(
            stagingDir.path(), zipPath, password, root, errorMessage);
    }

    // True when a zip entry must not be written under G-Lib. Added: 13.09.2026
    bool IsUnsafeZipEntryPath(QString const& archivePath)
    {
        QString normalized = archivePath;
        normalized.replace(QLatin1Char('\\'), QLatin1Char('/'));
        if (normalized.contains(QLatin1Char(':')))
        {
            return true;
        }
        QStringList const parts = normalized.split(QLatin1Char('/'), Qt::SkipEmptyParts);
        return parts.contains(QStringLiteral(".."));
    }

    // Folder VLNV from archive prefix (type unused by contains()). Added: 13.09.2026
    VLNV FolderVlnvFromPrefix(QString const& prefix)
    {
        QStringList const parts = prefix.split(QLatin1Char('/'));
        if (parts.size() < 4)
        {
            return VLNV();
        }
        return VLNV(VLNV::COMPONENT, parts.at(0), parts.at(1), parts.at(2), parts.at(3));
    }

    // Extract unique VLNV folders from zip into G-Lib; skip existing VLNVs. Added: 13.09.2026
    // Changed: 13.09.2026 — Require awm_export_manifest.json and match listed XML paths.
    // Changed: 13.09.2026 — ZipCrypto-encrypted ZIP uses password; plain ZIP stays on QXlsx.
    // Changed: 14.09.2026 — Unpack tar+JSON via TarZip; reject Project kind; copy listed folders.
    bool ImportZipVlnvDirectories(
        QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> const& handler,
        QString const& zipPath,
        QString const& glibRoot,
        QList<VLNV>& importedFolders,
        int& fileCount,
        int& skippedFolderCount,
        QString const& password,
        QString& errorMessage)
    {
        importedFolders.clear();
        fileCount = 0;
        skippedFolderCount = 0;

        QSharedPointer<AL_Interface::BehaviorArchive_TarZip> const archive =
            AL_Behavior::Archive::Factory::TarZip();
        if (archive.isNull())
        {
            errorMessage = QStringLiteral("Archive Behavior is not ready.");
            return false;
        }

        QTemporaryDir extractDir;
        if (!extractDir.isValid())
        {
            errorMessage = QStringLiteral("Cannot create temporary directory.");
            return false;
        }

        QJsonObject spec;
        if (!archive->UnpackToDirectory(
                zipPath,
                extractDir.path(),
                password,
                AL_Interface::BehaviorArchive_TarZip::KindGlobalLibrary(),
                spec,
                errorMessage))
        {
            return false;
        }

        if (!spec.value(QStringLiteral("entries")).isArray())
        {
            errorMessage = QStringLiteral("Invalid archive: specification JSON is missing.");
            return false;
        }
        QJsonArray const entries = spec.value(QStringLiteral("entries")).toArray();
        if (entries.isEmpty())
        {
            errorMessage = QStringLiteral("Invalid archive: specification JSON is missing.");
            return false;
        }

        QStringList copyFolders;
        for (QJsonValue const& value : entries)
        {
            if (!value.isObject())
            {
                errorMessage = QStringLiteral("Invalid archive: specification JSON is missing.");
                return false;
            }
            QJsonObject const entry = value.toObject();
            QString const xmlPath = NormalizeZipPath(entry.value(QStringLiteral("xmlPath")).toString());
            QString const folder = NormalizeZipPath(entry.value(QStringLiteral("folder")).toString());
            if (xmlPath.isEmpty() || folder.isEmpty() || IsUnsafeZipEntryPath(folder)
                || IsUnsafeZipEntryPath(xmlPath))
            {
                errorMessage = QStringLiteral("Invalid archive: specification JSON is missing.");
                return false;
            }
            QString const extractedXml = QDir(extractDir.path()).filePath(xmlPath);
            if (!QFile::exists(extractedXml))
            {
                errorMessage = QStringLiteral("Missing in archive: %1").arg(xmlPath);
                return false;
            }
            if (!copyFolders.contains(folder))
            {
                copyFolders.append(folder);
            }
        }

        for (QString const& folder : copyFolders)
        {
            bool skipFolder = false;
            for (QJsonValue const& value : entries)
            {
                QJsonObject const entry = value.toObject();
                QString const entryFolder =
                    NormalizeZipPath(entry.value(QStringLiteral("folder")).toString());
                if (entryFolder.compare(folder, Qt::CaseInsensitive) != 0)
                {
                    continue;
                }
                VLNV::IPXactType const xmlType =
                    VLNV::string2Type(entry.value(QStringLiteral("type")).toString());
                VLNV const entryVlnv(
                    xmlType == VLNV::INVALID ? VLNV::COMPONENT : xmlType,
                    entry.value(QStringLiteral("vendor")).toString(),
                    entry.value(QStringLiteral("library")).toString(),
                    entry.value(QStringLiteral("name")).toString(),
                    entry.value(QStringLiteral("version")).toString());
                if (!handler.isNull() && handler->contains(entryVlnv))
                {
                    skipFolder = true;
                    break;
                }
            }
            if (!skipFolder && !handler.isNull())
            {
                VLNV const folderVlnv = FolderVlnvFromPrefix(folder);
                if (folderVlnv.isValid() && handler->contains(folderVlnv))
                {
                    skipFolder = true;
                }
            }

            if (skipFolder)
            {
                ++skippedFolderCount;
                emit AwmSignal::GetInst()->signalLogWork(
                    EWorkType::App,
                    ELogType::Warning,
                    QStringLiteral("Import from ZIP skipped (already in Global Library): %1")
                        .arg(folder));
                continue;
            }

            QString const destDir = QDir(glibRoot).filePath(folder);
            QString const stagedFolder = QDir(extractDir.path()).filePath(folder);
            if (!QDir(stagedFolder).exists())
            {
                errorMessage = QStringLiteral("Missing in archive: %1").arg(folder);
                return false;
            }

            emit AwmSignal::GetInst()->signalLogWork(
                EWorkType::App,
                ELogType::Info,
                QStringLiteral("Import from ZIP folder: %1  (%2)").arg(folder, destDir));

            if (!archive->CopyTree(stagedFolder, destDir, errorMessage))
            {
                return false;
            }

            QDirIterator copied(
                destDir,
                QDir::Files | QDir::Hidden | QDir::NoDotAndDotDot,
                QDirIterator::Subdirectories);
            while (copied.hasNext())
            {
                copied.next();
                ++fileCount;
            }
            importedFolders.append(FolderVlnvFromPrefix(folder));
        }

        if (importedFolders.isEmpty() && skippedFolderCount <= 0)
        {
            errorMessage = QStringLiteral("No VLNV folders found in ZIP.");
            return false;
        }
        return true;
    }

}

namespace AL_Model
{
    GlobalLibrary::GlobalLibrary(QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> libraryHandler) 
        : _GlobalLibraryHandler(libraryHandler)
        , _reloadWatcher(new QFutureWatcher<void>(this))
        , _ExportExcelWatcher(new QFutureWatcher<AL_Interface::ComponentExcelExportResult>(this))
        , _ExportExcelInProgress(false)
        , _ExportExcelProgress(nullptr)
        , _ExportExcelVlnv()
        , _ExcelIOIsImport(false)
        , _ExportZipWatcher(new QFutureWatcher<ComponentZipExportResult>(this))
        , _ExportZipInProgress(false)
        , _ExportZipVlnv()
        , _ImportZipWatcher(new QFutureWatcher<ZipImportResult>(this))
        , _ImportZipInProgress(false)
        , _CopyToGLibWatcher(new QFutureWatcher<AL_Interface::CopyGLibToGLibResult>(this))
        , _CopyToGLibInProgress(false)
        , _CopyToGLibProgress(nullptr)
        , _CopyToGLibTitle()
        , _CopyToGLibDestVlnv()
        , _CopyVendorToPrjLibWatcher(new QFutureWatcher<VendorCopyToPrjLibResult>(this))
        , _CopyVendorToPrjLibInProgress(false)
        , _ProjectLibraryHandler()
        , _pMainWindow(nullptr)
        , _pDesignTab(nullptr)
        , _Behavior(AL_Behavior::IPXact::Factory::GlobalLibrary(_GlobalLibraryHandler)
        )
    {
        connect(AwmProperties::Inst(), &AwmProperties::signalAwmPropGlobalLibraryDefaultChanged, this, &GlobalLibrary::slotAwmPropGlobalLibraryDefaultChanged);

        connect(AwmSignal::GetInst(), &AwmSignal::signalAppManualReloadRun, this, &GlobalLibrary::slotGlobalLibraryManualReloadRun);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalGlobalLibraryManualReloadRun, this, &GlobalLibrary::slotGlobalLibraryManualReloadRun);
        // Changed: 08.10.2026 — One Open XML signal for the document and bus abstraction.
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalGlobalLibraryRequestOpenXml, this, &GlobalLibrary::slotGlobalLibraryRequestOpenXml);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalGlobalLibraryRequestOpenVlnv, this, &GlobalLibrary::slotGlobalLibraryRequestOpenVlnv);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalGlobalLibraryRequestDeleteVlnv, this, &GlobalLibrary::slotGlobalLibraryRequestDeleteVlnv);

        

        connect(AwmSignal2::GetInst(), &AwmSignal2::signalGlobalLibraryNewBusAddRequest, this, &GlobalLibrary::slotGlobalLibraryNewBusAddRequest);
        //connect(AwmSignal2::GetInst(), &AwmSignal2::signalGlobalLibraryNewBusAddDone, this, &GlobalLibrary::slotGlobalLibraryNewBusAddDone);

        connect(AwmSignal2::GetInst(), &AwmSignal2::signalGlobalLibraryNewComponentAddRequest, this, &GlobalLibrary::slotGlobalLibraryNewComponentAddRequest);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalGlobalLibraryNewComponentAddDone, this, &GlobalLibrary::slotGlobalLibraryNewComponentAddDone);

        connect(_reloadWatcher.get(), &QFutureWatcher<void>::finished, this, [this]() {
            emit AwmSignal2::GetInst()->signalGlobalLibraryManualReloadDone(true);
            });

        connect(AwmSignal::GetInst(), &AwmSignal::signalAppAboutToQuit, this, &GlobalLibrary::slotAppAboutToQuit);

        connect(AwmSignal2::GetInst(), &AwmSignal2::signalGlobalLibraryRequestOpenContainingFolder, this, &GlobalLibrary::slotGlobalLibraryRequestOpenContainingFolder);

        connect(AwmSignal2::GetInst(), &AwmSignal2::signalGlobalLibraryComponentWizardRequest, this, &GlobalLibrary::slotGlobalLibraryComponentWizardRequest);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalGlobalLibraryRequestExportComponentToExcel,
            this, &GlobalLibrary::slotGlobalLibraryRequestExportComponentToExcel);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalGlobalLibraryRequestImportComponentFromExcel,
            this, &GlobalLibrary::slotGlobalLibraryRequestImportComponentFromExcel);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalGlobalLibraryRequestExportComponentToZip,
            this, &GlobalLibrary::slotGlobalLibraryRequestExportComponentToZip);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalGlobalLibraryRequestImportFromZip,
            this, &GlobalLibrary::slotGlobalLibraryRequestImportFromZip);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalGlobalLibraryRequestCopyComponentToGlobalLibrary,
            this, &GlobalLibrary::slotGlobalLibraryRequestCopyComponentToGlobalLibrary);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalGlobalLibraryRequestCopyBusToGlobalLibrary,
            this, &GlobalLibrary::slotGlobalLibraryRequestCopyBusToGlobalLibrary);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalGlobalLibraryRequestCopyVendorToProjectLibrary,
            this, &GlobalLibrary::slotGlobalLibraryRequestCopyVendorToProjectLibrary);

        // Changed: 09.09.2026 — Close Progress and show Export/Import result on GUI thread.
        connect(_ExportExcelWatcher.get(), &QFutureWatcher<AL_Interface::ComponentExcelExportResult>::finished, this, [this]() {
            AL_Interface::ComponentExcelExportResult const result = _ExportExcelWatcher->result();
            bool const isImport = _ExcelIOIsImport;

            if (_ExportExcelProgress)
            {
                _ExportExcelProgress->Close();
                _ExportExcelProgress = nullptr;
            }
            _ExportExcelInProgress = false;

            QString const dialogTitle = isImport
                ? QStringLiteral("Import All Data from Excel")
                : QStringLiteral("Export to Excel");

            if (!result.success)
            {
                emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
                    dialogTitle,
                    result.errorMessage.isEmpty()
                        ? (isImport ? QStringLiteral("Import failed.") : QStringLiteral("Export failed."))
                        : result.errorMessage);
                return;
            }

            MetroDialogSettings doneSettings;
            doneSettings.AffirmativeButtonText = QStringLiteral("OK");
            doneSettings.ColorScheme = EMetroDialogColorScheme::Theme;
            doneSettings.AnimateShow = false;
            doneSettings.AnimateHide = false;
            doneSettings.ContentSideMarginPx = 10;

            QStringList bodyLines;
            bodyLines << (isImport
                ? QStringLiteral("Import completed successfully.")
                : QStringLiteral("Export completed successfully."));
            bodyLines << QString();
            if (_ExportExcelVlnv.isValid())
            {
                bodyLines << _ExportExcelVlnv.toString();
            }
            bodyLines << result.outputPath;
            if (!result.sheetNamesWritten.isEmpty())
            {
                // Changed: 09.09.2026 — Summarize Port_maps_* as "Port maps: N" so the dialog stays readable.
                QStringList sheetSummary;
                int portMapSheetCount = 0;
                for (QString const& sheetName : result.sheetNamesWritten)
                {
                    if (sheetName.startsWith(QStringLiteral("Port_maps_")))
                    {
                        ++portMapSheetCount;
                    }
                    else
                    {
                        sheetSummary << sheetName;
                    }
                }
                if (portMapSheetCount > 0)
                {
                    sheetSummary << QStringLiteral("Port maps: %1").arg(portMapSheetCount);
                }
                bodyLines << sheetSummary.join(QLatin1Char(','));
            }

            auto* dialog = new MetroMessageDialog(
                nullptr,
                dialogTitle,
                bodyLines.join(QLatin1Char('\n')),
                EMessageDialogStyle::Affirmative,
                doneSettings);
            dialog->SetTitleWordWrap(false);

            auto* hostWindow = new MetroWidgetDialog(_pMainWindow);
            hostWindow->SetShrinkToHintOnCenter(false);
            hostWindow->SetDialog(dialog);
            hostWindow->CenterOnOwner();
            QObject::connect(dialog, &MetroBaseDialog::signalFinished, hostWindow, &QDialog::accept);
            hostWindow->exec();
            hostWindow->deleteLater();
            });

        // Changed: 13.09.2026 — Hide Busy, log result, and open Explorer after ZIP export.
        connect(_ExportZipWatcher.get(), &QFutureWatcher<ComponentZipExportResult>::finished, this, [this]() {
            ComponentZipExportResult const result = _ExportZipWatcher->result();
            _ExportZipInProgress = false;
            emit AwmSignal2::GetInst()->signalWindowBusyDialogHide();

            if (!result.success)
            {
                QString const errorText = result.errorMessage.isEmpty()
                    ? QStringLiteral("Export to ZIP failed.")
                    : result.errorMessage;
                emit AwmSignal::GetInst()->signalLogWork(
                    EWorkType::App,
                    ELogType::Error,
                    errorText);
                emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
                    QStringLiteral("Export to ZIP"),
                    errorText);
                return;
            }

            emit AwmSignal::GetInst()->signalLogWork(
                EWorkType::App,
                ELogType::Info,
                QStringLiteral("Export to ZIP done: %1  %2 file(s) → %3")
                    .arg(_ExportZipVlnv.toDisplayString())
                    .arg(result.fileCount)
                    .arg(result.outputPath));

            // Changed: 05.10.2026 — Open the ZIP parent folder via OpenContainingFolder.
            AL_Comm::Utils::OpenContainingFolder(result.outputPath);
            });

        // Changed: 13.09.2026 — Hide Busy, register imported VLNV folders, and log ZIP import.
        connect(_ImportZipWatcher.get(), &QFutureWatcher<ZipImportResult>::finished, this, [this]() {
            ZipImportResult const result = _ImportZipWatcher->result();
            _ImportZipInProgress = false;

            if (result.success && _GlobalLibraryHandler && !result.importedFolders.isEmpty())
            {
                for (VLNV const& folderVlnv : result.importedFolders)
                {
                    _GlobalLibraryHandler->RegisterImportedVlnvFolder(folderVlnv);
                }
                _GlobalLibraryHandler->FinalizeImportedVlnvFolders();
            }

            emit AwmSignal2::GetInst()->signalWindowBusyDialogHide();

            if (!result.success)
            {
                QString const errorText = result.errorMessage.isEmpty()
                    ? QStringLiteral("Import from ZIP failed.")
                    : result.errorMessage;
                emit AwmSignal::GetInst()->signalLogWork(
                    EWorkType::App,
                    ELogType::Error,
                    errorText);
                emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
                    QStringLiteral("Import from ZIP"),
                    errorText);
                return;
            }

            emit AwmSignal::GetInst()->signalLogWork(
                EWorkType::App,
                ELogType::Info,
                QStringLiteral("Import from ZIP done: imported %1 folder(s), skipped %2, %3 file(s) ← %4")
                    .arg(result.importedFolderCount)
                    .arg(result.skippedFolderCount)
                    .arg(result.fileCount)
                    .arg(result.zipPath));
            });

        // Added: 13.09.2026 — Close Progress and log Copy to Global Library on GUI thread.
        // Changed: 13.09.2026 — Register dest folders like ZIP Import before closing Progress.
        connect(_CopyToGLibWatcher.get(), &QFutureWatcher<AL_Interface::CopyGLibToGLibResult>::finished, this, [this]() {
            AL_Interface::CopyGLibToGLibResult const result = _CopyToGLibWatcher->result();

            if (result.success && _GlobalLibraryHandler && !result.importedFolders.isEmpty())
            {
                for (VLNV const& folderVlnv : result.importedFolders)
                {
                    _GlobalLibraryHandler->RegisterImportedVlnvFolder(folderVlnv);
                }
                _GlobalLibraryHandler->FinalizeImportedVlnvFolders();
            }

            if (_CopyToGLibProgress)
            {
                _CopyToGLibProgress->Close();
                _CopyToGLibProgress = nullptr;
            }
            _CopyToGLibInProgress = false;

            if (!result.success)
            {
                QString const errorText = result.errorMessage.isEmpty()
                    ? QStringLiteral("Copy to Global Library failed.")
                    : result.errorMessage;
                emit AwmSignal::GetInst()->signalLogWork(
                    EWorkType::Design_GlobalLibaray,
                    ELogType::Error,
                    errorText);
                emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
                    _CopyToGLibTitle, errorText);
                return;
            }

            emit AwmSignal::GetInst()->signalLogWork(
                EWorkType::Design_GlobalLibaray,
                ELogType::Info,
                _CopyToGLibTitle + QStringLiteral(" was successful: ")
                    + _CopyToGLibDestVlnv.toDisplayString());
            });

        // Added: 14.09.2026 — Hide Busy, refresh Prj-Lib, and log vendor copy summary on GUI thread.
        connect(_CopyVendorToPrjLibWatcher.get(), &QFutureWatcher<VendorCopyToPrjLibResult>::finished, this, [this]() {
            VendorCopyToPrjLibResult const result = _CopyVendorToPrjLibWatcher->result();
            _CopyVendorToPrjLibInProgress = false;
            emit AwmSignal2::GetInst()->signalWindowBusyDialogHide();

            if (_ProjectLibraryHandler && result.copied > 0)
            {
                _ProjectLibraryHandler->refreshLibraryModels();
            }

            emit AwmSignal::GetInst()->signalLogWork(
                EWorkType::Design_ProjectLibaray,
                ELogType::Info,
                QStringLiteral(
                    "Copy Vendor to Project Library done: vendor=%1, copied=%2, skipped=%3, failed=%4")
                    .arg(result.vendor)
                    .arg(result.copied)
                    .arg(result.skipped)
                    .arg(result.failed));
            });
    }

    QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> GlobalLibrary::GetGlobalLibraryHandler()
    {
        return _GlobalLibraryHandler;
    }

    void GlobalLibrary::RegisterMainWindow(QMainWindow* mainWindow, AL_UI::DrawingBoard* designTab)
    {
        _pMainWindow = mainWindow;
        _pDesignTab = designTab;
    }

    //-----
    // Function: GlobalLibrary::SetProjectLibraryHandler()
    // Date: 14.09.2026
    // Keep the Project Library handler so vendor Copy can skip existing dest VLNVs.
    //-----
    void GlobalLibrary::SetProjectLibraryHandler(
        QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler)
    {
        _ProjectLibraryHandler = projectLibraryHandler;
    }

    //-----
    // Function: GlobalLibrary::LibraryXmlPath()
    // Date: 08.10.2026
    // Builds the Global Library document or bus abstraction XML path (see header).
    //-----
    QString GlobalLibrary::LibraryXmlPath(VLNV const& vlnv, int xmlKind) const
    {
        // xmlKind values shared with GlobalLibraryTree.qml. Added: 08.10.2026
        constexpr int xmlKindDocument = 0;
        constexpr int xmlKindAbsDef = 1;

        // Handler document path; abstraction files share its folder. Added: 08.10.2026
        QString const documentXmlPath = _GlobalLibraryHandler->getPath(vlnv);
        if (xmlKind == xmlKindDocument)
        {
            return documentXmlPath;
        }
        if (xmlKind != xmlKindAbsDef)
        {
            return QString();
        }

        // Bus abstraction candidates in the document folder. Added: 08.10.2026
        QString const folder = QFileInfo(documentXmlPath).absolutePath();
        QString const absDefXmlPath = folder + QStringLiteral("/")
            + vlnv.getName() + QStringLiteral(".absDef.") + vlnv.getVersion() + QStringLiteral(".xml");
        QString const ambaXmlPath = folder + QStringLiteral("/")
            + vlnv.getName() + QStringLiteral("_rtl.xml");
        if (QFileInfo(absDefXmlPath).isFile())
        {
            return absDefXmlPath;
        }
        if (QFileInfo(ambaXmlPath).isFile())
        {
            return ambaXmlPath;
        }
        return absDefXmlPath;
    }

    //-----
    // Function: GlobalLibrary::slotGlobalLibraryRequestOpenXml()
    // Date: 08.10.2026
    // Opens the resolved XML in the internal editor or via OpenLocalFile.
    //-----
    void GlobalLibrary::slotGlobalLibraryRequestOpenXml(const VLNV& vlnv, int xmlKind, bool openExternally)
    {
        if (!_GlobalLibraryHandler->contains(vlnv))
        {
            return;
        }

        // Resolved XML path for xmlKind. Added: 08.10.2026
        QString const xmlPath = LibraryXmlPath(vlnv, xmlKind);
        if (xmlPath.isEmpty() || !QFileInfo(xmlPath).isFile())
        {
            emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
                QStringLiteral("Open XML"),
                QStringLiteral("File does not exist.\n%1").arg(xmlPath));
            return;
        }

        if (openExternally)
        {
            // Added: 08.10.2026 — OS default app is AL_Comm::Utils::OpenLocalFile.
            if (!AL_Comm::Utils::OpenLocalFile(xmlPath))
            {
                emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
                    QStringLiteral("Open XML"),
                    QStringLiteral("Could not open the file in an external application.\n%1").arg(xmlPath));
            }
            return;
        }

        emit AwmSignal::GetInst()->signalOpenTextEditor(xmlPath, 0, 0);
    }

    //-----
    // Function: GlobalLibrary::slotGlobalLibraryRequestOpenContainingFolder()
    // Changed: 05.10.2026 — Open the VLNV XML parent folder through OpenContainingFolder.
    //-----
    void GlobalLibrary::slotGlobalLibraryRequestOpenContainingFolder(const VLNV& vlnv)
    {
        if (_GlobalLibraryHandler->contains(vlnv)) {
            AL_Comm::Utils::OpenContainingFolder(_GlobalLibraryHandler->getPath(vlnv));
        }
    }

    void GlobalLibrary::slotGlobalLibraryRequestOpenVlnv(const VLNV& vlnv)
    {
        //QString xmlPath = _GlobalLibraryHandler->getPath(vlnv);
        // open the file in operating system's default editor
        //QDesktopServices::openUrl(QUrl::fromLocalFile(xmlPath));
        _GlobalLibraryHandler->onEditItem(vlnv);

    }

    //-----
    // Function: GlobalLibrary::slotGlobalLibraryRequestDeleteVlnv()
    // Changed: 10.09.2026 — Metro Continue/Cancel warning (Remove all rows style);
    // skip ObjectRemoveDialog.exec; close related tabs then delete all constructed items.
    // Changed: 14.09.2026 — Confirm via MetroMessageDialog::ShowWarning.
    //-----
    void GlobalLibrary::slotGlobalLibraryRequestDeleteVlnv(const QList<VLNV>& vlnvList)
    {
        if (vlnvList.isEmpty() || _pMainWindow == nullptr)
        {
            return;
        }

        QStringList vlnvLines;
        for (VLNV const& vlnv : vlnvList)
        {
            vlnvLines << vlnv.toDisplayString();
        }

        QString const title = QStringLiteral("Warning : Delete this VLNV");
        QString const message = QStringLiteral(
            "This will delete all content of this VLNV and cannot be restored.\n\n%1\n\nDo you want to continue?")
            .arg(vlnvLines.join(QLatin1Char('\n')));

        if (MetroMessageDialog::ShowWarning(
                _pMainWindow,
                title,
                message,
                QStringLiteral("Continue"),
                QStringLiteral("Cancel")) != EMessageDialogResult::Affirmative)
        {
            return;
        }

        AL_UI::ObjectRemoveDialog removeDialog(_pMainWindow);
        AL_UI::LibraryItemSelectionFactory::constructItemsForSelectionDialog(_GlobalLibraryHandler.get(), &removeDialog, vlnvList);

        QList<VLNV> removedVLNVs;
        QStringList removedFilePaths;
        for (AL_UI::ObjectSelectionListItem const* removedItem : removeDialog.getSelectedItems())
        {
            if (removedItem->getType() == AL_UI::ObjectSelectionListItem::VLNVOJBECT)
            {
                removedVLNVs.append(removedItem->getVLNV());
            }
            else if (removedItem->getType() == AL_UI::ObjectSelectionListItem::FILE)
            {
                QFileInfo fileInfo(removedItem->getPath());
                if (fileInfo.exists())
                {
                    removedFilePaths.append(removedItem->getPath());
                }
            }
        }

        // Changed: 10.09.2026 — Close editors for every VLNV that will be removed (incl. related).
        emit AwmSignal2::GetInst()->signalWindowsCloseDesignTabsByVlnv(removedVLNVs);

        _GlobalLibraryHandler->removeObjects(removedVLNVs);
        for (auto const& path : removedFilePaths)
        {
            QFile file(path);
            if (file.remove() == false)
            {
                QString msg = QString("File %1 could not be removed from the file system.").arg(path);
                emit AwmSignal::GetInst()->signalLogError(msg);
            }
        }
    }

    void GlobalLibrary::slotAwmPropGlobalLibraryDefaultChanged(const QString& glibPath)
    {
        emit AwmSignal::GetInst()->signalLogApp(QString("Changed Global Library Default Path [%1]").arg(glibPath));
    }
        
    //-----
    // Function: GlobalLibrary::slotAppAboutToQuit()
    // Changed: 14.09.2026 — Also wait for vendor Copy to Project Library worker.
    //-----
    void GlobalLibrary::slotAppAboutToQuit()
    {
        if (_reloadWatcher->isRunning())
        {
            AwmAppLifecycle::WaitForFutureWatcherWithTimeout(_reloadWatcher.data(), 3000);
        }
        // Changed: 13.09.2026 — Wait for ZIP export worker before quit.
        if (_ExportZipWatcher->isRunning())
        {
            AwmAppLifecycle::WaitForFutureWatcherWithTimeout(_ExportZipWatcher.data(), 3000);
        }
        // Changed: 13.09.2026 — Wait for ZIP import worker before quit.
        if (_ImportZipWatcher->isRunning())
        {
            AwmAppLifecycle::WaitForFutureWatcherWithTimeout(_ImportZipWatcher.data(), 3000);
        }
        // Changed: 13.09.2026 — Wait for Copy to Global Library worker before quit.
        if (_CopyToGLibWatcher->isRunning())
        {
            AwmAppLifecycle::WaitForFutureWatcherWithTimeout(_CopyToGLibWatcher.data(), 3000);
        }
        // Changed: 14.09.2026 — Wait for vendor Copy to Project Library worker before quit.
        if (_CopyVendorToPrjLibWatcher->isRunning())
        {
            AwmAppLifecycle::WaitForFutureWatcherWithTimeout(_CopyVendorToPrjLibWatcher.data(), 3000);
        }
    }

    void GlobalLibrary::slotGlobalLibraryManualReloadRun()
    {
        if (AwmAppLifecycle::IsApplicationShuttingDown())
        {
            return;
        }

        // Check if a previous reload is still running
        if (_reloadWatcher->isRunning()) {
            return; // or wait for it to finish
        }

        QString glibPath = AwmProperties::Inst()->getDir_GlobalLibrary_Default();
        if (QDir(glibPath).exists()) {

            emit AwmSignal::GetInst()->signalLogApp(QString("Loading Global Library... [%1]").arg(glibPath));

            // Run the search operations in a background thread
            QFuture<void> future = QtConcurrent::run([this]() {
                if (!AwmAppLifecycle::IsApplicationShuttingDown())
                {
                    _GlobalLibraryHandler->SearchForIPXactFiles();
                }
                });

            _reloadWatcher->setFuture(future);
            // signalProjectManualReloadDone will be emitted when finished via the watcher
        }

    }

    void GlobalLibrary::slotGlobalLibraryManualReloadDone(bool)
    {
        emit AwmSignal::GetInst()->signalLogApp("Loading Global Library...Done");
    }

    void GlobalLibrary::slotGlobalLibraryNewBusAddRequest(VLNV const& busVlnv/*, QString const& directory*/)
    {
        QString msg;

        Q_ASSERT(busVlnv.isValid());
        Q_ASSERT(busVlnv.getType() == VLNV::BUSDEFINITION);
        if (_GlobalLibraryHandler->contains(busVlnv))
        {
            msg = QString("Duplicate bus definition. The Global Library already contains:\n%1").arg(busVlnv.toString());
            emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(/*title*/"New Bus", msg);
            return;
        }

        QString dirVlnv = AwmProperties::Inst()->getDir_GlobalLibrary_Default_vlnv(busVlnv);

        // Create a bus definition.
        QSharedPointer<AL_IPXACTModels::BusDefinition> busDef = QSharedPointer<AL_IPXACTModels::BusDefinition>(new AL_IPXACTModels::BusDefinition(busVlnv));
        if (!_GlobalLibraryHandler->writeModelToFile(dirVlnv, busDef))
        {
            //emit errorMessage("Error saving file to disk.");
            msg = QString("Fail to save busdefinition\n%1").arg(busVlnv.toString());
            emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(/*title*/"New Bus", msg);
            return;
        }
        else {
            QStringList msgList;
            msgList.append(QString("BusDefinition Xml Created\nPATH=%1").arg(busVlnv.toString()));
            msgList.append(QString("\tVLNV=%1").arg(busVlnv.toString()));
            msgList.append(QString("\tPath=%1").arg(dirVlnv));
            emit AwmSignal::GetInst()->signalLogWorkList(EWorkType::GlobalLibrary_NewBus, ELogType::Info, msgList);
        }

        VLNV absVlnv = busVlnv;
        // remove the possible .busDef from the end of the name field
        QString absDefName = busVlnv.getName();
        absDefName = absDefName.remove(".busDef", Qt::CaseInsensitive);
        absVlnv.setName(absDefName + ".absDef");
        absVlnv.setType(VLNV::ABSTRACTIONDEFINITION);
        if (!_GlobalLibraryHandler->contains(absVlnv)) {

            QSharedPointer<AL_IPXACTModels::Kactus2Value> vendorExtension(new AL_IPXACTModels::Kactus2Value("AWM:version", "v.1.0"));

            QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef = QSharedPointer<AL_IPXACTModels::AbstractionDefinition>(new AL_IPXACTModels::AbstractionDefinition(absVlnv, vendorExtension));
            absDef->setBusType(busVlnv);
            if (!_GlobalLibraryHandler->writeModelToFile(dirVlnv, absDef))
            {
                //emit errorMessage("Error saving file to disk.");
                QString msg = QString("Fail to save abstract\n%1").arg(busVlnv.toString());
                emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(/*title*/"New Bus", msg);
                return;
            }
            else {
                QStringList msgList;
                msgList.append(QString("AbstractionDefinition Xml Created\nPATH=%1").arg(busVlnv.toString()));
                msgList.append(QString("\tVLNV=%1").arg(absVlnv.toString()));
                msgList.append(QString("\tPath=%1").arg(dirVlnv));
                emit AwmSignal::GetInst()->signalLogWorkList(EWorkType::GlobalLibrary_NewBus, ELogType::Info, msgList);
            }
        }

        emit AwmSignal2::GetInst()->signalGlobalLibraryRequestOpenVlnv(busVlnv);
    }

    void GlobalLibrary::slotGlobalLibraryNewBusAddDone(const VLNV& vlnv)
    {
        //Q_ASSERT(vlnv.isValid());
        //Q_ASSERT(vlnv.getType() == VLNV::BUSDEFINITION);

        //QString dirVlnv = AwmProperties::Inst()->getDir_GlobalLibrary_Default_vlnv(vlnv);
        //QSharedPointer<AL_IPXACTModels::BusDefinition> busDef = QSharedPointer<AL_IPXACTModels::BusDefinition>(new AL_IPXACTModels::BusDefinition());
        //busDef->setVlnv(vlnv);

        //if (!_GlobalLibraryHandler->writeModelToFile(dirVlnv, busDef))
        //{
        //    //emit errorMessage("Error saving file to disk.");
        //    return;
        //}

        //_GlobalLibraryHandler->SearchForIPXactFiles(vlnv);
    }
    
    //-----
    // Function: GlobalLibrary::slotGlobalLibraryNewComponentAddRequest()
    // Changed: 14.09.2026 — Log, reset G-Lib tree, reveal VLNV so New IP is visible.
    // Changed: 14.09.2026 — Do not auto-run Component Wizard after New IP; open editor only.
    //-----
    void GlobalLibrary::slotGlobalLibraryNewComponentAddRequest(AL_IPXACTModels::KactusAttribute::ProductHierarchy prodHier,
                                            AL_IPXACTModels::KactusAttribute::Firmness firmness,
                                            QVector<AL_IPXACTModels::TagData> tags, 
                                            VLNV const& compVlnv, 
                                            QString const& directory)
    {
        QString msg;

        Q_ASSERT(compVlnv.isValid());
        if (_GlobalLibraryHandler->contains(compVlnv))
        {
            msg = QString("Duplicate Component definition. The Global Library already contains:\n%1").arg(compVlnv.toString());
            emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(/*title*/"New Component", msg);
            return;
        }


        // Create a component.
        QSharedPointer<AL_IPXACTModels::Component> component = QSharedPointer<AL_IPXACTModels::Component>(new AL_IPXACTModels::Component(compVlnv));

        // Set Kactus attributes.
        component->setHierarchy(prodHier);
        component->setFirmness(firmness);
        component->setTags(tags);
        component->setImplementation(AL_IPXACTModels::KactusAttribute::HW);
        component->setVersion(AL_KactusAPI::VersionHelper::versionFileStr());
        // Create the file.
        if (!_GlobalLibraryHandler->writeModelToFile(directory, component))
        {
            emit errorMessage("Error saving file to disk.");
            return;
        }
        
        // Changed: 14.09.2026 — Log path and rebuild QML tree so New IP is visible after insert.
        QStringList msgList;
        msgList.append(QStringLiteral("Component Xml Created\nPATH=%1").arg(compVlnv.toString()));
        msgList.append(QStringLiteral("\tVLNV=%1").arg(compVlnv.toString()));
        msgList.append(QStringLiteral("\tPath=%1").arg(directory));
        emit AwmSignal::GetInst()->signalLogWorkList(EWorkType::GlobalLibrary_NewComponent, ELogType::Info, msgList);

        if (_GlobalLibraryHandler->getTreeModel())
        {
            // Changed: 14.10.2026 — LibraryTreeModel slot uses the slot prefix.
            _GlobalLibraryHandler->getTreeModel()->slotResetModel();
        }
        emit AwmSignal2::GetInst()->signalGlobalLibraryRequestRevealVlnv(compVlnv);
        // Changed: 14.09.2026 — Do not auto-run Component Wizard after New IP; open editor only.
        emit AwmSignal2::GetInst()->signalGlobalLibraryRequestOpenVlnv(compVlnv);
    }

    void GlobalLibrary::slotGlobalLibraryNewComponentAddDone(const VLNV& vlnv)
    {

    }

    //-----
    // Function: GlobalLibrary::slotGlobalLibraryComponentWizardRequest()
    // Changed: 02.10.2026 — Run AL_UI::ComponentWizard with GlobalLibraryHandler (SSOT with
    // glib component wizard / G-Lib tree menu). Was MetroImportFromRtlDialog.
    //-----
    void GlobalLibrary::slotGlobalLibraryComponentWizardRequest(const VLNV& compVlnv)
    {
        if (!compVlnv.isValid() || compVlnv.getType() != VLNV::COMPONENT)
        {
            emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
                QStringLiteral("Component Wizard"),
                QStringLiteral("Invalid component VLNV: %1").arg(compVlnv.toString()));
            return;
        }

        if (!_GlobalLibraryHandler || !_GlobalLibraryHandler->contains(compVlnv))
        {
            emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
                QStringLiteral("Component Wizard"),
                QStringLiteral("Component not found in Global Library.\n%1").arg(compVlnv.toString()));
            return;
        }

        QSharedPointer<AL_IPXACTModels::Document> document = _GlobalLibraryHandler->getModel(compVlnv);
        QSharedPointer<AL_IPXACTModels::Component> srcComponent =
            document.dynamicCast<AL_IPXACTModels::Component>();
        if (srcComponent.isNull())
        {
            emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
                QStringLiteral("Component Wizard"),
                QStringLiteral("Failed to load component: %1").arg(compVlnv.toString()));
            return;
        }

        QSharedPointer<AL_IPXACTModels::Component> editComponent(
            new AL_IPXACTModels::Component(*srcComponent));

        QString directory = _GlobalLibraryHandler->getDirectoryPath(compVlnv);
        if (directory.isEmpty() || !QDir(directory).exists())
        {
            emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
                QStringLiteral("Component Wizard"),
                QStringLiteral("Component directory is missing:\n%1").arg(directory));
            return;
        }

        // Changed: 02.10.2026 — Same ctor contract as DLG_ComponentWizardLibrary (null design IF).
        AL_UI::ComponentWizard wizard(
            editComponent,
            directory,
            nullptr,
            _GlobalLibraryHandler.get(),
            _pMainWindow);

        QString styleSheet(QStringLiteral("*[mandatoryField=\"true\"] { background-color: LemonChiffon; }"));
        wizard.setStyleSheet(styleSheet);

        if (wizard.exec() == QDialog::Accepted)
        {
            if (!_GlobalLibraryHandler->writeModelToFile(wizard.getComponent()))
            {
                emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
                    QStringLiteral("Component Wizard"),
                    QStringLiteral("Error saving file to disk.\n%1").arg(compVlnv.toString()));
            }
            else
            {
                // Changed: 02.10.2026 — Reload open Global Component Editor after wizard write.
                RefreshOpenEditorsForVlnv(compVlnv);
            }
        }
    }

    //-----
    // Function: GlobalLibrary::RefreshOpenEditorsForVlnv()
    // Date: 02.10.2026
    // Refresh primary DrawingBoard tabs whose document VLNV matches (after Component Wizard).
    //-----
    void GlobalLibrary::RefreshOpenEditorsForVlnv(VLNV const& componentVlnv)
    {
        if (!componentVlnv.isValid() || !_pDesignTab)
        {
            return;
        }

        for (int i = 0; i < _pDesignTab->count(); ++i)
        {
            AL_UI::TabDocument* doc = dynamic_cast<AL_UI::TabDocument*>(_pDesignTab->widget(i));
            if (!doc)
            {
                continue;
            }
            if (doc->getDocumentVLNV() != componentVlnv)
            {
                continue;
            }
            doc->refresh();
        }
    }

    //-----
    // Function: GlobalLibrary::slotGlobalLibraryRequestExportComponentToExcel()
    // Date: 09.09.2026
    // Show Metro Progress on GUI thread; run Behavior Export on Concurrent worker.
    // Changed: 14.09.2026 — Also block while vendor Copy to Project Library is running.
    //-----
    void GlobalLibrary::slotGlobalLibraryRequestExportComponentToExcel(const VLNV& vlnv)
    {
        if (AwmAppLifecycle::IsApplicationShuttingDown())
        {
            return;
        }
        if (_ExportExcelInProgress || _ExportExcelWatcher->isRunning()
            || _CopyToGLibInProgress || _CopyToGLibWatcher->isRunning()
            || _CopyVendorToPrjLibInProgress || _CopyVendorToPrjLibWatcher->isRunning())
        {
            return;
        }
        if (!_pMainWindow || !_Behavior)
        {
            emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
                QStringLiteral("Export to Excel"),
                QStringLiteral("Main window or Behavior is not ready."));
            return;
        }
        if (!vlnv.isValid() || !_GlobalLibraryHandler || !_GlobalLibraryHandler->contains(vlnv))
        {
            emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
                QStringLiteral("Export to Excel"),
                QStringLiteral("Component not found in Global Library: %1").arg(vlnv.toString()));
            return;
        }

        _ExportExcelInProgress = true;
        _ExportExcelVlnv = vlnv;
        _ExcelIOIsImport = false;

        MetroDialogSettings progressSettings;
        progressSettings.AffirmativeButtonText = QStringLiteral("Close now");
        progressSettings.ColorScheme = EMetroDialogColorScheme::Theme;
        progressSettings.AnimateShow = false;
        progressSettings.AnimateHide = false;
        progressSettings.ContentSideMarginPx = 10;

        _ExportExcelProgress = MetroProgressDialog::Show(
            _pMainWindow,
            QStringLiteral("Export to Excel"),
            QStringLiteral("Preparing export..."),
            progressSettings);
        if (_ExportExcelProgress)
        {
            _ExportExcelProgress->SetCancelable(false);
            _ExportExcelProgress->SetProgress(0.0);
        }

        QPointer<MetroProgressController> progressController = _ExportExcelProgress;
        QSharedPointer<AL_Interface::BehaviorIPXact_GlobalLibrary> behavior = _Behavior;

        QFuture<AL_Interface::ComponentExcelExportResult> future = QtConcurrent::run(
            [behavior, vlnv, progressController]() {
                return behavior->ExportComponentToExcel(
                    vlnv,
                    QString(),
                    [progressController](int done, int total, QString const& status) {
                        if (!progressController)
                        {
                            return;
                        }
                        QMetaObject::invokeMethod(progressController, [progressController, done, total, status]() {
                            if (!progressController || !progressController->IsOpen())
                            {
                                return;
                            }
                            if (total > 0)
                            {
                                progressController->SetProgress((100.0 * done) / total);
                            }
                            progressController->SetMessage(status);
                        }, Qt::QueuedConnection);
                    });
            });

        _ExportExcelWatcher->setFuture(future);
    }

    //-----
    // Function: GlobalLibrary::slotGlobalLibraryRequestImportComponentFromExcel()
    // Date: 09.09.2026
    // Metro Yes/No warning, file dialog, then Progress + Concurrent Import.
    // Changed: 09.09.2026 — User selects .xlsx via QFileDialog instead of fixed Export.xlsx.
    // Changed: 14.09.2026 — Also block while vendor Copy to Project Library is running.
    //-----
    void GlobalLibrary::slotGlobalLibraryRequestImportComponentFromExcel(const VLNV& vlnv)
    {
        if (AwmAppLifecycle::IsApplicationShuttingDown())
        {
            return;
        }
        if (_ExportExcelInProgress || _ExportExcelWatcher->isRunning()
            || _CopyToGLibInProgress || _CopyToGLibWatcher->isRunning()
            || _CopyVendorToPrjLibInProgress || _CopyVendorToPrjLibWatcher->isRunning())
        {
            return;
        }
        if (!_pMainWindow || !_Behavior)
        {
            emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
                QStringLiteral("Import All Data from Excel"),
                QStringLiteral("Main window or Behavior is not ready."));
            return;
        }
        if (!vlnv.isValid() || !_GlobalLibraryHandler || !_GlobalLibraryHandler->contains(vlnv))
        {
            emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
                QStringLiteral("Import All Data from Excel"),
                QStringLiteral("Component not found in Global Library: %1").arg(vlnv.toString()));
            return;
        }

        // Changed: 09.09.2026 — Warning title + red bold title / "This cannot be undone".
        // Changed: 09.09.2026 — Body refers to the Excel file the user will select next.
        // Changed: 14.09.2026 — Confirm via MetroMessageDialog::ShowWarning (rich text).
        QString const warningTitle = QStringLiteral("Warning : Import All Data from Excel");
        QString const warningBody = QStringLiteral(
            "Importing will replace all existing Parameters, Physical Ports, "
            "Bus interfaces, and Port maps with data from the selected Excel file.<br/><br/>"
            "<span style=\"color:#C42B1C; font-weight:bold;\">This cannot be undone.</span><br/><br/>"
            "Component: %1<br/><br/>"
            "Do you want to continue?")
            .arg(vlnv.toString().toHtmlEscaped());

        if (MetroMessageDialog::ShowWarning(
                _pMainWindow,
                warningTitle,
                warningBody,
                QStringLiteral("Yes"),
                QStringLiteral("No"),
                true) != EMessageDialogResult::Affirmative)
        {
            return;
        }

        // Changed: 09.09.2026 — User picks the .xlsx via file dialog (default: component Export.xlsx).
        QString defaultImportPath = _Behavior->GetAbsolutPath(vlnv);
        if (!defaultImportPath.isEmpty())
        {
            defaultImportPath = QDir(defaultImportPath).filePath(QStringLiteral("Export.xlsx"));
        }

        QFileDialog fileDialog(_pMainWindow, QStringLiteral("Import All Data from Excel"));
        fileDialog.setAcceptMode(QFileDialog::AcceptOpen);
        fileDialog.setFileMode(QFileDialog::ExistingFile);
        fileDialog.setNameFilter(QStringLiteral("Excel files (*.xlsx)"));
        // Changed: 13.09.2026 — Windows native file dialog; Linux Qt dialog with nav icons.
        AL_UI::AwmFileDialog::ApplyPlatformPolicy(fileDialog);

        if (!defaultImportPath.isEmpty())
        {
            QFileInfo const defaultInfo(defaultImportPath);
            fileDialog.setDirectory(defaultInfo.absolutePath());
            fileDialog.selectFile(defaultInfo.fileName());
        }
        if (fileDialog.exec() != QDialog::Accepted)
        {
            return;
        }
        QStringList const selectedFiles = fileDialog.selectedFiles();
        if (selectedFiles.isEmpty())
        {
            return;
        }
        QString const selectedImportPath = selectedFiles.first();
        if (selectedImportPath.isEmpty() || !QFile::exists(selectedImportPath))
        {
            emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
                QStringLiteral("Import All Data from Excel"),
                QStringLiteral("Import file not found: %1").arg(selectedImportPath));
            return;
        }

        _ExportExcelInProgress = true;
        _ExportExcelVlnv = vlnv;
        _ExcelIOIsImport = true;

        MetroDialogSettings progressSettings;
        progressSettings.AffirmativeButtonText = QStringLiteral("Close now");
        progressSettings.ColorScheme = EMetroDialogColorScheme::Theme;
        progressSettings.AnimateShow = false;
        progressSettings.AnimateHide = false;
        progressSettings.ContentSideMarginPx = 10;

        _ExportExcelProgress = MetroProgressDialog::Show(
            _pMainWindow,
            QStringLiteral("Import All Data from Excel"),
            QStringLiteral("Preparing import..."),
            progressSettings);
        if (_ExportExcelProgress)
        {
            _ExportExcelProgress->SetCancelable(false);
            _ExportExcelProgress->SetProgress(0.0);
        }

        QPointer<MetroProgressController> progressController = _ExportExcelProgress;
        QSharedPointer<AL_Interface::BehaviorIPXact_GlobalLibrary> behavior = _Behavior;

        QFuture<AL_Interface::ComponentExcelExportResult> future = QtConcurrent::run(
            [behavior, vlnv, selectedImportPath, progressController]() {
                AL_Interface::ComponentExcelImportResult const importResult =
                    behavior->ImportComponentFromExcel(
                        vlnv,
                        selectedImportPath,
                        [progressController](int done, int total, QString const& status) {
                            if (!progressController)
                            {
                                return;
                            }
                            QMetaObject::invokeMethod(progressController, [progressController, done, total, status]() {
                                if (!progressController || !progressController->IsOpen())
                                {
                                    return;
                                }
                                if (total > 0)
                                {
                                    progressController->SetProgress((100.0 * done) / total);
                                }
                                progressController->SetMessage(status);
                            }, Qt::QueuedConnection);
                        });

                AL_Interface::ComponentExcelExportResult result;
                result.success = importResult.success;
                result.errorMessage = importResult.errorMessage;
                result.outputPath = importResult.outputPath;
                result.sheetNamesWritten = importResult.sheetNamesWritten;
                return result;
            });

        _ExportExcelWatcher->setFuture(future);
    }

    //-----
    // Function: GlobalLibrary::slotGlobalLibraryRequestExportComponentToZip()
    // Date: 13.09.2026
    // File Dialog for zip name, then password card, Busy + Concurrent zip of Component folders.
    // Changed: 13.09.2026 — Windows native file dialog; Linux Qt dialog with nav icons.
    // Changed: 13.09.2026 — Metro password card (Skip = plain ZIP).
    // Changed: 13.09.2026 — Shared last folder with Import from ZIP.
    // Changed: 14.09.2026 — Also block while vendor Copy to Project Library is running.
    // Changed: 14.09.2026 — Pack via TarZip (stem.tar + G-Lib stem.json).
    //-----
    void GlobalLibrary::slotGlobalLibraryRequestExportComponentToZip(const VLNV& vlnv)
    {
        if (AwmAppLifecycle::IsApplicationShuttingDown())
        {
            return;
        }
        if (_ExportZipInProgress || _ExportZipWatcher->isRunning()
            || _ImportZipInProgress || _ImportZipWatcher->isRunning()
            || _CopyToGLibInProgress || _CopyToGLibWatcher->isRunning()
            || _CopyVendorToPrjLibInProgress || _CopyVendorToPrjLibWatcher->isRunning())
        {
            return;
        }
        if (!_pMainWindow)
        {
            emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
                QStringLiteral("Export to ZIP"),
                QStringLiteral("Main window is not ready."));
            return;
        }
        if (!vlnv.isValid() || !_GlobalLibraryHandler || !_GlobalLibraryHandler->contains(vlnv))
        {
            emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
                QStringLiteral("Export to ZIP"),
                QStringLiteral("Component not found in Global Library: %1").arg(vlnv.toString()));
            return;
        }

        QString defaultDir = _GlobalLibraryHandler->getDirectoryPath(vlnv);
        if (defaultDir.isEmpty() || !QDir(defaultDir).exists())
        {
            defaultDir = AwmProperties::Inst()->getDir_GlobalLibrary_Default();
        }
        // Changed: 13.09.2026 — Reuse last Import/Export ZIP folder when it still exists.
        defaultDir = LoadGlibZipDialogDirectory(defaultDir);
        QString const defaultName =
            vlnv.getName() + QLatin1Char('_') + vlnv.getVersion() + QStringLiteral(".zip");

        QFileDialog fileDialog(_pMainWindow, QStringLiteral("Export to ZIP"));
        fileDialog.setAcceptMode(QFileDialog::AcceptSave);
        fileDialog.setFileMode(QFileDialog::AnyFile);
        fileDialog.setNameFilter(QStringLiteral("ZIP files (*.zip)"));
        fileDialog.setDefaultSuffix(QStringLiteral("zip"));
        // Changed: 13.09.2026 — Windows native file dialog; Linux Qt dialog with nav icons.
        AL_UI::AwmFileDialog::ApplyPlatformPolicy(fileDialog);
        if (!defaultDir.isEmpty())
        {
            fileDialog.setDirectory(defaultDir);
        }
        fileDialog.selectFile(defaultName);
        if (fileDialog.exec() != QDialog::Accepted)
        {
            return;
        }
        QStringList const selectedFiles = fileDialog.selectedFiles();
        if (selectedFiles.isEmpty())
        {
            return;
        }
        QString const zipPath = selectedFiles.first();
        if (zipPath.isEmpty())
        {
            return;
        }
        SaveGlibZipDialogDirectory(zipPath);

        // Changed: 13.09.2026 — Always show Metro password card; Skip yields a plain ZIP.
        QString zipPassword;
        if (!MetroPasswordDialog::Exec(
                _pMainWindow, QStringLiteral("Export to ZIP"), &zipPassword))
        {
            return;
        }

        _ExportZipInProgress = true;
        _ExportZipVlnv = vlnv;

        emit AwmSignal2::GetInst()->signalWindowBusyDialogShow(
            QStringLiteral("Export to ZIP"),
            QStringLiteral("Creating ZIP archive..."));

        emit AwmSignal::GetInst()->signalLogWork(
            EWorkType::App,
            ELogType::Info,
            QStringLiteral("Export to ZIP start: %1 → %2 (%3)")
                .arg(vlnv.toDisplayString(), zipPath,
                    zipPassword.isEmpty()
                        ? QStringLiteral("no password")
                        : QStringLiteral("password set")));

        QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> handler = _GlobalLibraryHandler;
        QFuture<ComponentZipExportResult> future = QtConcurrent::run(
            [handler, vlnv, zipPath, zipPassword]() {
                ComponentZipExportResult result;
                result.outputPath = zipPath;
                if (handler.isNull())
                {
                    result.errorMessage = QStringLiteral("Global Library handler is not ready.");
                    return result;
                }
                QList<VLNV> const vlnvs = CollectComponentZipVlnvs(handler, vlnv);
                if (!ZipVlnvDirectories(
                        handler, vlnvs, zipPath, zipPassword,
                        result.fileCount, result.errorMessage))
                {
                    return result;
                }
                result.success = true;
                return result;
            });

        _ExportZipWatcher->setFuture(future);
    }

    //-----
    // Function: GlobalLibrary::slotGlobalLibraryRequestImportFromZip()
    // Date: 13.09.2026
    // File Dialog for zip, then Busy + Concurrent extract of VLNV folders; skip existing VLNVs.
    // Changed: 13.09.2026 — Windows native file dialog; Linux Qt dialog with nav icons.
    // Changed: 13.09.2026 — Shared last folder with Export to ZIP.
    // Changed: 13.09.2026 — Encrypted ZIP: Metro unlock password card before extract.
    // Changed: 14.09.2026 — Also block while vendor Copy to Project Library is running.
    // Changed: 14.09.2026 — Unpack via TarZip; reject missing JSON and Project archives.
    //-----
    void GlobalLibrary::slotGlobalLibraryRequestImportFromZip()
    {
        if (AwmAppLifecycle::IsApplicationShuttingDown())
        {
            return;
        }
        if (_ExportZipInProgress || _ExportZipWatcher->isRunning()
            || _ImportZipInProgress || _ImportZipWatcher->isRunning()
            || _CopyToGLibInProgress || _CopyToGLibWatcher->isRunning()
            || _CopyVendorToPrjLibInProgress || _CopyVendorToPrjLibWatcher->isRunning())
        {
            return;
        }
        if (!_pMainWindow)
        {
            emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
                QStringLiteral("Import from ZIP"),
                QStringLiteral("Main window is not ready."));
            return;
        }
        if (!_GlobalLibraryHandler)
        {
            emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
                QStringLiteral("Import from ZIP"),
                QStringLiteral("Global Library handler is not ready."));
            return;
        }

        QString const glibRoot = AwmProperties::Inst()->getDir_GlobalLibrary_Default();
        if (glibRoot.isEmpty() || !QDir(glibRoot).exists())
        {
            emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
                QStringLiteral("Import from ZIP"),
                QStringLiteral("Global Library path is not valid."));
            return;
        }

        QFileDialog fileDialog(_pMainWindow, QStringLiteral("Import from ZIP"));
        fileDialog.setAcceptMode(QFileDialog::AcceptOpen);
        fileDialog.setFileMode(QFileDialog::ExistingFile);
        fileDialog.setNameFilter(QStringLiteral("ZIP files (*.zip)"));
        // Changed: 13.09.2026 — Windows native file dialog; Linux Qt dialog with nav icons.
        AL_UI::AwmFileDialog::ApplyPlatformPolicy(fileDialog);
        // Changed: 13.09.2026 — Reuse last Import/Export ZIP folder when it still exists.
        fileDialog.setDirectory(LoadGlibZipDialogDirectory(glibRoot));
        if (fileDialog.exec() != QDialog::Accepted)
        {
            return;
        }
        QStringList const selectedFiles = fileDialog.selectedFiles();
        if (selectedFiles.isEmpty())
        {
            return;
        }
        QString const zipPath = selectedFiles.first();
        if (zipPath.isEmpty() || !QFile::exists(zipPath))
        {
            emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
                QStringLiteral("Import from ZIP"),
                QStringLiteral("ZIP file not found: %1").arg(zipPath));
            return;
        }
        SaveGlibZipDialogDirectory(zipPath);

        QString zipPassword;
        // Changed: 13.09.2026 — Password ZIP: unlock card (no Confirm/Skip); Cancel aborts Import.
        // Changed: 14.09.2026 — Encryption probe uses TarZip (ZipCrypto moved to AL_Behavior).
        if (AL_Behavior::Archive::Factory::TarZip()->ArchiveIsEncrypted(zipPath))
        {
            if (!MetroPasswordDialog::ExecUnlock(
                    _pMainWindow,
                    QStringLiteral("Import from ZIP"),
                    &zipPassword))
            {
                return;
            }
        }

        _ImportZipInProgress = true;

        emit AwmSignal2::GetInst()->signalWindowBusyDialogShow(
            QStringLiteral("Import from ZIP"),
            QStringLiteral("Extracting ZIP archive..."));

        emit AwmSignal::GetInst()->signalLogWork(
            EWorkType::App,
            ELogType::Info,
            QStringLiteral("Import from ZIP start: %1").arg(zipPath));

        QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> handler = _GlobalLibraryHandler;
        QFuture<ZipImportResult> future = QtConcurrent::run(
            [handler, zipPath, glibRoot, zipPassword]() {
                ZipImportResult result;
                result.zipPath = zipPath;
                if (handler.isNull())
                {
                    result.errorMessage = QStringLiteral("Global Library handler is not ready.");
                    return result;
                }
                if (!ImportZipVlnvDirectories(
                        handler,
                        zipPath,
                        glibRoot,
                        result.importedFolders,
                        result.fileCount,
                        result.skippedFolderCount,
                        zipPassword,
                        result.errorMessage))
                {
                    return result;
                }
                result.importedFolderCount = result.importedFolders.size();
                result.success = true;
                return result;
            });

        _ImportZipWatcher->setFuture(future);
    }

    //-----
    // Function: GlobalLibrary::slotGlobalLibraryRequestCopyComponentToGlobalLibrary()
    // Date: 13.09.2026
    // Metro copy card (dest version _0), then Progress + Concurrent G-Lib copy.
    // Changed: 13.09.2026 — Do not copy related buses; dest Component only.
    // Changed: 14.09.2026 — Also block while vendor Copy to Project Library is running.
    //-----
    void GlobalLibrary::slotGlobalLibraryRequestCopyComponentToGlobalLibrary(const VLNV& srcVlnv)
    {
        if (AwmAppLifecycle::IsApplicationShuttingDown())
        {
            return;
        }
        if (_ExportExcelInProgress || _ExportExcelWatcher->isRunning()
            || _ExportZipInProgress || _ExportZipWatcher->isRunning()
            || _ImportZipInProgress || _ImportZipWatcher->isRunning()
            || _CopyToGLibInProgress || _CopyToGLibWatcher->isRunning()
            || _CopyVendorToPrjLibInProgress || _CopyVendorToPrjLibWatcher->isRunning())
        {
            return;
        }
        if (!_pMainWindow || !_GlobalLibraryHandler)
        {
            emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
                QStringLiteral("Copy Component to Global Library"),
                QStringLiteral("Main window or Global Library handler is not ready."));
            return;
        }
        if (srcVlnv.getType() != VLNV::COMPONENT || !_GlobalLibraryHandler->contains(srcVlnv))
        {
            emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
                QStringLiteral("Copy Component to Global Library"),
                QStringLiteral("Component not found in Global Library: %1").arg(srcVlnv.toString()));
            return;
        }

        MetroCopyGLibToGLibDialog::Fields srcFields;
        srcFields.vendor = srcVlnv.getVendor();
        srcFields.library = srcVlnv.getLibrary();
        srcFields.name = srcVlnv.getName();
        srcFields.version = srcVlnv.getVersion();

        QStringList vendorSuggestions;
        QStringList librarySuggestions;
        QStringList nameSuggestions;
        for (VLNV const& vlnv : _GlobalLibraryHandler->getAllVLNVs())
        {
            if (vlnv.getType() != VLNV::COMPONENT)
            {
                continue;
            }
            vendorSuggestions.append(vlnv.getVendor());
            librarySuggestions.append(vlnv.getLibrary());
            nameSuggestions.append(vlnv.getName());
        }
        vendorSuggestions.removeDuplicates();
        librarySuggestions.removeDuplicates();
        nameSuggestions.removeDuplicates();
        vendorSuggestions.sort(Qt::CaseInsensitive);
        librarySuggestions.sort(Qt::CaseInsensitive);
        nameSuggestions.sort(Qt::CaseInsensitive);

        QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> handler = _GlobalLibraryHandler;
        auto destExists = [handler](
            QString const& vendor, QString const& library, QString const& name, QString const& version) {
            if (handler.isNull())
            {
                return false;
            }
            VLNV dest(VLNV::COMPONENT, vendor, library, name, version);
            return handler->contains(dest);
        };

        MetroCopyGLibToGLibDialog::Fields destFields;
        if (!MetroCopyGLibToGLibDialog::Exec(
                _pMainWindow,
                QStringLiteral("Copy Component to Global Library"),
                srcFields,
                destExists,
                vendorSuggestions,
                librarySuggestions,
                nameSuggestions,
                &destFields))
        {
            return;
        }

        VLNV const destVlnv(
            VLNV::COMPONENT,
            destFields.vendor,
            destFields.library,
            destFields.name,
            destFields.version);
        RunCopyToGlobalLibrary(srcVlnv, destVlnv, true);
    }

    //-----
    // Function: GlobalLibrary::slotGlobalLibraryRequestCopyBusToGlobalLibrary()
    // Date: 13.09.2026
    // Metro copy card (dest version _0), then Progress + Concurrent G-Lib Bus copy.
    // Changed: 14.09.2026 — Also block while vendor Copy to Project Library is running.
    //-----
    void GlobalLibrary::slotGlobalLibraryRequestCopyBusToGlobalLibrary(const VLNV& srcVlnv)
    {
        if (AwmAppLifecycle::IsApplicationShuttingDown())
        {
            return;
        }
        if (_ExportExcelInProgress || _ExportExcelWatcher->isRunning()
            || _ExportZipInProgress || _ExportZipWatcher->isRunning()
            || _ImportZipInProgress || _ImportZipWatcher->isRunning()
            || _CopyToGLibInProgress || _CopyToGLibWatcher->isRunning()
            || _CopyVendorToPrjLibInProgress || _CopyVendorToPrjLibWatcher->isRunning())
        {
            return;
        }
        if (!_pMainWindow || !_GlobalLibraryHandler)
        {
            emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
                QStringLiteral("Copy Bus to Global Library"),
                QStringLiteral("Main window or Global Library handler is not ready."));
            return;
        }
        if (srcVlnv.getType() != VLNV::BUSDEFINITION || !_GlobalLibraryHandler->contains(srcVlnv))
        {
            emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
                QStringLiteral("Copy Bus to Global Library"),
                QStringLiteral("Bus not found in Global Library: %1").arg(srcVlnv.toString()));
            return;
        }

        MetroCopyGLibToGLibDialog::Fields srcFields;
        srcFields.vendor = srcVlnv.getVendor();
        srcFields.library = srcVlnv.getLibrary();
        srcFields.name = srcVlnv.getName();
        srcFields.version = srcVlnv.getVersion();

        QStringList vendorSuggestions;
        QStringList librarySuggestions;
        QStringList nameSuggestions;
        for (VLNV const& vlnv : _GlobalLibraryHandler->getAllVLNVs())
        {
            if (vlnv.getType() != VLNV::BUSDEFINITION)
            {
                continue;
            }
            vendorSuggestions.append(vlnv.getVendor());
            librarySuggestions.append(vlnv.getLibrary());
            nameSuggestions.append(vlnv.getName());
        }
        vendorSuggestions.removeDuplicates();
        librarySuggestions.removeDuplicates();
        nameSuggestions.removeDuplicates();
        vendorSuggestions.sort(Qt::CaseInsensitive);
        librarySuggestions.sort(Qt::CaseInsensitive);
        nameSuggestions.sort(Qt::CaseInsensitive);

        QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> handler = _GlobalLibraryHandler;
        auto destExists = [handler](
            QString const& vendor, QString const& library, QString const& name, QString const& version) {
            if (handler.isNull())
            {
                return false;
            }
            VLNV dest(VLNV::BUSDEFINITION, vendor, library, name, version);
            return handler->contains(dest);
        };

        MetroCopyGLibToGLibDialog::Fields destFields;
        if (!MetroCopyGLibToGLibDialog::Exec(
                _pMainWindow,
                QStringLiteral("Copy Bus to Global Library"),
                srcFields,
                destExists,
                vendorSuggestions,
                librarySuggestions,
                nameSuggestions,
                &destFields))
        {
            return;
        }

        VLNV const destVlnv(
            VLNV::BUSDEFINITION,
            destFields.vendor,
            destFields.library,
            destFields.name,
            destFields.version);
        RunCopyToGlobalLibrary(srcVlnv, destVlnv, false);
    }

    //-----
    // Function: GlobalLibrary::RunCopyToGlobalLibrary()
    // Date: 13.09.2026
    // Show MetroProgressDialog and copy on a Concurrent worker.
    // Changed: 13.09.2026 — Drop copyInternalBuses; Component copy writes dest Component only.
    //-----
    void GlobalLibrary::RunCopyToGlobalLibrary(
        VLNV const& srcVlnv,
        VLNV const& destVlnv,
        bool isComponent)
    {
        _CopyToGLibInProgress = true;
        _CopyToGLibDestVlnv = destVlnv;
        _CopyToGLibTitle = isComponent
            ? QStringLiteral("Copy Component to Global Library")
            : QStringLiteral("Copy Bus to Global Library");

        emit AwmSignal::GetInst()->signalLogWork(
            EWorkType::Design_GlobalLibaray,
            ELogType::Info,
            QStringLiteral("Start %1...").arg(_CopyToGLibTitle));
        emit AwmSignal::GetInst()->signalLogWork(
            EWorkType::Design_GlobalLibaray,
            ELogType::Info,
            QStringLiteral("  src : ") + srcVlnv.toDisplayString());
        emit AwmSignal::GetInst()->signalLogWork(
            EWorkType::Design_GlobalLibaray,
            ELogType::Info,
            QStringLiteral("  dest : ") + destVlnv.toDisplayString());

        MetroDialogSettings progressSettings;
        progressSettings.AffirmativeButtonText = QStringLiteral("Close now");
        progressSettings.ColorScheme = EMetroDialogColorScheme::Theme;
        progressSettings.AnimateShow = false;
        progressSettings.AnimateHide = false;
        progressSettings.ContentSideMarginPx = 10;

        _CopyToGLibProgress = MetroProgressDialog::Show(
            _pMainWindow,
            _CopyToGLibTitle,
            QStringLiteral("Preparing copy..."),
            progressSettings);
        if (_CopyToGLibProgress)
        {
            _CopyToGLibProgress->SetCancelable(false);
            _CopyToGLibProgress->SetProgress(0.0);
        }

        QPointer<MetroProgressController> progressController = _CopyToGLibProgress;
        QSharedPointer<AL_Interface::BehaviorIPXact_GlobalLibraryCopy> behavior =
            AL_Behavior::IPXact::Factory::GlobalLibraryCopy(_GlobalLibraryHandler);

        QFuture<AL_Interface::CopyGLibToGLibResult> future = QtConcurrent::run(
            [behavior, srcVlnv, destVlnv, isComponent, progressController]() {
                auto progress = [progressController](int done, int total, QString const& status) {
                    if (!progressController)
                    {
                        return;
                    }
                    QMetaObject::invokeMethod(progressController, [progressController, done, total, status]() {
                        if (!progressController || !progressController->IsOpen())
                        {
                            return;
                        }
                        if (total > 0)
                        {
                            progressController->SetProgress(
                                static_cast<double>(done) / static_cast<double>(total));
                        }
                        progressController->SetMessage(status);
                    }, Qt::QueuedConnection);
                };
                if (isComponent)
                {
                    return behavior->CopyComponentToGlobalLibrary(srcVlnv, destVlnv, progress);
                }
                return behavior->CopyBusToGlobalLibrary(srcVlnv, destVlnv, progress);
            });

        _CopyToGLibWatcher->setFuture(future);
    }

    //-----
    // Function: GlobalLibrary::slotGlobalLibraryRequestCopyVendorToProjectLibrary()
    // Date: 14.09.2026
    // Busy + Concurrent copy of vendor Components/Buses; dest VLNV equals src.
    // Skip VLNVs already in Project Library. Same no-project Error as leaf Copy.
    //-----
    void GlobalLibrary::slotGlobalLibraryRequestCopyVendorToProjectLibrary(const QString& vendor)
    {
        if (AwmAppLifecycle::IsApplicationShuttingDown())
        {
            return;
        }
        if (_ExportExcelInProgress || _ExportExcelWatcher->isRunning()
            || _ExportZipInProgress || _ExportZipWatcher->isRunning()
            || _ImportZipInProgress || _ImportZipWatcher->isRunning()
            || _CopyToGLibInProgress || _CopyToGLibWatcher->isRunning()
            || _CopyVendorToPrjLibInProgress || _CopyVendorToPrjLibWatcher->isRunning())
        {
            return;
        }
        if (vendor.isEmpty())
        {
            return;
        }
        if (!_pMainWindow)
        {
            emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
                QStringLiteral("Copy Vendor to Project Library"),
                QStringLiteral("Main window is not ready."));
            return;
        }

        // Changed: 14.09.2026 — Same Metro Error as leaf Copy to Project Library.
        if (AwmProperties::Inst()->Project_Default()->Dir().isEmpty())
        {
            MetroMessageDialog::ShowError(
                _pMainWindow,
                QStringLiteral("Error"),
                QStringLiteral(
                    "No project is loaded.\n"
                    "Open or create a project before copying from Global Library to the Project Library."));
            return;
        }
        if (!_ProjectLibraryHandler || !_GlobalLibraryHandler)
        {
            MetroMessageDialog::ShowError(
                _pMainWindow,
                QStringLiteral("Error"),
                QStringLiteral("Project Library handler is not ready."));
            return;
        }

        QList<VLNV> busVlnvs;
        QList<VLNV> componentVlnvs;
        for (VLNV const& vlnv : _GlobalLibraryHandler->getAllVLNVs())
        {
            if (vlnv.getVendor() != vendor)
            {
                continue;
            }
            if (vlnv.getType() == VLNV::BUSDEFINITION)
            {
                busVlnvs.append(vlnv);
            }
            else if (vlnv.getType() == VLNV::COMPONENT)
            {
                componentVlnvs.append(vlnv);
            }
        }
        if (busVlnvs.isEmpty() && componentVlnvs.isEmpty())
        {
            emit AwmSignal::GetInst()->signalLogWork(
                EWorkType::Design_ProjectLibaray,
                ELogType::Info,
                QStringLiteral("Copy Vendor to Project Library: no Component or Bus under vendor %1")
                    .arg(vendor));
            return;
        }

        _CopyVendorToPrjLibInProgress = true;

        emit AwmSignal2::GetInst()->signalWindowBusyDialogShow(
            QStringLiteral("Copy Vendor to Project Library"),
            QStringLiteral("Copying vendor items to Project Library..."));

        emit AwmSignal::GetInst()->signalLogWork(
            EWorkType::Design_ProjectLibaray,
            ELogType::Info,
            QStringLiteral("Start Copy Vendor to Project Library: vendor=%1, buses=%2, components=%3")
                .arg(vendor)
                .arg(busVlnvs.size())
                .arg(componentVlnvs.size()));

        QSharedPointer<AL_Interface::BehaviorIPXact_ProjectLibrary> behavior =
            AL_Behavior::IPXact::Factory::ProjectLibraryCopy(_GlobalLibraryHandler, _ProjectLibraryHandler);
        QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectHandler = _ProjectLibraryHandler;

        QFuture<VendorCopyToPrjLibResult> future = QtConcurrent::run(
            [behavior, projectHandler, busVlnvs, componentVlnvs, vendor]() {
                VendorCopyToPrjLibResult result;
                result.vendor = vendor;

                auto copyOrSkip = [&](VLNV const& vlnv, bool isBus) {
                    if (projectHandler.isNull() || behavior.isNull())
                    {
                        result.failed++;
                        emit AwmSignal::GetInst()->signalLogWork(
                            EWorkType::Design_ProjectLibaray,
                            ELogType::Error,
                            QStringLiteral("Cannot copy %1: library handler is not ready.")
                                .arg(vlnv.toDisplayString()));
                        return;
                    }
                    if (projectHandler->contains(vlnv))
                    {
                        result.skipped++;
                        emit AwmSignal::GetInst()->signalLogWork(
                            EWorkType::Design_ProjectLibaray,
                            ELogType::Info,
                            QStringLiteral("Skip (already in Project Library): ")
                                + vlnv.toDisplayString());
                        return;
                    }

                    AL_Interface::CopyGLibToPrjLibResult copyResult = isBus
                        ? behavior->CopyBusFromGlobalLibrary(
                            vlnv, vlnv, std::function<void(int, int, QString const&)>())
                        : behavior->CopyComponentFromGlobalLibrary(
                            vlnv, vlnv, true, std::function<void(int, int, QString const&)>());
                    if (copyResult.success)
                    {
                        result.copied++;
                    }
                    else
                    {
                        result.failed++;
                        emit AwmSignal::GetInst()->signalLogWork(
                            EWorkType::Design_ProjectLibaray,
                            ELogType::Error,
                            QStringLiteral("Failed to copy %1: %2")
                                .arg(
                                    vlnv.toDisplayString(),
                                    copyResult.errorMessage.isEmpty()
                                        ? QStringLiteral("Copy failed.")
                                        : copyResult.errorMessage));
                    }
                };

                for (VLNV const& busVlnv : busVlnvs)
                {
                    copyOrSkip(busVlnv, true);
                }
                for (VLNV const& componentVlnv : componentVlnvs)
                {
                    copyOrSkip(componentVlnv, false);
                }
                return result;
            });

        _CopyVendorToPrjLibWatcher->setFuture(future);
    }

    void GlobalLibrary::pythonOutputReaderCb(void* obj, QProcess* process)
    {
        GlobalLibrary* pobj = (GlobalLibrary*)obj;
        pobj->pythonOutputReader(process);
    }

    void GlobalLibrary::pythonOutputReader(QProcess* process)
    {
        while (process->canReadLine())
        {
            QString output = process->readLine();
            QString outputTrimmed = output.replace("\n", "").replace("\r", "");
            if (output != "")
            {
                //consoleTcl->appendUndefinedMessage(outputTrimmed);
                //outputText.append(outputTrimmed);

                //emit inputMessage("create project " + project.getName() + " " + project.getVendor() + " " + project.getVersion());
                emit noticeMessage(outputTrimmed);

                ALOGD("[MainWindow,Py,Log]" << outputTrimmed);
            }
        }
    }

    bool GlobalLibrary::DLG_ComponentWizardLibrary(QSharedPointer<AL_IPXACTModels::Component> component, QString const& directory)
    {
        bool bRet;

        AL_KactusAPI::LibraryInterface* projectHandler = NULL;// _ModelProject->GetProjectDesignHandler().get();
        AL_KactusAPI::LibraryInterface* libraryHandler = _GlobalLibraryHandler.get();

        // Open the component wizard.
        AL_UI::ComponentWizard wizard(component, directory, projectHandler, libraryHandler, _pMainWindow);

        QString styleSheet("*[mandatoryField=\"true\"] { background-color: LemonChiffon; }");
        wizard.setStyleSheet(styleSheet);
        if (wizard.exec() == QDialog::Accepted)
        {
            // Save wizard changes.
            if (libraryHandler->writeModelToFile(wizard.getComponent()))
            {
                
            }
            bRet = true;
        }
        else {
            bRet = false;
        }

        return bRet;
    }

        
} // end of 'namespace AL_Model'

