#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/IPXact/CopyGLibToGLib.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/AwmSignal.h>

namespace AL_Behavior
{
    namespace IPXact
    {
        namespace
        {
            void ReportProgress(
                std::function<void(int done, int total, QString const& status)> const& progress,
                int done,
                int total,
                QString const& status)
            {
                if (progress)
                {
                    progress(done, total, status);
                }
            }

            void CopyDependentFiles(QString const& srcPath, QString const& destPath, QStringList const& depFiles)
            {
                for (QString const& file : depFiles)
                {
                    QString const srcfile = srcPath + QLatin1Char('/') + file;
                    QFileInfo fileInfo(srcfile);
                    if (!fileInfo.exists())
                    {
                        emit AwmSignal::GetInst()->signalLogWork(
                            EWorkType::Design_GlobalLibaray, ELogType::Error, "File does not exist: " + srcfile);
                        continue;
                    }
                    if (!fileInfo.isFile())
                    {
                        emit AwmSignal::GetInst()->signalLogWork(
                            EWorkType::Design_GlobalLibaray, ELogType::Error, "Path is not a file: " + srcfile);
                        continue;
                    }
                    QString const destFile = destPath + QLatin1Char('/') + file;
                    if (QFile::exists(destFile))
                    {
                        QFile::remove(destFile);
                    }
                    QFileInfo destFileInfo(destFile);
                    QDir destDir = destFileInfo.absoluteDir();
                    if (!destDir.exists())
                    {
                        if (destDir.mkpath(QStringLiteral(".")))
                        {
                            emit AwmSignal::GetInst()->signalLogWork(
                                EWorkType::Design_GlobalLibaray,
                                ELogType::Info,
                                "Created directory: " + destDir.absolutePath());
                        }
                        else
                        {
                            emit AwmSignal::GetInst()->signalLogWork(
                                EWorkType::Design_GlobalLibaray,
                                ELogType::Error,
                                "Failed to create directory: " + destDir.absolutePath());
                            continue;
                        }
                    }
                    if (QFile::copy(srcfile, destFile))
                    {
                        emit AwmSignal::GetInst()->signalLogWork(
                            EWorkType::Design_GlobalLibaray,
                            ELogType::Info,
                            "Copied: " + srcfile + " -> " + destFile);
                    }
                    else
                    {
                        emit AwmSignal::GetInst()->signalLogWork(
                            EWorkType::Design_GlobalLibaray,
                            ELogType::Error,
                            "Failed to copy: " + srcfile + " -> " + destFile);
                    }
                }
            }

            bool CopyVlnvWithinGlobalLibrary(
                QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> globalHandler,
                VLNV const& srcVlnv,
                VLNV const& destVlnv,
                QString const& destPathOverride = QString(),
                VLNV const& destBusType = VLNV())
            {
                if (globalHandler->contains(destVlnv))
                {
                    return false;
                }

                QString const destPath = destPathOverride.isEmpty()
                    ? AwmProperties::Inst()->getDir_GlobalLibrary_Default_vlnv(destVlnv)
                    : destPathOverride;
                QString const srcPath = QFileInfo(globalHandler->getPath(srcVlnv)).absolutePath();

                QSharedPointer<AL_IPXACTModels::Document const> srcDocument =
                    globalHandler->getModelReadOnly(srcVlnv);
                if (srcDocument.isNull())
                {
                    emit AwmSignal::GetInst()->signalLogWork(
                        EWorkType::Design_GlobalLibaray,
                        ELogType::Error,
                        "Cannot read source document: " + srcVlnv.toDisplayString());
                    return false;
                }

                QStringList const depFiles = srcDocument->AL_GetDependentFiles();
                QSharedPointer<AL_IPXACTModels::Document> destDocument = srcDocument->clone();
                destDocument->setVlnv(destVlnv);

                QSharedPointer<AL_IPXACTModels::AbstractionDefinition> destAbsDef =
                    destDocument.dynamicCast<AL_IPXACTModels::AbstractionDefinition>();
                if (!destAbsDef.isNull() && destBusType.isValid())
                {
                    destAbsDef->setBusType(destBusType);
                }

                // Changed: 13.09.2026 — Disk-only write; skip writeModelToFile so the
                // worker never resets the GUI hierarchy model. GUI registers folders later.
                if (!QDir(destPath).exists() && !QDir().mkpath(destPath))
                {
                    emit AwmSignal::GetInst()->signalLogWork(
                        EWorkType::Design_GlobalLibaray,
                        ELogType::Error,
                        "Failed to create directory: " + destPath);
                    return false;
                }

                QString const destFilePath = destPath + QLatin1Char('/') + destVlnv.getName()
                    + QLatin1Char('.') + destVlnv.getVersion() + QStringLiteral(".xml");

                emit AwmSignal::GetInst()->signalLogWork(
                    EWorkType::Design_GlobalLibaray,
                    ELogType::Info,
                    "Write document: " + destVlnv.toDisplayString());

                if (!DocumentFileAccess::writeDocument(destDocument, destFilePath))
                {
                    emit AwmSignal::GetInst()->signalLogWork(
                        EWorkType::Design_GlobalLibaray,
                        ELogType::Error,
                        "Failed to write model: " + destVlnv.toDisplayString());
                    return false;
                }

                emit AwmSignal::GetInst()->signalLogWork(
                    EWorkType::Design_GlobalLibaray, ELogType::Info, "Write fileset");
                CopyDependentFiles(srcPath, destPath, depFiles);
                return true;
            }

