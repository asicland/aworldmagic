#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/IPXact/CopyGLibToPrjLib.h>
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
                            EWorkType::Design_ProjectLibaray, ELogType::Error, "File does not exist: " + srcfile);
                        continue;
                    }
                    if (!fileInfo.isFile())
                    {
                        emit AwmSignal::GetInst()->signalLogWork(
                            EWorkType::Design_ProjectLibaray, ELogType::Error, "Path is not a file: " + srcfile);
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
                                EWorkType::Design_ProjectLibaray,
                                ELogType::Info,
                                "Created directory: " + destDir.absolutePath());
                        }
                        else
                        {
                            emit AwmSignal::GetInst()->signalLogWork(
                                EWorkType::Design_ProjectLibaray,
                                ELogType::Error,
                                "Failed to create directory: " + destDir.absolutePath());
                            continue;
                        }
                    }
                    if (QFile::copy(srcfile, destFile))
                    {
                        emit AwmSignal::GetInst()->signalLogWork(
                            EWorkType::Design_ProjectLibaray,
                            ELogType::Info,
                            "Copied: " + srcfile + " -> " + destFile);
                    }
                    else
                    {
                        emit AwmSignal::GetInst()->signalLogWork(
                            EWorkType::Design_ProjectLibaray,
                            ELogType::Error,
                            "Failed to copy: " + srcfile + " -> " + destFile);
                    }
                }
            }

            //-----
            // Function: EnsureDependentDirectories()
            // Date: 14.09.2026
            // mkdir FileSet dependency dirs under dest (empty dirs; no recursive copy).
            //-----
            void EnsureDependentDirectories(QString const& destPath, QStringList const& depDirs)
            {
                QDir destRoot(destPath);
                for (QString dirRel : depDirs)
                {
                    if (dirRel.startsWith(QStringLiteral("${")) && dirRel.contains(QStringLiteral("}/")))
                    {
                        int const pos = dirRel.indexOf(QStringLiteral("}/"));
                        dirRel = (pos >= 0) ? dirRel.mid(pos + 2) : dirRel;
                    }
                    if (dirRel.isEmpty())
                    {
                        continue;
                    }
                    if (QFileInfo(dirRel).isAbsolute())
                    {
                        continue;
                    }
                    if (destRoot.exists(dirRel))
                    {
                        continue;
                    }
                    if (destRoot.mkpath(dirRel))
                    {
                        emit AwmSignal::GetInst()->signalLogWork(
                            EWorkType::Design_ProjectLibaray,
                            ELogType::Info,
                            QStringLiteral("Created directory: ")
                                + destRoot.absoluteFilePath(dirRel));
                    }
                    else
                    {
                        emit AwmSignal::GetInst()->signalLogWork(
                            EWorkType::Design_ProjectLibaray,
                            ELogType::Error,
                            QStringLiteral("Failed to create directory: ")
                                + destRoot.absoluteFilePath(dirRel));
                    }
                }
            }

            bool CopyVlnvFromGlobalLibrary(
                QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> globalHandler,
                QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectHandler,
                VLNV const& srcVlnv,
                VLNV const& destVlnv,
                QString const& destPathOverride = QString(),
                QString const& destFileNameOverride = QString(),
                VLNV const& destBusType = VLNV())
            {
                if (projectHandler->contains(destVlnv))
                {
                    return false;
                }

                QString const destPath = destPathOverride.isEmpty()
                    ? AwmProperties::Inst()->Project_Default_awm()->library_vlnv(destVlnv)
                    : destPathOverride;
                QString const srcPath = QFileInfo(globalHandler->getPath(srcVlnv)).absolutePath();

                QSharedPointer<AL_IPXACTModels::Document const> srcDocument =
                    globalHandler->getModelReadOnly(srcVlnv);
                if (srcDocument.isNull())
                {
                    emit AwmSignal::GetInst()->signalLogWork(
                        EWorkType::Design_ProjectLibaray,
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

                // Changed: 14.09.2026 — Create FileSet dependency dirs before write so
                // Project Library integrity finds ./rtl/shared and similar include paths.
                QStringList const depDirs = srcDocument->getDependentDirs();
                if (!depDirs.isEmpty())
                {
                    emit AwmSignal::GetInst()->signalLogWork(
                        EWorkType::Design_ProjectLibaray,
                        ELogType::Info,
                        QStringLiteral("Create dependent directories"));
                    EnsureDependentDirectories(destPath, depDirs);
                }

                emit AwmSignal::GetInst()->signalLogWork(
                    EWorkType::Design_ProjectLibaray,
                    ELogType::Info,
                    "Write model to file: " + destVlnv.toDisplayString());

                bool written = false;
                if (destFileNameOverride.isEmpty())
                {
                    written = projectHandler->writeModelToFile(destPath, destDocument);
                }
                else
                {
                    written = projectHandler->writeModelToFile(destPath, destFileNameOverride, destDocument);
                }

                if (!written)
                {
                    emit AwmSignal::GetInst()->signalLogWork(
                        EWorkType::Design_ProjectLibaray,
                        ELogType::Error,
                        "Failed to write model: " + destVlnv.toDisplayString());
                    return false;
                }

                emit AwmSignal::GetInst()->signalLogWork(
                    EWorkType::Design_ProjectLibaray, ELogType::Info, "Write fileset");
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

            bool CopyBusAbstractionDefinitionsFromGlobal(
                QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> globalHandler,
                QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectHandler,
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

                    if (projectHandler->contains(destAbsVlnv))
                    {
                        emit AwmSignal::GetInst()->signalLogWork(
                            EWorkType::Design_ProjectLibaray,
                            ELogType::Info,
                            "Abstraction definition already in project library: "
                                + destAbsVlnv.toDisplayString());
                        ReportProgress(
                            progress,
                            ++done,
                            total,
                            QStringLiteral("Skip absDef: %1").arg(destAbsVlnv.toDisplayString()));
                        continue;
                    }

                    QString const absSrcFile = globalHandler->getPath(childVlnv);
                    QString const destFileName = QFileInfo(absSrcFile).fileName();

                    emit AwmSignal::GetInst()->signalLogWork(
                        EWorkType::Design_ProjectLibaray,
                        ELogType::Info,
                        "Copy abstraction definition: " + childVlnv.toDisplayString()
                            + " -> " + destAbsVlnv.toDisplayString());

                    if (!CopyVlnvFromGlobalLibrary(
                            globalHandler,
                            projectHandler,
                            childVlnv,
                            destAbsVlnv,
                            busDestPath,
                            destFileName,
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

            QList<VLNV> CollectInternalBusDefinitions(
                QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> globalHandler,
                VLNV const& componentVlnv)
            {
                QList<VLNV> buses;
                QSharedPointer<AL_IPXACTModels::Document const> doc =
                    globalHandler->getModelReadOnly(componentVlnv);
                QSharedPointer<AL_IPXACTModels::Component const> component =
                    doc.dynamicCast<AL_IPXACTModels::Component const>();
                if (component.isNull() || component->getBusInterfaces().isNull())
                {
                    return buses;
                }

                for (QSharedPointer<AL_IPXACTModels::BusInterface> const& busIf :
                    *component->getBusInterfaces())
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
                    if (!buses.contains(busType))
                    {
                        buses.append(busType);
                    }
                }
                return buses;
            }

            //-----
            // Function: ExpandBusesWithExtendsParents()
            // Date: 14.09.2026
            // Walk BusDefinition::getExtends() so CLOCK/RESETn on AXI4 reach Prj-Lib
            // when copying ACP. Parents first; skip cycles; fail if missing in G-Lib.
            //-----
            bool ExpandBusesWithExtendsParents(
                QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> globalHandler,
                QList<VLNV> const& usedBuses,
                QList<VLNV>& orderedBuses,
                QString& errorMessage)
            {
                orderedBuses.clear();
                QList<VLNV> visiting;

                std::function<bool(VLNV const&)> visit = [&](VLNV const& busVlnv) -> bool {
                    if (orderedBuses.contains(busVlnv))
                    {
                        return true;
                    }
                    if (visiting.contains(busVlnv))
                    {
                        return true;
                    }
                    if (!globalHandler->contains(busVlnv))
                    {
                        errorMessage =
                            QStringLiteral("Internal bus not found in Global Library: %1")
                                .arg(busVlnv.toDisplayString());
                        return false;
                    }

                    visiting.append(busVlnv);

                    QSharedPointer<AL_IPXACTModels::Document const> doc =
                        globalHandler->getModelReadOnly(busVlnv);
                    QSharedPointer<AL_IPXACTModels::BusDefinition const> busDef =
                        doc.dynamicCast<AL_IPXACTModels::BusDefinition const>();
                    if (busDef.isNull())
                    {
                        errorMessage =
                            QStringLiteral("VLNV is not a Bus definition: %1")
                                .arg(busVlnv.toDisplayString());
                        visiting.removeAll(busVlnv);
                        return false;
                    }

                    VLNV parentVlnv = busDef->getExtends();
                    if (parentVlnv.isValid() && parentVlnv != busVlnv)
                    {
                        if (parentVlnv.getType() == VLNV::INVALID)
                        {
                            parentVlnv.setType(VLNV::BUSDEFINITION);
                        }
                        if (parentVlnv.getType() == VLNV::BUSDEFINITION)
                        {
                            if (!visit(parentVlnv))
                            {
                                visiting.removeAll(busVlnv);
                                return false;
                            }
                        }
                    }

                    visiting.removeAll(busVlnv);
                    if (!orderedBuses.contains(busVlnv))
                    {
                        orderedBuses.append(busVlnv);
                    }
                    return true;
                };

                for (VLNV const& usedBus : usedBuses)
                {
                    if (!visit(usedBus))
                    {
                        return false;
                    }
                }
                return true;
            }

            //-----
            // Function: CopyBusAndAbsDefsSameVlnv()
            // Date: 14.09.2026
            // Copy one G-Lib Bus and its AbsDefs into Prj-Lib with the same VLNV (skip if present).
            //-----
            bool CopyBusAndAbsDefsSameVlnv(
                QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> globalHandler,
                QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectHandler,
                VLNV const& busVlnv,
                std::function<void(int done, int total, QString const& status)> const& progress,
                int& done,
                int total,
                QString& errorMessage)
            {
                if (!globalHandler->contains(busVlnv))
                {
                    errorMessage =
                        QStringLiteral("Internal bus not found in Global Library: %1")
                            .arg(busVlnv.toDisplayString());
                    return false;
                }

                QString const busDestPath =
                    AwmProperties::Inst()->Project_Default_awm()->library_vlnv(busVlnv);

                if (projectHandler->contains(busVlnv))
                {
                    emit AwmSignal::GetInst()->signalLogWork(
                        EWorkType::Design_ProjectLibaray,
                        ELogType::Info,
                        "Bus already in project library: " + busVlnv.toDisplayString());
                    ReportProgress(
                        progress,
                        ++done,
                        total,
                        QStringLiteral("Skip bus: %1").arg(busVlnv.toDisplayString()));
                }
                else
                {
                    emit AwmSignal::GetInst()->signalLogWork(
                        EWorkType::Design_ProjectLibaray,
                        ELogType::Info,
                        "Copy bus: " + busVlnv.toDisplayString());
                    if (!CopyVlnvFromGlobalLibrary(globalHandler, projectHandler, busVlnv, busVlnv))
                    {
                        errorMessage =
                            QStringLiteral("Failed to copy bus: %1").arg(busVlnv.toDisplayString());
                        return false;
                    }
                    ReportProgress(
                        progress,
                        ++done,
                        total,
                        QStringLiteral("Copied bus: %1").arg(busVlnv.toDisplayString()));
                }

                if (!CopyBusAbstractionDefinitionsFromGlobal(
                        globalHandler,
                        projectHandler,
                        busVlnv,
                        busVlnv,
                        busDestPath,
                        progress,
                        done,
                        total))
                {
                    errorMessage =
                        QStringLiteral("Failed to copy abstraction definitions for bus: %1")
                            .arg(busVlnv.toDisplayString());
                    return false;
                }
                return true;
            }
        }

        //-----
        // Function: CopyGLibToPrjLib::CopyGLibToPrjLib()
        // Date: 11.09.2026
        // Store Global/Project handlers for copy actions.
        //-----
        CopyGLibToPrjLib::CopyGLibToPrjLib(
            QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> globalHandler,
            QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectHandler)
            : _GlobalHandler(globalHandler)
            , _ProjectHandler(projectHandler)
        {
        }

        //-----
        // Function: CopyGLibToPrjLib::CopyComponentFromGlobalLibrary()
        // Date: 11.09.2026
        // Optionally copy internal BusDefs+AbsDefs (same VLNV), then Component dest.
        // Changed: 14.09.2026 — Also copy Bus extends ancestors (parents first) so
        // inherited system groups exist in Project Library.
        //-----
        AL_Interface::CopyGLibToPrjLibResult CopyGLibToPrjLib::CopyComponentFromGlobalLibrary(
            VLNV const& srcVlnv,
            VLNV const& destVlnv,
            bool copyInternalBuses,
            std::function<void(int done, int total, QString const& status)> progress)
        {
            AL_Interface::CopyGLibToPrjLibResult result;

            if (!_GlobalHandler || !_ProjectHandler)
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
            if (_ProjectHandler->contains(destVlnv))
            {
                result.errorMessage =
                    QStringLiteral("VLNV already exists in project library: %1")
                        .arg(destVlnv.toDisplayString());
                return result;
            }

            QList<VLNV> internalBuses;
            if (copyInternalBuses)
            {
                QList<VLNV> const usedBuses = CollectInternalBusDefinitions(_GlobalHandler, srcVlnv);
                if (!ExpandBusesWithExtendsParents(
                        _GlobalHandler, usedBuses, internalBuses, result.errorMessage))
                {
                    return result;
                }
            }

            int total = 1;
            for (VLNV const& busVlnv : internalBuses)
            {
                total += 1 + CountAbstractionDefinitionsForBus(_GlobalHandler, busVlnv);
            }

            int done = 0;
            ReportProgress(progress, done, total, QStringLiteral("Preparing copy..."));

            for (VLNV const& busVlnv : internalBuses)
            {
                if (!CopyBusAndAbsDefsSameVlnv(
                        _GlobalHandler,
                        _ProjectHandler,
                        busVlnv,
                        progress,
                        done,
                        total,
                        result.errorMessage))
                {
                    return result;
                }
            }

            emit AwmSignal::GetInst()->signalLogWork(
                EWorkType::Design_ProjectLibaray,
                ELogType::Info,
                "Copy component: " + srcVlnv.toDisplayString() + " -> " + destVlnv.toDisplayString());

            if (!CopyVlnvFromGlobalLibrary(_GlobalHandler, _ProjectHandler, srcVlnv, destVlnv))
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

            result.success = true;
            return result;
        }

        //-----
        // Function: CopyGLibToPrjLib::CopyBusFromGlobalLibrary()
        // Date: 11.09.2026
        // Copy Bus + AbsDefs (AbsDef VLNV remapped to dest Bus identity).
        // Changed: 14.09.2026 — Copy extends ancestors at their original VLNV first
        // (do not remap parents; dest Bus XML still points at those VLNVs).
        //-----
        AL_Interface::CopyGLibToPrjLibResult CopyGLibToPrjLib::CopyBusFromGlobalLibrary(
            VLNV const& srcVlnv,
            VLNV const& destVlnv,
            std::function<void(int done, int total, QString const& status)> progress)
        {
            AL_Interface::CopyGLibToPrjLibResult result;

            if (!_GlobalHandler || !_ProjectHandler)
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
            if (_ProjectHandler->contains(destVlnv))
            {
                result.errorMessage =
                    QStringLiteral("VLNV already exists in project library: %1")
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

            QList<VLNV> busChain;
            QList<VLNV> const srcOnly = { srcVlnv };
            if (!ExpandBusesWithExtendsParents(
                    _GlobalHandler, srcOnly, busChain, result.errorMessage))
            {
                return result;
            }

            int total = 0;
            for (VLNV const& chainVlnv : busChain)
            {
                if (chainVlnv == srcVlnv)
                {
                    total += 1 + absDefCount;
                }
                else
                {
                    total += 1 + CountAbstractionDefinitionsForBus(_GlobalHandler, chainVlnv);
                }
            }

            int done = 0;
            ReportProgress(progress, done, total, QStringLiteral("Preparing copy..."));

            for (VLNV const& chainVlnv : busChain)
            {
                if (chainVlnv == srcVlnv)
                {
                    continue;
                }
                if (!CopyBusAndAbsDefsSameVlnv(
                        _GlobalHandler,
                        _ProjectHandler,
                        chainVlnv,
                        progress,
                        done,
                        total,
                        result.errorMessage))
                {
                    return result;
                }
            }

            QString const destPath =
                AwmProperties::Inst()->Project_Default_awm()->library_vlnv(destVlnv);

            if (!CopyVlnvFromGlobalLibrary(_GlobalHandler, _ProjectHandler, srcVlnv, destVlnv))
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

            if (!CopyBusAbstractionDefinitionsFromGlobal(
                    _GlobalHandler,
                    _ProjectHandler,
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

            result.success = true;
            return result;
        }
    }
}
