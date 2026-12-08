#include <UI/BuildOptions.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Signal2/AwmSignal2.h>
/*
 *      Created on: 11.1.2024
 *      Author: P.H.G
 *      Filename: ProjectImporter.cpp
 *      Project: AWM
 *      Description :
 *          Imports the selected library items.
 */


#include <UI/Dialogs/ProjectImportDialog/ProjectImportDialog.h>

#include "ProjectItemSelectionFactory.h"

//#include "MessageMediator.h"

#include "ProjectImporter.h"
#include <UI/Common/AwmFileDialog.h>
#include <UI/ProjectZipDialogPath.h>
#include <AL_Theme/Widgets/Dialogs/MetroMessageDialog.h>
#include <AL_Theme/Widgets/Dialogs/MetroPasswordDialog.h>
#include <AL_Behavior/Factory.h>

namespace AL_UI
{

//-----------------------------------------------------------------------------
// Function: ProjectImporter::ProjectImporter()
//-----------------------------------------------------------------------------
ProjectImporter::ProjectImporter(AL_KactusAPI::LibraryInterface* libraryAccess,
    QWidget* dialogParentWidget, QObject* parent):
QObject(parent),
libraryAccess_(libraryAccess),
dialogParentWidget_(dialogParentWidget),
_UnpackWatcher(new QFutureWatcher<UnpackResult>(this)),
_UnpackInProgress(false)
{
    // Changed: 14.09.2026 — Concurrent tar+zip unpack; Busy hides in slotUnpackFinished.
    connect(_UnpackWatcher, &QFutureWatcher<UnpackResult>::finished,
        this, &ProjectImporter::slotUnpackFinished);
}

QString ProjectImporter::containsFileWithExtension(const QString& directoryPath, const QString& targetExtension)
{
    bool ret = false;
    QString path = "";

    // QDir를 사용하여 디렉토리 내의 파일 확인
    QDir directory(directoryPath);

    // 디렉토리가 존재하는지 확인
    if (directory.exists()) {
        // 디렉토리 내의 파일 목록 가져오기
        QStringList files = directory.entryList(QStringList() << "*." + targetExtension, QDir::Files);

        // 특정 확장자를 가진 파일이 있는지 확인
        if (!files.isEmpty()) {
            path = directoryPath + "/" + files.first();
            ret = true;
        }
    }

//    return ret;
    return path;
}

bool ProjectImporter::containsFilesWithExtension(const QString& directoryPath, const QString& targetExtension)
{
    QDirIterator it(directoryPath, QStringList() << "*." + targetExtension, QDir::Files | QDir::NoSymLinks, QDirIterator::Subdirectories);

    // 디렉토리 하부에서 특정 확장자를 가진 파일 찾기
    while (it.hasNext()) {
        it.next();
        return true; // 파일을 찾으면 바로 종료
    }

    return false; // 파일을 찾지 못함
}

bool ProjectImporter::removeRecursively(const QString& directoryPath)
{
    bool ret = false;

    // QDir를 사용하여 디렉토리 삭제
    QDir directory(directoryPath);

    if (directory.exists()) {
        // removeRecursively() 함수를 사용하여 디렉토리 삭제
        if (directory.removeRecursively()) {
            ret = true;
        }
    }

    return ret;
}

//-----------------------------------------------------------------------------
// Function: ProjectImporter::onImportItem()
// Changed: 14.09.2026 — ZIP files only; password unlock; Busy + Concurrent TarZip unpack.
// Changed: 15.09.2026 — Shared last path; peek JSON for projectFolderName; Metro Error on bad ZIP.
//-----------------------------------------------------------------------------
void ProjectImporter::onImportItem()
{
    if (IsBusy())
    {
        return;
    }

    QString const defaultDir =
        ProjectZipDialogPath::Load(ProjectZipDialogPath::FallbackDirectory());

    QFileDialog browseDialog(dialogParentWidget_, tr("Select a file for import"), defaultDir);
    browseDialog.setNameFilter("ZIP files (*.zip)");
    browseDialog.setFileMode(QFileDialog::ExistingFile);
    // Changed: 13.09.2026 — Windows native file dialog; Linux Qt dialog with nav icons.
    AL_UI::AwmFileDialog::ApplyPlatformPolicy(browseDialog);

    int exec = browseDialog.exec();
    if (exec != QDialog::Accepted)
    {
        emit signalImportFinished(false);
        return;
    }
    QStringList selectedFiles = browseDialog.selectedFiles();
    if (selectedFiles.isEmpty())
    {
        emit signalImportFinished(false);
        return;
    }

    QString const sourcePath = selectedFiles.first();
    if (sourcePath.isEmpty() || !QFile::exists(sourcePath))
    {
        MetroMessageDialog::ShowError(
            dialogParentWidget_,
            QStringLiteral("Import Project"),
            QStringLiteral("ZIP file not found: %1").arg(sourcePath));
        emit signalImportFinished(false);
        return;
    }
    ProjectZipDialogPath::Save(sourcePath);

    QSharedPointer<AL_Interface::BehaviorArchive_TarZip> const archive =
        AL_Behavior::Archive::Factory::TarZip();
    if (archive.isNull())
    {
        MetroMessageDialog::ShowError(
            dialogParentWidget_,
            QStringLiteral("Import Project"),
            QStringLiteral("Archive Behavior is not ready."));
        emit signalImportFinished(false);
        return;
    }

    QString zipPassword;
    if (archive->ArchiveIsEncrypted(sourcePath))
    {
        if (!MetroPasswordDialog::ExecUnlock(
                dialogParentWidget_,
                QStringLiteral("Import Project"),
                &zipPassword))
        {
            emit signalImportFinished(false);
            return;
        }
    }

    QJsonObject spec;
    QString errorMessage;
    if (!archive->ReadSpecJson(
            sourcePath,
            zipPassword,
            AL_Interface::BehaviorArchive_TarZip::KindProject(),
            spec,
            errorMessage))
    {
        MetroMessageDialog::ShowError(
            dialogParentWidget_,
            QStringLiteral("Import Project"),
            errorMessage.isEmpty()
                ? QStringLiteral("Invalid archive: specification JSON is missing.")
                : errorMessage);
        emit signalImportFinished(false);
        return;
    }

    QString projectFolderName = spec.value(QStringLiteral("projectFolderName")).toString();
    if (projectFolderName.isEmpty())
    {
        projectFolderName = QFileInfo(sourcePath).completeBaseName();
    }

    QString const destinationPath = AwmProperties::Inst()->getDir_AMagic_project();
    QString const validPath = QDir(destinationPath).filePath(projectFolderName);

    if (QDir(validPath).exists())
    {
        // Changed: 14.09.2026 — Metro ShowYesNo, not QMessageBox.
        if (MetroMessageDialog::ShowYesNo(
            dialogParentWidget_,
            QStringLiteral("There is a project at that path. Are you sure you want to proceed with this?"),
            QString()) == EMessageDialogResult::Negative) {
            emit signalImportFinished(false);
            return;
        }
    }

    StartUnpack(destinationPath, sourcePath, projectFolderName, zipPassword);
}

//-----------------------------------------------------------------------------
// Function: ProjectImporter::onImportProject()
//-----------------------------------------------------------------------------
void ProjectImporter::onImportProject()
{
    onImportItem();
//    QMessageBox::information(nullptr, "information", "Project import test..");
}

//-----------------------------------------------------------------------------
// Function: ProjectImporter::importSelectedObjects()
//-----------------------------------------------------------------------------
//ProjectImporter::DocumentStatistics ProjectImporter::importSelectedObjects(
//    QVector<ImportSelectionListItem*> const& importedItems, QString const& destinationPath, const QString& sourcePath)
//{
//    //    FileList handledFiles;
//    QDir destinationFolder(destinationPath);

//    //    InputSelection userSelections;
//    DocumentStatistics importStatistics;

//    bool importSuccess = false;

//    for (int i = 0; i < importedItems.count(); i++)
//    {
//        ImportSelectionListItem const* importedItem = importedItems.at(i);
//        importSuccess = false;

//        directoryPath = libraryAccess_->getDirectoryPath(importedItem->getVLNV());
//        QString absolutePath = libraryAccess_->getPath(importedItem->getVLNV());

//        if (importedItem->getType() == ImportSelectionListItem::VLNVOJBECT)
//        {
//            QSharedPointer<AL_IPXACTModels::Document> vlnvDocument = libraryAccess_->getModel(importedItem->getVLNV());
//            QSharedPointer<AL_IPXACTModels::Component> component = vlnvDocument.dynamicCast<AL_IPXACTModels::Component>();

//            if (component)
//            {
//                QVector<ImportSelectionListItem const*> importedComponentFiles =
//                    getImportedFilesForComponent(i, importedItems);

//                importSuccess = importComponent(component, importedComponentFiles, destinationFolder, handledFiles,
//                    userSelections, importStatistics);
//            }
//            else
//            {
//                importSuccess =
//                    importObject(destinationFolder, importedItem->getVLNV(), handledFiles, userSelections);
//            }

//            if (importSuccess)
//            {
//                importStatistics.documentCount++;
//            }
//        }
//    }

//    return importStatistics;
//}



//-----------------------------------------------------------------------------
// Function: ProjectImporter::onImportProject()
//-----------------------------------------------------------------------------
void ProjectImporter::requestImportProject(QString const& fileDest, QString const& filePath, QString const& filename)
{
    importSelectedObjects(fileDest, filePath, filename);
}



//-----------------------------------------------------------------------------
// Function: ProjectImporter::importSelectedObjects()
// Changed: 14.09.2026 — Unpack ZIP via TarZip (plain password, blocking) for requestImportProject.
//-----------------------------------------------------------------------------
ProjectImporter::DocumentStatistics ProjectImporter::importSelectedObjects(QString const& destinationPath, const QString& sourceFile, const QString& filename)
{
    DocumentStatistics importStatistics;
    QSharedPointer<AL_Interface::BehaviorArchive_TarZip> const archive =
        AL_Behavior::Archive::Factory::TarZip();
    QJsonObject spec;
    QString errorMessage;
    QString const emptyPassword;
    if (archive.isNull()
        || !archive->UnpackToDirectory(
            sourceFile,
            destinationPath,
            emptyPassword,
            AL_Interface::BehaviorArchive_TarZip::KindProject(),
            spec,
            errorMessage))
    {
        qDebug() << "Project import failed:" << errorMessage;
        importStatistics.documentCount = 0;
        return importStatistics;
    }

#if (AWM_OS!=AWM_OS_WIN)
    QString const projectFolder = spec.value(QStringLiteral("projectFolderName")).toString().isEmpty()
        ? filename
        : spec.value(QStringLiteral("projectFolderName")).toString();
    QProcess chmodProcess;
    chmodProcess.start(
        QStringLiteral("chmod"),
        QStringList() << QStringLiteral("-R") << QStringLiteral("777")
            << (destinationPath + QLatin1Char('/') + projectFolder));
    chmodProcess.waitForFinished(-1);
#endif

    importStatistics.documentCount++;
    return importStatistics;
}

//-----
// Function: ProjectImporter::StartUnpack()
// Date: 14.09.2026
// Busy dialog, Concurrent UnpackToDirectory (Project kind).
// Changed: 15.09.2026 — Password already collected in onImportItem (peek + unlock once).
//-----
void ProjectImporter::StartUnpack(
    QString const& destinationPath,
    QString const& zipPath,
    QString const& projectFolderName,
    QString const& zipPassword)
{
    if (IsBusy())
    {
        return;
    }

    _UnpackInProgress = true;

    emit AwmSignal2::GetInst()->signalWindowBusyDialogShow(
        QStringLiteral("Import Project"),
        QStringLiteral("Extracting ZIP archive..."));

    emit AwmSignal::GetInst()->signalLogWork(
        EWorkType::App,
        ELogType::Info,
        QStringLiteral("Import Project start: %1").arg(zipPath));

    QFuture<UnpackResult> future = QtConcurrent::run(
        [destinationPath, zipPath, projectFolderName, zipPassword]() {
            UnpackResult result;
            result.zipPath = zipPath;
            result.destinationPath = destinationPath;
            QSharedPointer<AL_Interface::BehaviorArchive_TarZip> const archive =
                AL_Behavior::Archive::Factory::TarZip();
            if (archive.isNull())
            {
                result.errorMessage = QStringLiteral("Archive Behavior is not ready.");
                return result;
            }
            QJsonObject spec;
            if (!archive->UnpackToDirectory(
                    zipPath,
                    destinationPath,
                    zipPassword,
                    AL_Interface::BehaviorArchive_TarZip::KindProject(),
                    spec,
                    result.errorMessage))
            {
                return result;
            }
            result.projectFolderName = spec.value(QStringLiteral("projectFolderName")).toString();
            if (result.projectFolderName.isEmpty())
            {
                result.projectFolderName = projectFolderName;
            }

#if (AWM_OS!=AWM_OS_WIN)
            QProcess chmodProcess;
            chmodProcess.start(
                QStringLiteral("chmod"),
                QStringList() << QStringLiteral("-R") << QStringLiteral("777")
                    << (destinationPath + QLatin1Char('/') + result.projectFolderName));
            chmodProcess.waitForFinished(-1);
#endif
            result.success = true;
            return result;
        });
    _UnpackWatcher->setFuture(future);
}

//-----
// Function: ProjectImporter::slotUnpackFinished()
// Date: 14.09.2026
// Hide Busy; on success emit path for Window Close-then-Open; Metro Error on failure.
// Changed: 15.09.2026 — Metro ShowError; do not setDir/reload here (Window opens project).
//-----
void ProjectImporter::slotUnpackFinished()
{
    UnpackResult const result = _UnpackWatcher->result();
    _UnpackInProgress = false;
    emit AwmSignal2::GetInst()->signalWindowBusyDialogHide();

    if (!result.success)
    {
        MetroMessageDialog::ShowError(
            dialogParentWidget_,
            QStringLiteral("Import Project"),
            result.errorMessage.isEmpty()
                ? QStringLiteral("Project import failed.")
                : result.errorMessage);
        emit signalImportFinished(false);
        return;
    }

    QString const projectPath =
        result.destinationPath + QLatin1Char('/') + result.projectFolderName;

    // Changed: 15.09.2026 — MetroMessageDialog::ShowInfo instead of QMessageBox::information.
    MetroMessageDialog::ShowInfo(nullptr, QStringLiteral("information"),
        QStringLiteral("Project import is complete."));
    emit AwmSignal::GetInst()->signalLogApp(QStringLiteral("import %1").arg(result.zipPath));
    emit AwmSignal::GetInst()->signalLogNotice(
        QStringLiteral("[ INFO ] | Import | Project imported."));
    emit signalImportReadyToOpen(projectPath);
    emit signalImportFinished(true);
}

//-----------------------------------------------------------------------------
// Function: ProjectImporter::getImportedFilesForComponent()
//-----------------------------------------------------------------------------
QVector<ImportSelectionListItem const*> ProjectImporter::getImportedFilesForComponent(int const& componentIndex,
    QVector<ImportSelectionListItem *> const& importedItems) const
{
    QVector<ImportSelectionListItem const*> importedFiles;

    for (int i = componentIndex + 1; i < importedItems.count(); ++i)
    {
        ImportSelectionListItem const* importedItem = importedItems.at(i);
        if (importedItem->getType() == ImportSelectionListItem::FILE)
        {
            importedFiles.append(importedItem);
        }
        else if (importedItem->getType() == ImportSelectionListItem::VLNVOJBECT)
        {
            QSharedPointer<const AL_IPXACTModels::Document> vlnvDocument =
                libraryAccess_->getModelReadOnly(importedItem->getVLNV());
            if (!vlnvDocument.dynamicCast<const AL_IPXACTModels::Component>().isNull())
            {
                break;
            }
        }
    }

    return importedFiles;
}

//-----------------------------------------------------------------------------
// Function: ProjectImporter::importComponent()
//-----------------------------------------------------------------------------
bool ProjectImporter::importComponent(QSharedPointer<AL_IPXACTModels::Component> component,
    QVector<ImportSelectionListItem const *> importedComponentFiles, QDir const& destinationFolder,
    FileList& handledFiles, InputSelection & selections, DocumentStatistics& importStatistics)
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
    for (auto file : importedComponentFiles)
    {
        if (copyFile(ImportSelectionListItem::FILE, QFileInfo(file->getPath()), component->getVlnv(),
            vlnvTargetDirectory, handledFiles, selections))
        {
            importStatistics.fileCount++;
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
        // Bypass library since imported items are not stored in library.

        if (DocumentFileAccess::writeDocument(cloneComponent, cloneFileName) == false)
        {
//            emit errorMessage(QObject::tr("Could not open file %1 for writing.").arg(cloneFileName));
        }
    }

    QDir::setCurrent(savedWorkingDir.absolutePath());
    return createCloneComponent;
}

//-----------------------------------------------------------------------------
// Function: ProjectImporter::changeFilePath()
//-----------------------------------------------------------------------------
void ProjectImporter::changeFilePath(QSharedPointer<AL_IPXACTModels::File> file, QSharedPointer<AL_IPXACTModels::FileSet> containingFileSet,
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
// Function: ProjectImporter::importObject()
//-----------------------------------------------------------------------------
bool ProjectImporter::importObject(QDir const& destinationFolder, VLNV const& vlnv, FileList& handledFiles,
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

    bool fileWasImported = copyFile(ImportSelectionListItem::VLNVOJBECT, documentFileInfo, vlnv,
        vlnvTargetDirectory, handledFiles, selections);

    QDir::setCurrent(savedWorkingDir.absolutePath());
    return fileWasImported;
}

//-----------------------------------------------------------------------------
// Function: ProjectImporter::copyFile()
//-----------------------------------------------------------------------------
bool ProjectImporter::copyFile(ImportSelectionListItem::ItemType itemType, QFileInfo const& source,
    VLNV const& containingVLNV, QDir& targetDirectory, FileList& handledFiles, InputSelection& selections)
{
    if (handledFiles.contains(source))
    {
        return false;
    }

    if (source.exists() == false)
    {
        QString message(tr("Could not find file: %1").arg(source.fileName()));
        if (itemType == ImportSelectionListItem::FILE)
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
// Function: ProjectImporter::setActionForExistingFile()
//-----------------------------------------------------------------------------
bool ProjectImporter::setActionForExistingFile(QString const& targetFileName, InputSelection& selections) const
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
// Function: ProjectImporter::createImportMessage()
//-----------------------------------------------------------------------------
QString ProjectImporter::createImportMessage(DocumentStatistics const& importStatistics,
    QString const& destinationPath) const
{
    QString importMessage = "Imported ";

    if (importStatistics.documentCount > 0)
    {
        importMessage += QString("%1 VLNV item(s)").arg(QString::number(importStatistics.documentCount));

        if (importStatistics.fileCount > 0)
        {
            importMessage += QString(" and %1 file(s)").arg(QString::number(importStatistics.fileCount));
        }
    }
    else if (importStatistics.fileCount > 0)
    {
        importMessage += QString("%1 file(s)").arg(QString::number(importStatistics.fileCount));
    }
    else
    {
        importMessage += "0 items";
    }

    importMessage += QString(" to %1.").arg(destinationPath);

    return importMessage;
}

}; // end of 'namespace AL_UI'
