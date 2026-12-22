#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/Props/Project/Default_design.h>
#include <AL_Comm/Props/Project/Default_impl.h>
#include <AL_Comm/Props/Project/Default_sim.h>
#include <AL_Comm/Props/Project/Default_tool.h>

#include <AL_Behavior/IPXact/ProjectDesign/BehaviorComponent.h>
#include <AL_Behavior/Factory.h>

namespace
{
	namespace Local
	{
		//-----
		// Function: Local::AppendStoredVerilogNames()
		// Date: 14.12.2026
		// Appends +incdir+ lines and Verilog file lines from the stored text.
		// ${REPO_*} and other tokens are not resolved. Flags stay in front of the name.
		//-----
		void AppendStoredVerilogNames(
			QSharedPointer<AL_IPXACTModels::FileSet> const& fileSet,
			QStringList* result)
		{
			if (fileSet.isNull() || result == nullptr)
			{
				return;
			}

			QSharedPointer<QStringList> const dependencies = fileSet->getDependencies();
			if (!dependencies.isNull())
			{
				for (const QString& dependency : *dependencies)
				{
					if (dependency.isEmpty())
					{
						continue;
					}
					result->append(QStringLiteral("+incdir+") + dependency);
				}
			}

			if (fileSet->getFiles().isNull())
			{
				return;
			}

			for (QSharedPointer<AL_IPXACTModels::File> const& file : *fileSet->getFiles())
			{
				if (file.isNull() || !file->isVerilogFile() || file->isIncludeFile())
				{
					continue;
				}

				QString line;
				const QString flags = file->getFlags();
				if (!flags.isEmpty())
				{
					line += flags + QLatin1Char(' ');
				}
				line += file->name();
				result->append(line);
			}
		}
	}
}








namespace AL_Behavior
{
    namespace IPXact
    {
        namespace ProjectDesign
        {
            BehaviorComponent::BehaviorComponent(
                QSharedPointer<AL_IPXACTModels::Component const> ipxActComponent,
                QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
                QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler) :
                _IPXActComponent(ipxActComponent)
                , _ProjectDesignHandler(projectDesignHandler)
                , _ProjectLibraryHandler(projectLibraryHandler)
            {
                Q_ASSERT(ipxActComponent != nullptr);
                Q_ASSERT(projectDesignHandler != nullptr);
                Q_ASSERT(projectLibraryHandler != nullptr);
            }

            VLNV BehaviorComponent::GetVlnv() const
            {
                return _IPXActComponent->getVlnv();
            }

            bool BehaviorComponent::IsValid() const
            {
                return _IPXActComponent != nullptr;
            }

            QList<QSharedPointer<AL_IPXACTModels::Design const>> BehaviorComponent::GetAllDesignList() const
            {
                QList<QSharedPointer<AL_IPXACTModels::Design const>> result;
                if (!_IPXActComponent || !_ProjectDesignHandler)
                    return result;

                QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation>>> configInstList = _IPXActComponent->getDesignConfigurationInstantiations();
                if (!configInstList || configInstList->isEmpty())
                    return result;

                QList<VLNV> addedDesignVlnvs;
                for (QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation> configInst : *configInstList)
                {
                    if (!configInst || !configInst->getDesignConfigurationReference())
                        continue;

                    VLNV configVlnv = *(configInst->getDesignConfigurationReference());
                    QSharedPointer<AL_IPXACTModels::Document const> configDoc = _ProjectDesignHandler->getModelReadOnly(configVlnv);
                    if (!configDoc)
                        continue;

                    QSharedPointer<AL_IPXACTModels::DesignConfiguration const> designConfiguration = configDoc.dynamicCast<AL_IPXACTModels::DesignConfiguration const>();
                    if (!designConfiguration)
                        continue;

                    VLNV designRefVlnv = designConfiguration->getDesignRef();
                    if (addedDesignVlnvs.contains(designRefVlnv))
                        continue;

                    QSharedPointer<AL_IPXACTModels::Document const> designDoc = _ProjectDesignHandler->getModelReadOnly(designRefVlnv);
                    if (!designDoc)
                        continue;

                    QSharedPointer<AL_IPXACTModels::Design const> design = designDoc.dynamicCast<AL_IPXACTModels::Design const>();
                    if (design)
                    {
                        addedDesignVlnvs.append(designRefVlnv);
                        result.append(design);
                    }
                }
                return result;
            }

