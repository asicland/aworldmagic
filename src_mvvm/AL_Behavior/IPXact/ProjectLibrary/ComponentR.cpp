#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/Props/Project/Default_design.h>
#include <AL_Comm/Props/Project/Default_impl.h>
#include <AL_Comm/Props/Project/Default_sim.h>
#include <AL_Comm/Props/Project/Default_tool.h>
#include <AL_Behavior/IPXact/ProjectLibrary/ComponentR.h>






namespace AL_Behavior
{
    namespace IPXact
    {
        namespace ProjectLibrary
        {
            ComponentR::ComponentR(
                QSharedPointer<AL_IPXACTModels::Component const> ipxActComponent,
                QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler) :
                _IPXActComponent(ipxActComponent)
                , _ProjectLibraryHandler(projectLibraryHandler)
            {
                Q_ASSERT(ipxActComponent != nullptr);
                Q_ASSERT(projectLibraryHandler != nullptr);
            }

            QList<QSharedPointer<AL_IPXACTModels::File const>> ComponentR::GetAllFileList()
            {
                QList<QSharedPointer<AL_IPXACTModels::File const>> result;

                if (!_IPXActComponent)
                    return result;

                QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::FileSet>>> fileSets = _IPXActComponent->getFileSets();
                if (!fileSets)
                    return result;

                for (QSharedPointer<AL_IPXACTModels::FileSet> fileSet : *fileSets)
                {
                    if (!fileSet || !fileSet->getFiles())
                        continue;
                    for (QSharedPointer<AL_IPXACTModels::File> file : *fileSet->getFiles())
                    {
                        if (file)
                            result.append(file);
                    }
                }

                /*QList<QSharedPointer<AL_IPXACTModels::FileDependency>> fileDependecy = _IPXActComponent->getFileDependencies();
                for (QSharedPointer<AL_IPXACTModels::FileDependency const> fileDep : fileDependecy)
                {
                    ALOGD(fileDep->getFile1());
                    ALOGD(fileDep->getFile1());
                }*/


                return result;
            }

            QStringList ComponentR::GetAllVerilogPathFileList(bool isRemote)
            {
                QStringList result;

                if (!_IPXActComponent || !_ProjectLibraryHandler)
                    return result;

                ALOGD(QStringLiteral("%1").arg(_IPXActComponent->getVlnv().toDisplayString()));

                if (_IPXActComponent->getVlnv().getName() == "bit1_value") {
                    ALOGD("break");
                }


                //QString baseDir = QFileInfo(_ProjectLibraryHandler->getPath(_IPXActComponent->getVlnv())).absolutePath();

                QString baseDir;
                QString localDir = _ProjectLibraryHandler->getDirectoryPath(_IPXActComponent->getVlnv());
                if (isRemote) {
                    baseDir = localDir.replace(AwmProperties::Inst()->Project_Default()->Dir(), AwmProperties::Inst()->RemoteProject_Default()->Dir());
                }
                else {
                    baseDir = localDir;
                }

                QString repoDesignDir;
                QString repoSimDir;
                QString repoImplDir;
                QString repoToolDir;
                if (isRemote)
                {
                    QSharedPointer<AL_Comm::Props::Project::Default_design const> dDesign = AwmProperties::Inst()->RemoteProject_Default_design();
                    QSharedPointer<AL_Comm::Props::Project::Default_sim const> dSim = AwmProperties::Inst()->RemoteProject_Default_sim();
                    QSharedPointer<AL_Comm::Props::Project::Default_impl const> dImpl = AwmProperties::Inst()->RemoteProject_Default_impl();
                    QSharedPointer<AL_Comm::Props::Project::Default_tool const> dTool = AwmProperties::Inst()->RemoteProject_Default_tool();
                    repoDesignDir = dDesign ? dDesign->Dir() : QString();
                    repoSimDir = dSim ? dSim->Dir() : QString();
                    repoImplDir = dImpl ? dImpl->Dir() : QString();
                    repoToolDir = dTool ? dTool->Dir() : QString();
                }
                else
                {
                    QSharedPointer<AL_Comm::Props::Project::Default_design const> dDesign = AwmProperties::Inst()->Project_Default_design();
                    QSharedPointer<AL_Comm::Props::Project::Default_sim const> dSim = AwmProperties::Inst()->Project_Default_sim();
                    QSharedPointer<AL_Comm::Props::Project::Default_impl const> dImpl = AwmProperties::Inst()->Project_Default_impl();
                    QSharedPointer<AL_Comm::Props::Project::Default_tool const> dTool = AwmProperties::Inst()->Project_Default_tool();
                    repoDesignDir = dDesign ? dDesign->Dir() : QString();
                    repoSimDir = dSim ? dSim->Dir() : QString();
                    repoImplDir = dImpl ? dImpl->Dir() : QString();
                    repoToolDir = dTool ? dTool->Dir() : QString();
                }

                QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::FileSet>>> fileSets = _IPXActComponent->getFileSets();
                if (!fileSets)
                    return result;

                for (QSharedPointer<AL_IPXACTModels::FileSet> fileSet : *fileSets)
                {
                    if (!fileSet)
                        continue;

                    QSharedPointer<QStringList> depList = fileSet->GetDependenciesAbsolutePath(baseDir,
                        repoDesignDir, repoSimDir, repoImplDir, repoToolDir);
                    for (auto s : *depList) {
                        result.append("+incdir+" + s);
                    }

                    if (!fileSet->getFiles())
                        continue;

                    for (QSharedPointer<AL_IPXACTModels::File> file : *fileSet->getFiles())
                    {
                        if (file && file->isVerilogFile() && !file->isIncludeFile())
                            result.append(file->GetAbsolutePathFileName(baseDir,
                                repoDesignDir, repoSimDir, repoImplDir, repoToolDir));
                    }
                }

                return result;
            }

        } // end of 'namespace ProjectLibrary'

    } // end of 'namespace IPXact'

} // end of 'namespace AL_Behavior'
