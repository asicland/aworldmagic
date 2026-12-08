#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/IPXact/ProjectDesign/CopyToDesign.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/AwmSignal.h>

namespace AL_Behavior
{
    namespace IPXact
    {
        namespace ProjectDesign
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
                        if (!fileInfo.exists() || !fileInfo.isFile())
                        {
                            continue;
                        }
                        QString const destFile = destPath + QLatin1Char('/') + file;
                        if (QFile::exists(destFile))
                        {
                            QFile::remove(destFile);
                        }
                        QFileInfo destFileInfo(destFile);
                        QDir destDir = destFileInfo.absoluteDir();
                        if (!destDir.exists() && !destDir.mkpath(QStringLiteral(".")))
                        {
                            emit AwmSignal::GetInst()->signalLogWork(
                                EWorkType::Design_ProjectDesign,
                                ELogType::Error,
                                "Failed to create directory: " + destDir.absolutePath());
                            continue;
                        }
                        if (QFile::copy(srcfile, destFile))
                        {
                            emit AwmSignal::GetInst()->signalLogWork(
                                EWorkType::Design_ProjectDesign,
                                ELogType::Info,
                                "Copied: " + srcfile + " -> " + destFile);
                        }
                        else
                        {
                            emit AwmSignal::GetInst()->signalLogWork(
                                EWorkType::Design_ProjectDesign,
                                ELogType::Error,
                                "Failed to copy: " + srcfile + " -> " + destFile);
                        }
                    }
                }

                QString ComponentBaseName(QString const& name)
                {
                    QString baseName = name.trimmed();
                    if (baseName.endsWith(QStringLiteral(".designcfg")))
                    {
                        baseName.chop(QStringLiteral(".designcfg").size());
                    }
                    else if (baseName.endsWith(QStringLiteral(".design")))
                    {
                        baseName.chop(QStringLiteral(".design").size());
                    }
                    return baseName;
                }

                void RemapDesignConfigurationReferences(
                    QSharedPointer<AL_IPXACTModels::Component> component,
                    VLNV const& srcDesignCfgVlnv,
                    VLNV const& destDesignCfgVlnv)
                {
                    if (component.isNull())
                    {
                        return;
                    }
                    QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation>>> instList =
                        component->getDesignConfigurationInstantiations();
                    if (instList.isNull())
                    {
                        return;
                    }
                    for (QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation> const& inst : *instList)
                    {
                        if (inst.isNull() || inst->getDesignConfigurationReference().isNull())
                        {
                            continue;
                        }
                        VLNV const current = *inst->getDesignConfigurationReference();
                        if (current != srcDesignCfgVlnv)
                        {
                            continue;
                        }
                        inst->setDesignConfigurationReference(
                            QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference>(
                                new AL_IPXACTModels::ConfigurableVLNVReference(destDesignCfgVlnv)));
                    }
                }

                void RemapDesignInstantiationReferences(
                    QSharedPointer<AL_IPXACTModels::Component> component,
                    VLNV const& srcDesignVlnv,
                    VLNV const& destDesignVlnv)
                {
                    if (component.isNull())
                    {
                        return;
                    }
                    QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::DesignInstantiation>>> instList =
                        component->getDesignInstantiations();
                    if (instList.isNull())
                    {
                        return;
                    }
                    for (QSharedPointer<AL_IPXACTModels::DesignInstantiation> const& inst : *instList)
                    {
                        if (inst.isNull() || inst->getDesignReference().isNull())
                        {
                            continue;
                        }
                        VLNV const current = *inst->getDesignReference();
                        if (current != srcDesignVlnv)
                        {
                            continue;
                        }
                        inst->setDesignReference(
                            QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference>(
                                new AL_IPXACTModels::ConfigurableVLNVReference(destDesignVlnv)));
                    }
                }
            }

            //-----
            // Function: CopyToDesign::CopyToDesign()
            // Date: 15.09.2026
            // Bind ProjectDesignHandler for Copy to Design.
            //-----
            CopyToDesign::CopyToDesign(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler)
                : _ProjectDesignHandler(projectDesignHandler)
            {
            }

            //-----
            // Function: CopyToDesign::Copy()
            // Date: 15.09.2026
            // Clone Component + linked Design/DesignCfg under dest VLNV; keep child instance VLNVs.
            //-----
            AL_Interface::CopyToDesignResult CopyToDesign::Copy(
                VLNV const& srcComponentVlnv,
                VLNV const& destComponentVlnv,
                std::function<void(int done, int total, QString const& status)> progress)
            {
                AL_Interface::CopyToDesignResult result;
                result.destComponentVlnv = destComponentVlnv;

                if (_ProjectDesignHandler.isNull())
                {
                    result.errorMessage = QStringLiteral("Project Design handler is not available.");
                    return result;
                }
                if (srcComponentVlnv.getType() != VLNV::COMPONENT || !srcComponentVlnv.isValid())
                {
                    result.errorMessage = QStringLiteral("Source VLNV is not a valid Component.");
                    return result;
                }
                if (destComponentVlnv.getType() != VLNV::COMPONENT || !destComponentVlnv.isValid())
                {
                    result.errorMessage = QStringLiteral("Dest VLNV is not a valid Component.");
                    return result;
                }
                if (!_ProjectDesignHandler->contains(srcComponentVlnv))
                {
                    result.errorMessage =
                        QStringLiteral("Cannot find VLNV in Project Design: %1")
                            .arg(srcComponentVlnv.toDisplayString());
                    return result;
                }
                if (_ProjectDesignHandler->contains(destComponentVlnv))
                {
                    result.errorMessage =
                        QStringLiteral("Dest VLNV already exists in Project Design: %1")
                            .arg(destComponentVlnv.toDisplayString());
                    return result;
                }

                int const total = 4;
                int done = 0;
                ReportProgress(progress, done, total, QStringLiteral("Loading source design..."));

                QSharedPointer<AL_IPXACTModels::Document const> srcCompDoc =
                    _ProjectDesignHandler->getModelReadOnly(srcComponentVlnv);
                QSharedPointer<AL_IPXACTModels::Component const> srcComponent =
                    srcCompDoc.dynamicCast<AL_IPXACTModels::Component const>();
                if (srcComponent.isNull())
                {
                    result.errorMessage =
                        QStringLiteral("Failed to load source Component: %1")
                            .arg(srcComponentVlnv.toDisplayString());
                    return result;
                }

                VLNV srcDesignCfgVlnv;
                QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation>>> srcInstList =
                    srcComponent->getDesignConfigurationInstantiations();
                if (!srcInstList.isNull())
                {
                    for (QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation> const& inst : *srcInstList)
                    {
                        if (inst.isNull() || inst->getDesignConfigurationReference().isNull())
                        {
                            continue;
                        }
                        srcDesignCfgVlnv = *inst->getDesignConfigurationReference();
                        break;
                    }
                }
                if (!srcDesignCfgVlnv.isValid() || !_ProjectDesignHandler->contains(srcDesignCfgVlnv))
                {
                    result.errorMessage =
                        QStringLiteral("Source Design Configuration was not found for: %1")
                            .arg(srcComponentVlnv.toDisplayString());
                    return result;
                }

                QSharedPointer<AL_IPXACTModels::Document const> srcDesignCfgDoc =
                    _ProjectDesignHandler->getModelReadOnly(srcDesignCfgVlnv);
                QSharedPointer<AL_IPXACTModels::DesignConfiguration const> srcDesignCfg =
                    srcDesignCfgDoc.dynamicCast<AL_IPXACTModels::DesignConfiguration const>();
                if (srcDesignCfg.isNull())
                {
                    result.errorMessage =
                        QStringLiteral("Failed to load source Design Configuration: %1")
                            .arg(srcDesignCfgVlnv.toDisplayString());
                    return result;
                }

                VLNV const srcDesignVlnv = srcDesignCfg->getDesignRef();
                if (!srcDesignVlnv.isValid() || !_ProjectDesignHandler->contains(srcDesignVlnv))
                {
                    result.errorMessage =
                        QStringLiteral("Source Design was not found for: %1")
                            .arg(srcDesignCfgVlnv.toDisplayString());
                    return result;
                }

                QSharedPointer<AL_IPXACTModels::Document const> srcDesignDoc =
                    _ProjectDesignHandler->getModelReadOnly(srcDesignVlnv);
                QSharedPointer<AL_IPXACTModels::Design const> srcDesign =
                    srcDesignDoc.dynamicCast<AL_IPXACTModels::Design const>();
                if (srcDesign.isNull())
                {
                    result.errorMessage =
                        QStringLiteral("Failed to load source Design: %1")
                            .arg(srcDesignVlnv.toDisplayString());
                    return result;
                }

                QString const destBaseName = ComponentBaseName(destComponentVlnv.getName());
                VLNV const destDesignVlnv(
                    VLNV::DESIGN,
                    destComponentVlnv.getVendor(),
                    destComponentVlnv.getLibrary(),
                    destBaseName + QStringLiteral(".design"),
                    destComponentVlnv.getVersion());
                VLNV const destDesignCfgVlnv(
                    VLNV::DESIGNCONFIGURATION,
                    destComponentVlnv.getVendor(),
                    destComponentVlnv.getLibrary(),
                    destBaseName + QStringLiteral(".designcfg"),
                    destComponentVlnv.getVersion());

                if (_ProjectDesignHandler->contains(destDesignVlnv)
                    || _ProjectDesignHandler->contains(destDesignCfgVlnv))
                {
                    result.errorMessage = QStringLiteral(
                        "Target Design or Design Configuration VLNV already exists in Project Design.");
                    return result;
                }

                QString const destPath =
                    AwmProperties::Inst()->Project_Default_awm()->designs_vlnv(destComponentVlnv);
                if (destPath.trimmed().isEmpty())
                {
                    result.errorMessage = QStringLiteral("Current project design path is empty.");
                    return result;
                }

                QString const srcCompPath = QFileInfo(_ProjectDesignHandler->getPath(srcComponentVlnv)).absolutePath();
                QString const srcDesignPath = QFileInfo(_ProjectDesignHandler->getPath(srcDesignVlnv)).absolutePath();
                QString const srcDesignCfgPath =
                    QFileInfo(_ProjectDesignHandler->getPath(srcDesignCfgVlnv)).absolutePath();

                ReportProgress(progress, ++done, total, QStringLiteral("Cloning documents..."));

                QSharedPointer<AL_IPXACTModels::Document> destCompDoc = srcCompDoc->clone();
                destCompDoc->setVlnv(destComponentVlnv);
                QSharedPointer<AL_IPXACTModels::Component> destComponent =
                    destCompDoc.dynamicCast<AL_IPXACTModels::Component>();
                RemapDesignConfigurationReferences(destComponent, srcDesignCfgVlnv, destDesignCfgVlnv);
                RemapDesignInstantiationReferences(destComponent, srcDesignVlnv, destDesignVlnv);

                QSharedPointer<AL_IPXACTModels::Document> destDesignDoc = srcDesignDoc->clone();
                destDesignDoc->setVlnv(destDesignVlnv);

                QSharedPointer<AL_IPXACTModels::Document> destDesignCfgDoc = srcDesignCfgDoc->clone();
                destDesignCfgDoc->setVlnv(destDesignCfgVlnv);
                QSharedPointer<AL_IPXACTModels::DesignConfiguration> destDesignCfg =
                    destDesignCfgDoc.dynamicCast<AL_IPXACTModels::DesignConfiguration>();
                if (!destDesignCfg.isNull())
                {
                    destDesignCfg->setDesignRef(destDesignVlnv);
                }

                emit AwmSignal::GetInst()->signalLogWork(
                    EWorkType::Design_ProjectDesign,
                    ELogType::Info,
                    "Copy to Design: " + srcComponentVlnv.toDisplayString() + " -> "
                        + destComponentVlnv.toDisplayString());

                ReportProgress(progress, ++done, total, QStringLiteral("Writing XML..."));

                _ProjectDesignHandler->beginSave();
                bool success = true;
                if (!_ProjectDesignHandler->writeModelToFile(destPath, destCompDoc))
                {
                    success = false;
                }
                if (!_ProjectDesignHandler->writeModelToFile(destPath, destDesignDoc))
                {
                    success = false;
                }
                if (!_ProjectDesignHandler->writeModelToFile(destPath, destDesignCfgDoc))
                {
                    success = false;
                }
                _ProjectDesignHandler->endSave();

                if (!success)
                {
                    result.errorMessage = QStringLiteral("Failed to write copied design documents to disk.");
                    return result;
                }

                ReportProgress(progress, ++done, total, QStringLiteral("Copying dependent files..."));

                QStringList depFiles;
                depFiles.append(srcCompDoc->AL_GetDependentFiles());
                depFiles.append(srcDesignDoc->AL_GetDependentFiles());
                depFiles.append(srcDesignCfgDoc->AL_GetDependentFiles());
                depFiles.removeDuplicates();

                CopyDependentFiles(srcCompPath, destPath, depFiles);
                if (srcDesignPath != srcCompPath)
                {
                    CopyDependentFiles(srcDesignPath, destPath, depFiles);
                }
                if (srcDesignCfgPath != srcCompPath && srcDesignCfgPath != srcDesignPath)
                {
                    CopyDependentFiles(srcDesignCfgPath, destPath, depFiles);
                }

                ReportProgress(progress, ++done, total, QStringLiteral("Copy complete."));
                result.success = true;
                return result;
            }
        }
    }
}
