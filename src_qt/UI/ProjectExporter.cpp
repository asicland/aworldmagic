#include <UI/BuildOptions.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/AwmSignal.h>
/*
 *      Created on: 11.1.2024
 *      Author: P.H.G
 *      Filename: ProjectTreeView.cpp
 *      Project: AWM
 *      Description :
 *          Exports the selected library items.
 */


#include <UI/Dialogs/ProjectExportDialog/ProjectExportDialog.h>

#include "ProjectItemSelectionFactory.h"

//#include "MessageMediator.h"

#include "ProjectExporter.h"
#include <UI/Common/AwmFileDialog.h>
#include <UI/ProjectZipDialogPath.h>
#include <AL_Theme/Widgets/Dialogs/MetroMessageDialog.h>
#include <AL_Theme/Widgets/Dialogs/MetroPasswordDialog.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_Behavior/Factory.h>

namespace AL_UI
{

//-----------------------------------------------------------------------------
// Function: ProjectExporter::ProjectExporter()
//-----------------------------------------------------------------------------
ProjectExporter::ProjectExporter(AL_KactusAPI::LibraryInterface* libraryAccess,
    QWidget* dialogParentWidget, QObject* parent):
QObject(parent),
libraryAccess_(libraryAccess),
dialogParentWidget_(dialogParentWidget),
_PackWatcher(new QFutureWatcher<PackResult>(this)),
_PackInProgress(false)
{
    // Changed: 14.09.2026 — Concurrent tar+zip pack; Busy hides in slotPackFinished.
    connect(_PackWatcher, &QFutureWatcher<PackResult>::finished,
        this, &ProjectExporter::slotPackFinished);
}

//-----------------------------------------------------------------------------
// Function: ProjectExporter::onExportItem()
//-----------------------------------------------------------------------------
void ProjectExporter::onExportItem(VLNV const& vlnv)
{
    onExportItems("", QList<VLNV>() << vlnv);
}

//-----------------------------------------------------------------------------
// Function: ProjectExporter::onExportItems()
//-----------------------------------------------------------------------------
void ProjectExporter::onExportItems(const QString& name, const QList<VLNV> vlnvs)
{
    if (vlnvs.isEmpty())
    {
        return;
    }
    if (IsBusy())
    {
        return;
    }

    // get the current working directory and save it to be restored in the end of the function
    QDir savedWorkingDirectory = QDir::current();

    ProjectExportDialog* exportDialog = new ProjectExportDialog(dialogParentWidget_);
//    ProjectItemSelectionFactory::constructItemsForSelectionDialog(libraryAccess_, exportDialog, vlnvs);

    if (exportDialog->exec() == QDialog::Rejected)
    {
        return;
    }

    QString destinationPath = exportDialog->getTargetDirectory();
    QString sourcePath = AwmProperties::Inst()->Project_Default()->Dir() + "/" + name;
    QString const zipPath = QDir(destinationPath).filePath(name + QStringLiteral(".zip"));

    StartPack(zipPath, sourcePath, name);

    QDir::setCurrent(savedWorkingDirectory.absolutePath());
}

//-----------------------------------------------------------------------------
// Function: ProjectExporter::onExportItem()
// Changed: 13.09.2026 — Linux Qt file dialog via PlatformOptions; Windows native.
// Changed: 14.09.2026 — Write `{dir}/{folder}.zip` via TarZip (password, Busy, Concurrent).
// Changed: 15.09.2026 — Open project only; AcceptSave file dialog; Name_yymmdd_HHmmss.zip;
// shared Import/Export last directory.
//-----------------------------------------------------------------------------
void ProjectExporter::onExportItem()
{
    if (IsBusy())
    {
        return;
    }

#ifdef __AL_AWM_MODIFY__
    QString const sourcePath = AwmProperties::Inst()->Project_Default()->Dir();
#else
    QString const sourcePath = SettingManager::getDefaultProjectLocation();
#endif
    if (sourcePath.isEmpty() || !QDir(sourcePath).exists())
    {
        // Changed: 15.09.2026 — Metro Error when no project is open.
        MetroMessageDialog::ShowError(
            dialogParentWidget_,
            QStringLiteral("Export Project"),
            QStringLiteral("No project is open."));
        emit signalExportFinished(false);
        return;
    }

    QDir projectDir(sourcePath);
    QString const folderName = projectDir.dirName();
    QString const defaultName =
        folderName + QLatin1Char('_')
        + QDateTime::currentDateTime().toString(QStringLiteral("yyMMdd_HHmmss"))
        + QStringLiteral(".zip");
    QString const defaultDir =
        ProjectZipDialogPath::Load(ProjectZipDialogPath::FallbackDirectory());

    QFileDialog fileDialog(dialogParentWidget_, QStringLiteral("Export Project"));
    fileDialog.setAcceptMode(QFileDialog::AcceptSave);
    fileDialog.setFileMode(QFileDialog::AnyFile);
    fileDialog.setNameFilter(QStringLiteral("ZIP files (*.zip)"));
    fileDialog.setDefaultSuffix(QStringLiteral("zip"));
    AL_UI::AwmFileDialog::ApplyPlatformPolicy(fileDialog);
    if (!defaultDir.isEmpty())
    {
        fileDialog.setDirectory(defaultDir);
    }
    fileDialog.selectFile(defaultName);
    if (fileDialog.exec() != QDialog::Accepted)
    {
        emit signalExportFinished(false);
        return;
    }
    QStringList const selectedFiles = fileDialog.selectedFiles();
    if (selectedFiles.isEmpty())
    {
        emit signalExportFinished(false);
        return;
    }
    QString const zipPath = selectedFiles.first();
    if (zipPath.isEmpty())
    {
        emit signalExportFinished(false);
        return;
    }
    ProjectZipDialogPath::Save(zipPath);

    StartPack(zipPath, sourcePath, folderName);
}

//-----------------------------------------------------------------------------
// Function: ProjectExporter::onExportItem()
//-----------------------------------------------------------------------------
//void ProjectExporter::onExportItem()
//{
//    // get the current working directory and save it to be restored in the end of the function
//    QDir savedWorkingDirectory = QDir::current();

//    ProjectExportDialog* exportDialog = new ProjectExportDialog(dialogParentWidget_);
////    ProjectItemSelectionFactory::constructItemsForSelectionDialog(libraryAccess_, exportDialog, vlnvs);

//    if (exportDialog->exec() == QDialog::Rejected)
//    {
//        return;
//    }

//    QString destinationPath = exportDialog->getTargetDirectory();
//    QString sourcePath = SettingManager::getDefaultProjectLocation();

//    QDir companyDirectory(sourcePath);
//    QString companyName = companyDirectory.dirName(); // 디렉토리명

//    DocumentStatistics exportStatistics = exportSelectedObjects(destinationPath, sourcePath, companyName);

//    if (exportStatistics.documentCount > 0) {
//        QMessageBox::information(nullptr, "information", "Project export has been completed..");
//    }

//    emit noticeMessage(createExportMessage(exportStatistics, destinationPath));

//    QDir::setCurrent(savedWorkingDirectory.absolutePath());
//}

//-----------------------------------------------------------------------------
// Function: ProjectExporter::onExportProject()
//-----------------------------------------------------------------------------
void ProjectExporter::onExportProject()
{
    onExportItem();
//    QMessageBox::information(nullptr, "information", "Project export test..");
}

void ProjectExporter::compressFiles(const QStringList &inputFileNames, const QString &outputFileName)
{
//    QFile outputFile(outputFileName);

//    if (outputFile.open(QIODevice::WriteOnly))
//    {
//        QCompressor compressor(QCompressor::Gzip);

//        // Combine data from multiple files into a single QByteArray
//        QByteArray combinedData;
//        foreach (const QString &inputFileName, inputFileNames)
//        {
//            QFile inputFile(inputFileName);
//            if (inputFile.open(QIODevice::ReadOnly))
//            {
//                combinedData.append(inputFile.readAll());
//                inputFile.close();
//            }
//            else
//            {
//                // Handle file open error
//                qWarning() << "Failed to open file:" << inputFileName;
//            }
//        }

//        // Set the combined uncompressed data
//        compressor.addData(combinedData);

//        // Get the compressed data
//        QByteArray compressedData = compressor.result();

//        // Write the compressed data to the output file
//        QDataStream out(&outputFile);
//        out << compressedData;

//        outputFile.close();
//    }
//    else
//    {
//        // Handle output file open error
//        qWarning() << "Failed to open output file:" << outputFileName;
//    }
}

//-----------------------------------------------------------------------------
// Function: ProjectExporter::exportSelectedObjects()
//-----------------------------------------------------------------------------
//ProjectExporter::DocumentStatistics ProjectExporter::exportSelectedObjects(
//    QVector<ProjectSelectionListItem*> const& exportedItems, QString const& destinationPath, const QString& sourcePath)
//{
////    FileList handledFiles;
//    QDir destinationFolder(destinationPath);

////    InputSelection userSelections;
//    DocumentStatistics exportStatistics;

//    bool exportSuccess = false;

//    for (int i = 0; i < exportedItems.count(); i++)
//    {
//        ProjectSelectionListItem const* exportedItem = exportedItems.at(i);
//        exportSuccess = false;

//        directoryPath = libraryAccess_->getDirectoryPath(exportedItem->getVLNV());
//        QString absolutePath = libraryAccess_->getPath(exportedItem->getVLNV());

//        if (exportedItem->getType() == ProjectSelectionListItem::VLNVOJBECT)
//        {
//            QSharedPointer<AL_IPXACTModels::Document> vlnvDocument = libraryAccess_->getModel(exportedItem->getVLNV());
//            QSharedPointer<AL_IPXACTModels::Component> component = vlnvDocument.dynamicCast<AL_IPXACTModels::Component>();

//            if (component)
//            {
//                QVector<ProjectSelectionListItem const*> exportedComponentFiles =
//                    getExportedFilesForComponent(i, exportedItems);

//                exportSuccess = exportComponent(component, exportedComponentFiles, destinationFolder, handledFiles,
//                    userSelections, exportStatistics);
//            }
//            else
//            {
//                exportSuccess =
//                    exportObject(destinationFolder, exportedItem->getVLNV(), handledFiles, userSelections);
//            }

//            if (exportSuccess)
//            {
//                exportStatistics.documentCount++;
//            }
//        }
//    }

//    return exportStatistics;
//}



//-----------------------------------------------------------------------------
// Function: ProjectImporter::requestExportProject()
//-----------------------------------------------------------------------------
void ProjectExporter::requestExportProject(QString const& fileDest, QString const& filePath, QString const& filename)
{
    exportSelectedObjects(fileDest, filePath, filename);
}


//-----------------------------------------------------------------------------
// Function: ProjectExporter::exportSelectedObjects()
// Changed: 14.09.2026 — Pack `{dest}/{folder}.zip` via TarZip (plain ZIP, no Busy).
//-----------------------------------------------------------------------------
ProjectExporter::DocumentStatistics ProjectExporter::exportSelectedObjects(QString const& destinationPath, const QString& sourcePath, const QString& filename)
{
    DocumentStatistics exportStatistics;

    QDir dir(sourcePath);
    dir.cdUp();
    QString const parentPath = dir.absolutePath();
    QString const zipPath = QDir(destinationPath).filePath(filename + QStringLiteral(".zip"));

    QSharedPointer<AL_Interface::BehaviorArchive_TarZip> const archive =
        AL_Behavior::Archive::Factory::TarZip();
    QJsonObject spec;
    spec.insert(
        QStringLiteral("format"),
        AL_Interface::BehaviorArchive_TarZip::FormatProjectTarZip());
    spec.insert(
        QStringLiteral("kind"),
        AL_Interface::BehaviorArchive_TarZip::KindProject());
    spec.insert(QStringLiteral("version"), 1);
    spec.insert(QStringLiteral("projectFolderName"), filename);

    QString errorMessage;
    QString const emptyPassword;
    if (archive.isNull()
        || !archive->PackNamedFolder(parentPath, filename, zipPath, emptyPassword, spec, errorMessage))
    {
        qDebug() << "Project export failed:" << errorMessage;
        exportStatistics.documentCount = 0;
        return exportStatistics;
    }

    exportStatistics.documentCount++;
    return exportStatistics;
}

//-----
// Function: ProjectExporter::StartPack()
// Date: 14.09.2026
// Metro password card, Busy dialog, Concurrent PackNamedFolder into zipPath.
// Changed: 15.09.2026 — zipPath comes from the save file dialog (not dest/folder.zip).
//-----
void ProjectExporter::StartPack(
    QString const& zipPath,
    QString const& sourcePath,
    QString const& folderName)
{
    if (IsBusy())
    {
        return;
    }
    if (zipPath.isEmpty() || sourcePath.isEmpty() || folderName.isEmpty())
    {
        MetroMessageDialog::ShowError(
            dialogParentWidget_,
            QStringLiteral("Export Project"),
            QStringLiteral("Project path is not valid."));
        emit signalExportFinished(false);
        return;
    }

    QDir sourceDir(sourcePath);
    sourceDir.cdUp();
    QString const parentPath = sourceDir.absolutePath();

    QString zipPassword;
    if (!MetroPasswordDialog::Exec(
            dialogParentWidget_, QStringLiteral("Export Project"), &zipPassword))
    {
        emit signalExportFinished(false);
        return;
    }

    _PackInProgress = true;

    emit AwmSignal2::GetInst()->signalWindowBusyDialogShow(
        QStringLiteral("Export Project"),
        QStringLiteral("Creating ZIP archive..."));

    emit AwmSignal::GetInst()->signalLogWork(
        EWorkType::App,
        ELogType::Info,
        QStringLiteral("Export Project start: %1 → %2 (%3)")
            .arg(sourcePath, zipPath,
                zipPassword.isEmpty()
                    ? QStringLiteral("no password")
                    : QStringLiteral("password set")));

    QFuture<PackResult> future = QtConcurrent::run(
        [parentPath, folderName, zipPath, zipPassword]() {
            PackResult result;
            result.zipPath = zipPath;
            QSharedPointer<AL_Interface::BehaviorArchive_TarZip> const archive =
                AL_Behavior::Archive::Factory::TarZip();
            if (archive.isNull())
            {
                result.errorMessage = QStringLiteral("Archive Behavior is not ready.");
                return result;
            }
            QJsonObject spec;
            spec.insert(
                QStringLiteral("format"),
                AL_Interface::BehaviorArchive_TarZip::FormatProjectTarZip());
            spec.insert(
                QStringLiteral("kind"),
                AL_Interface::BehaviorArchive_TarZip::KindProject());
            spec.insert(QStringLiteral("version"), 1);
            spec.insert(QStringLiteral("projectFolderName"), folderName);
            if (!archive->PackNamedFolder(
                    parentPath, folderName, zipPath, zipPassword, spec, result.errorMessage))
            {
                return result;
            }
            result.success = true;
            return result;
        });
    _PackWatcher->setFuture(future);
}

//-----
// Function: ProjectExporter::slotPackFinished()
// Date: 14.09.2026
// Hide Busy; information box and logs on success, error popup on failure.
//-----
void ProjectExporter::slotPackFinished()
{
    PackResult const result = _PackWatcher->result();
    _PackInProgress = false;
    emit AwmSignal2::GetInst()->signalWindowBusyDialogHide();

    if (!result.success)
    {
        // Changed: 15.09.2026 — Metro Error for pack failures.
        MetroMessageDialog::ShowError(
            dialogParentWidget_,
            QStringLiteral("Export Project"),
            result.errorMessage.isEmpty()
                ? QStringLiteral("Project export failed.")
                : result.errorMessage);
        emit signalExportFinished(false);
        return;
    }

    // Changed: 15.09.2026 — MetroMessageDialog::ShowInfo instead of QMessageBox::information.
    MetroMessageDialog::ShowInfo(nullptr, QStringLiteral("information"),
        QStringLiteral("Project export has been completed.."));
    emit AwmSignal::GetInst()->signalLogApp(QStringLiteral("export %1").arg(result.zipPath));
    emit AwmSignal::GetInst()->signalLogNotice(
        QStringLiteral("[ INFO ] | Exported | Project exported."));
    emit signalExportFinished(true);
}

//-----------------------------------------------------------------------------
// Function: ProjectExporter::getExportedFilesForComponent()
//-----------------------------------------------------------------------------
QVector<ProjectSelectionListItem const*> ProjectExporter::getExportedFilesForComponent(int const& componentIndex,
    QVector<ProjectSelectionListItem *> const& exportedItems) const
{
    QVector<ProjectSelectionListItem const*> exportedFiles;

    for (int i = componentIndex + 1; i < exportedItems.count(); ++i)
    {
        ProjectSelectionListItem const* exportedItem = exportedItems.at(i);
        if (exportedItem->getType() == ProjectSelectionListItem::FILE)
        {
            exportedFiles.append(exportedItem);
        }
        else if (exportedItem->getType() == ProjectSelectionListItem::VLNVOJBECT)
        {
            QSharedPointer<const AL_IPXACTModels::Document> vlnvDocument =
                libraryAccess_->getModelReadOnly(exportedItem->getVLNV());
            if (!vlnvDocument.dynamicCast<const AL_IPXACTModels::Component>().isNull())
            {
                break;
            }
        }
    }

    return exportedFiles;
}

//-----------------------------------------------------------------------------
// Function: ProjectExporter::exportComponent()
//-----------------------------------------------------------------------------
bool ProjectExporter::exportComponent(QSharedPointer<AL_IPXACTModels::Component> component,
    QVector<ProjectSelectionListItem const *> exportedComponentFiles, QDir const& destinationFolder,
    FileList& handledFiles, InputSelection & selections, DocumentStatistics& exportStatistics)
{
    QString documentPath = libraryAccess_->getPath(component->getVlnv());
    QFileInfo documentFileInfo(documentPath);
    if (handledFiles.contains(documentFileInfo))
    {
        return false;
    }
    else
    {
        handledFiles.append(documentFileInfo);
    }

    QSharedPointer<AL_IPXACTModels::Document> cloneDocument = component->clone();
    if (!cloneDocument)
    {
        return false;
    }

    QSharedPointer<AL_IPXACTModels::Component> cloneComponent = cloneDocument.dynamicCast<AL_IPXACTModels::Component>();
    if (!cloneComponent)
    {
        return false;
    }

    const QDir savedWorkingDir = QDir::current();

    QDir::setCurrent(destinationFolder.absolutePath());

    QDir vlnvTargetDirectory;
    QString directoryPath = component->getVlnv().toString("/");
    if (!vlnvTargetDirectory.mkpath(directoryPath))
    {
//        emit errorMessage(tr("Could not create directory structure, aborting."));
        QDir::setCurrent(savedWorkingDir.absolutePath());
        return false;
    }

    vlnvTargetDirectory.setPath(directoryPath);

    QString targetDirectoryPath = vlnvTargetDirectory.absolutePath();
    QDir::setCurrent(targetDirectoryPath);

    QString cloneFileName =
        cloneComponent->getVlnv().getName() + '.' + cloneComponent->getVlnv().getVersion() + ".xml";

    QFileInfo cloneComponentInfo(cloneFileName);
    bool createCloneComponent = true;
    if (QFile::exists(cloneFileName) && !setActionForExistingFile(cloneFileName, selections))
    {
        createCloneComponent = false;
    }

    //! Copy selected files.
    for (auto file : exportedComponentFiles)
    {
        if (copyFile(ProjectSelectionListItem::FILE, QFileInfo(file->getPath()), component->getVlnv(),
            vlnvTargetDirectory, handledFiles, selections))
        {
            exportStatistics.fileCount++;
        }
    }

    //! Change the path of the contained, unselected files.
    QString originalDirectoryPath = libraryAccess_->getDirectoryPath(component->getVlnv());
    for (auto fileSet : *cloneComponent->getFileSets())
    {
        for (auto currentFile : *fileSet->getFiles())
        {
            if (!QFile::exists(currentFile->name()))
            {
                QFileInfo currentFileInfo(currentFile->name());
                if (QFile::exists(currentFileInfo.fileName()))
                {
                    currentFile->setName(currentFileInfo.fileName());
                }
                else
                {
                    changeFilePath(currentFile, fileSet, component, originalDirectoryPath, vlnvTargetDirectory);
                }
            }
        }
    }

    if (createCloneComponent)
    {
        // Bypass library since exported items are not stored in library.

        if (DocumentFileAccess::writeDocument(cloneComponent, cloneFileName) == false)
        {
//            emit errorMessage(QObject::tr("Could not open file %1 for writing.").arg(cloneFileName));
        }
    }

    QDir::setCurrent(savedWorkingDir.absolutePath());
    return createCloneComponent;
}

//-----------------------------------------------------------------------------
// Function: ProjectExporter::changeFilePath()
//-----------------------------------------------------------------------------
void ProjectExporter::changeFilePath(QSharedPointer<AL_IPXACTModels::File> file, QSharedPointer<AL_IPXACTModels::FileSet> containingFileSet,
    QSharedPointer<AL_IPXACTModels::Component> originalComponent, QString const& originalComponentPath,
    QDir const& destinationFolder)
{
    for (auto fileSet : *originalComponent->getFileSets())
    {
        if (fileSet->name() == containingFileSet->name())
        {
            for (auto originalFile : *fileSet->getFiles())
            {
                if (file->name() == originalFile->name())
                {
                    QString originalPath = originalComponentPath + '/' + originalFile->name();
                    QString directoryRelativePath = destinationFolder.relativeFilePath(originalPath);

                    file->setName(directoryRelativePath);
                }
            }
        }
    }
}

//-----------------------------------------------------------------------------
// Function: ProjectExporter::exportObject()
//-----------------------------------------------------------------------------
bool ProjectExporter::exportObject(QDir const& destinationFolder, VLNV const& vlnv, FileList& handledFiles,
    InputSelection &selections)
{
    if (libraryAccess_->contains(vlnv) == false)
    {
        return false;
    }

    const QDir savedWorkingDir = QDir::current();

    QDir::setCurrent(destinationFolder.absolutePath());

    QDir vlnvTargetDirectory;
    QString directoryPath = vlnv.toString("/");
    if (!vlnvTargetDirectory.mkpath(directoryPath))
    {
//        emit errorMessage(tr("Could not create directory structure, aborting."));
        QDir::setCurrent(savedWorkingDir.absolutePath());
        return false;
    }

    vlnvTargetDirectory.setPath(directoryPath);

    QString documentPath = libraryAccess_->getPath(vlnv);
    QFileInfo documentFileInfo(documentPath);

    bool fileWasExported = copyFile(ProjectSelectionListItem::VLNVOJBECT, documentFileInfo, vlnv,
        vlnvTargetDirectory, handledFiles, selections);

    QDir::setCurrent(savedWorkingDir.absolutePath());
    return fileWasExported;
}

//-----------------------------------------------------------------------------
// Function: ProjectExporter::copyFile()
//-----------------------------------------------------------------------------
bool ProjectExporter::copyFile(ProjectSelectionListItem::ItemType itemType, QFileInfo const& source,
    VLNV const& containingVLNV, QDir& targetDirectory, FileList& handledFiles, InputSelection& selections)
{
    if (handledFiles.contains(source))
    {
        return false;
    }

    if (source.exists() == false)
    {
        QString message(tr("Could not find file: %1").arg(source.fileName()));
        if (itemType == ProjectSelectionListItem::FILE)
        {
            message += QStringLiteral(" in component ") + containingVLNV.toString();
        }

//        emit errorMessage(message);
        return false;
    }

    // Add file to handledFiles list to indicate that we don't need to check later in possible recursive calls.
    handledFiles.append(source);

    // save the current directory to be restored at the end of the function
    QDir savedCurrentDir = QDir::current();

    QString targetFileName = source.fileName();
    QDir::setCurrent(targetDirectory.absolutePath());
    if (QFile::exists(targetFileName))
    {
        if (!setActionForExistingFile(targetFileName, selections))
        {
            QDir::setCurrent(savedCurrentDir.absolutePath());
            return false;
        }
    }

    QFile sourceFile(source.filePath());

    if (!sourceFile.copy(targetFileName))
    {
//        emit errorMessage(tr("File %1 couldn't be copied").arg(source.fileName()));
    }

    // restore the current directory to the state it was before this function
    QDir::setCurrent(savedCurrentDir.absolutePath());
    return true;
}

//-----------------------------------------------------------------------------
// Function: ProjectExporter::setActionForExistingFile()
//-----------------------------------------------------------------------------
bool ProjectExporter::setActionForExistingFile(QString const& targetFileName, InputSelection& selections) const
{
    QMessageBox::StandardButton answer = QMessageBox::No;

    if (selections.noToAll)
    {
        answer = QMessageBox::No;
    }
    else if (selections.yesToAll)
    {
        answer = QMessageBox::Yes;
    }
    else
    {
        // If "yes to all" or "no to all" has not been clicked, ask user what to do.
        answer = QMessageBox::question(dialogParentWidget_, tr("Overwrite file?"),
            tr("The file %1 already exists, would you like to overwrite the file?").arg(targetFileName),
            QMessageBox::Yes | QMessageBox::No | QMessageBox::YesToAll | QMessageBox::NoToAll,
            QMessageBox::No);

        if (answer == QMessageBox::YesToAll)
        {
            selections.yesToAll = true;
        }
        else if (answer == QMessageBox::NoToAll)
        {
            selections.noToAll = true;
        }
    }

    if (answer == QMessageBox::Yes || answer == QMessageBox::YesToAll)
    {
        QFile fileToOverwrite(targetFileName);
        fileToOverwrite.remove();
    }
    else if (answer == QMessageBox::No || answer == QMessageBox::NoToAll)
    {
        return false;
    }

    return true;
}

//-----------------------------------------------------------------------------
// Function: ProjectExporter::createExportMessage()
//-----------------------------------------------------------------------------
QString ProjectExporter::createExportMessage(DocumentStatistics const& exportStatistics,
    QString const& destinationPath) const
{
    QString exportMessage = "Exported ";

    if (exportStatistics.documentCount > 0)
    {
        exportMessage += QString("%1 VLNV item(s)").arg(QString::number(exportStatistics.documentCount));

        if (exportStatistics.fileCount > 0)
        {
            exportMessage += QString(" and %1 file(s)").arg(QString::number(exportStatistics.fileCount));
        }
    }
    else if (exportStatistics.fileCount > 0)
    {
        exportMessage += QString("%1 file(s)").arg(QString::number(exportStatistics.fileCount));
    }
    else
    {
        exportMessage += "0 items";
    }

    exportMessage += QString(" to %1.").arg(destinationPath);

    return exportMessage;
}

}; // end of 'namespace AL_UI'