            int CountAbstractionDefinitionsForBus(
                QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> globalHandler,
                VLNV const& busVlnv)
            {
                QList<VLNV> children;
                globalHandler->getChildren(children, busVlnv);
                int count = 0;
                for (VLNV const& childVlnv : children)
                {
                    if (childVlnv.getType() == VLNV::ABSTRACTIONDEFINITION)
                    {
                        ++count;
                    }
                }
                return count;
            }

            bool CopyBusAbstractionDefinitionsWithinGlobal(
                QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> globalHandler,
                VLNV const& busVlnv,
                VLNV const& destBusVlnv,
                QString const& busDestPath,
                std::function<void(int done, int total, QString const& status)> const& progress,
                int& done,
                int total)
            {
                QList<VLNV> children;
                globalHandler->getChildren(children, busVlnv);

                for (VLNV const& childVlnv : children)
                {
                    if (childVlnv.getType() != VLNV::ABSTRACTIONDEFINITION)
                    {
                        continue;
                    }

                    VLNV destAbsVlnv(
                        VLNV::ABSTRACTIONDEFINITION,
                        destBusVlnv.getVendor(),
                        destBusVlnv.getLibrary(),
                        childVlnv.getName(),
                        destBusVlnv.getVersion());

                    if (globalHandler->contains(destAbsVlnv))
                    {
                        emit AwmSignal::GetInst()->signalLogWork(
                            EWorkType::Design_GlobalLibaray,
                            ELogType::Warning,
                            "Abstraction definition already in Global Library: "
                                + destAbsVlnv.toDisplayString());
                        ReportProgress(
                            progress,
                            ++done,
                            total,
                            QStringLiteral("Skip absDef: %1").arg(destAbsVlnv.toDisplayString()));
                        continue;
                    }

                    emit AwmSignal::GetInst()->signalLogWork(
                        EWorkType::Design_GlobalLibaray,
                        ELogType::Info,
                        "Copy abstraction definition: " + childVlnv.toDisplayString()
                            + " -> " + destAbsVlnv.toDisplayString());

                    if (!CopyVlnvWithinGlobalLibrary(
                            globalHandler,
                            childVlnv,
                            destAbsVlnv,
                            busDestPath,
                            destBusVlnv))
                    {
                        return false;
                    }

                    ReportProgress(
                        progress,
                        ++done,
                        total,
                        QStringLiteral("Copied absDef: %1").arg(destAbsVlnv.toDisplayString()));
                }
                return true;
            }

        }

        //-----
        // Function: CopyGLibToGLib::CopyGLibToGLib()
        // Date: 13.09.2026
        // Store Global Library handler for copy actions.
        //-----
        CopyGLibToGLib::CopyGLibToGLib(
            QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> globalHandler)
            : _GlobalHandler(globalHandler)
        {
        }