            QList<QSharedPointer<AL_IPXACTModels::File const>> BehaviorComponent::GetAllFileList() const
            {
                QList<QSharedPointer<AL_IPXACTModels::File const>> result;

                // 1–2. Get Design list via GetDesignList()
                QList<QSharedPointer<AL_IPXACTModels::Design const>> designList = GetAllDesignList();

                // 3. Use BehaviorIPXact_ProjectDesignDesignR to get all file list from each Design
                for (QSharedPointer<AL_IPXACTModels::Design const> design : designList)
                {
                    if (!design)
                        continue;
                    QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignDesignR> designR =
                        IPXact::Factory::ProjectDesignDesignR(design, _ProjectDesignHandler, _ProjectLibraryHandler);
                    if (designR)
                        result.append(designR->GetAllFileList());
                }

                // 4. Get file list from _IPXActComponent via getFileSets()
                if (_IPXActComponent)
                {
                    QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::FileSet>>> fileSets = _IPXActComponent->getFileSets();
                    if (fileSets)
                    {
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
                    }
                }

                return result;
            }

            //-----
            // Function: BehaviorComponent::GetAllVerilogPathFileList()
            // Changed: 14.12.2026 — resolveRepoMacros false keeps file->name() and dependency text.
            // Default true still resolves $(REPO_*) and ${REPO_*}.
            //-----
            QStringList BehaviorComponent::GetAllVerilogPathFileList(bool isRemote, bool resolveRepoMacros) const
            {
                QStringList result;

                // From designs: DesignR->GetAllVerilogPathFileList(bool isRemote) per design
                QList<QSharedPointer<AL_IPXACTModels::Design const>> designList = GetAllDesignList();
                for (QSharedPointer<AL_IPXACTModels::Design const> design : designList)
                {
                    if (!design)
                        continue;
                    QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignDesignR> designR =
                        IPXact::Factory::ProjectDesignDesignR(design, _ProjectDesignHandler, _ProjectLibraryHandler);
                    if (designR)
                        result.append(designR->GetAllVerilogPathFileList(isRemote, resolveRepoMacros));
                }

                // Changed: 14.12.2026 — This component's file sets keep the stored text.
                if (!resolveRepoMacros)
                {
                    if (_IPXActComponent)
                    {
                        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::FileSet>>> const storedFileSets =
                            _IPXActComponent->getFileSets();
                        if (!storedFileSets.isNull())
                        {
                            for (QSharedPointer<AL_IPXACTModels::FileSet> const& fileSet : *storedFileSets)
                            {
                                Local::AppendStoredVerilogNames(fileSet, &result);
                            }
                        }
                    }
                    return result;
                }

                // From this component's file sets: Verilog files only, local path
                if (_IPXActComponent && _ProjectDesignHandler)
                {
                    ALOGD(QStringLiteral("%1").arg(_IPXActComponent->getVlnv().toDisplayString()));

                    QString baseDir;
                    QString localDir = _ProjectDesignHandler->getDirectoryPath(_IPXActComponent->getVlnv());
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
                    if (fileSets)
                    {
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
                                {
                                    result.append(file->GetAbsolutePathFileName(baseDir,
                                        repoDesignDir, repoSimDir, repoImplDir, repoToolDir));
                                }
                            }
                        }
                    }
                }

                return result;
            }

            bool BehaviorComponent::GenerateVerilog() const
            {
                Q_ASSERT(_ProjectDesignHandler != nullptr);
                Q_ASSERT(_ProjectLibraryHandler != nullptr);
                Q_ASSERT(_IPXActComponent != nullptr);

                QSharedPointer<AL_Interface::BehaviorIPXact_VerilogGenerator> verilogGenerator = AL_Behavior::IPXact::Factory::VerilogGenerator();
                QString outputPath = AwmProperties::Inst()->Project_Default_awm()->designs_vlnv(this->GetVlnv());
                verilogGenerator->Generate(_ProjectDesignHandler,
                    _ProjectLibraryHandler,
                    this->GetVlnv(),
                    outputPath);

                return true;
            }

            

        } // end of 'namespace ProjectDesign'

    } // end of 'namespace IPXact'

} // end of 'namespace AL_Behavior'