        //-----
        // Function: CopyGLibToGLib::CopyComponentToGlobalLibrary()
        // Date: 13.09.2026
        // Changed: 13.09.2026 — Copy dest Component XML + fileset only; do not copy related buses.
        //-----
        AL_Interface::CopyGLibToGLibResult CopyGLibToGLib::CopyComponentToGlobalLibrary(
            VLNV const& srcVlnv,
            VLNV const& destVlnv,
            std::function<void(int done, int total, QString const& status)> progress)
        {
            AL_Interface::CopyGLibToGLibResult result;

            if (!_GlobalHandler)
            {
                result.errorMessage = QStringLiteral("Library handler is not available.");
                return result;
            }
            if (srcVlnv.getType() != VLNV::COMPONENT)
            {
                result.errorMessage = QStringLiteral("Source VLNV is not a Component.");
                return result;
            }
            if (!_GlobalHandler->contains(srcVlnv))
            {
                result.errorMessage =
                    QStringLiteral("Cannot find VLNV in global library: %1").arg(srcVlnv.toDisplayString());
                return result;
            }
            if (_GlobalHandler->contains(destVlnv))
            {
                result.errorMessage =
                    QStringLiteral("VLNV already exists in global library: %1")
                        .arg(destVlnv.toDisplayString());
                return result;
            }

            int const total = 1;
            int done = 0;
            ReportProgress(progress, done, total, QStringLiteral("Preparing copy..."));

            emit AwmSignal::GetInst()->signalLogWork(
                EWorkType::Design_GlobalLibaray,
                ELogType::Info,
                "Copy component: " + srcVlnv.toDisplayString() + " -> " + destVlnv.toDisplayString());

            if (!CopyVlnvWithinGlobalLibrary(_GlobalHandler, srcVlnv, destVlnv))
            {
                result.errorMessage =
                    QStringLiteral("Failed to copy component: %1").arg(destVlnv.toDisplayString());
                return result;
            }

            ReportProgress(
                progress,
                ++done,
                total,
                QStringLiteral("Copied component: %1").arg(destVlnv.toDisplayString()));

            result.importedFolders.append(destVlnv);
            result.success = true;
            return result;
        }

        //-----
        // Function: CopyGLibToGLib::CopyBusToGlobalLibrary()
        // Date: 13.09.2026
        // Copy Bus + AbsDefs (AbsDef VLNV remapped to dest Bus identity).
        // Changed: 13.09.2026 — Collect dest Bus folder for GUI RegisterImportedVlnvFolder.
        //-----
        AL_Interface::CopyGLibToGLibResult CopyGLibToGLib::CopyBusToGlobalLibrary(
            VLNV const& srcVlnv,
            VLNV const& destVlnv,
            std::function<void(int done, int total, QString const& status)> progress)
        {
            AL_Interface::CopyGLibToGLibResult result;

            if (!_GlobalHandler)
            {
                result.errorMessage = QStringLiteral("Library handler is not available.");
                return result;
            }
            if (srcVlnv.getType() != VLNV::BUSDEFINITION)
            {
                result.errorMessage = QStringLiteral("Source VLNV is not a Bus definition.");
                return result;
            }
            if (!_GlobalHandler->contains(srcVlnv))
            {
                result.errorMessage =
                    QStringLiteral("Cannot find VLNV in global library: %1").arg(srcVlnv.toDisplayString());
                return result;
            }
            if (_GlobalHandler->contains(destVlnv))
            {
                result.errorMessage =
                    QStringLiteral("VLNV already exists in global library: %1")
                        .arg(destVlnv.toDisplayString());
                return result;
            }

            int const absDefCount = CountAbstractionDefinitionsForBus(_GlobalHandler, srcVlnv);
            if (absDefCount < 1)
            {
                result.errorMessage = QStringLiteral(
                    "Cannot copy bus definition without at least one abstraction definition: %1")
                                         .arg(srcVlnv.toDisplayString());
                return result;
            }

            int const total = 1 + absDefCount;
            int done = 0;
            ReportProgress(progress, done, total, QStringLiteral("Preparing copy..."));

            QString const destPath =
                AwmProperties::Inst()->getDir_GlobalLibrary_Default_vlnv(destVlnv);

            if (!CopyVlnvWithinGlobalLibrary(_GlobalHandler, srcVlnv, destVlnv))
            {
                result.errorMessage =
                    QStringLiteral("Failed to copy bus: %1").arg(destVlnv.toDisplayString());
                return result;
            }
            ReportProgress(
                progress,
                ++done,
                total,
                QStringLiteral("Copied bus: %1").arg(destVlnv.toDisplayString()));

            if (!CopyBusAbstractionDefinitionsWithinGlobal(
                    _GlobalHandler,
                    srcVlnv,
                    destVlnv,
                    destPath,
                    progress,
                    done,
                    total))
            {
                result.errorMessage =
                    QStringLiteral("Failed to copy abstraction definitions for bus: %1")
                        .arg(destVlnv.toDisplayString());
                return result;
            }

            result.importedFolders.append(destVlnv);
            result.success = true;
            return result;
        }
    }
}
