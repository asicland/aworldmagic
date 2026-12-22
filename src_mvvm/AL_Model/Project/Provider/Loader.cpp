#include <AL_Model/BuildOptions.h>

#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/Props/Project/Define.h>
#include <AL_Comm/Props/Project/Origin.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Comm/AwmAppLifecycle.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_Behavior/Factory.h>
#include <AL_Sim/Factory/Factory.h>

#include <AL_Model/Project/Provider/Loader.h>

namespace AL_Model
{
	namespace Project
	{
		namespace Provider
		{
			Loader::Loader(QSharedPointer<ModelSet> modelSet, QObject* parent)
				: QObject(parent)
                , _ModelSet(modelSet)
                , _reloadWatcherDesign(new QFutureWatcher<void>(this))
                , _reloadWatcherLibrary(new QFutureWatcher<void>(this))
			{
                connect(AwmSignal::GetInst(), &AwmSignal::signalAppManualReloadRun, this, &Loader::slotProjectManualReloadRun);
                connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectManualReloadRun, this, &Loader::slotProjectManualReloadRun);
                //connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectManualReloadDone, this, &Loader::slotProjectManualReloadDone);

                connect(this, &Loader::signalProjectDesignManualReloadRun, this, &Loader::slotProjectDesignManualReloadRun);
                connect(this, &Loader::signalProjectDesignManualReloadDone, this, &Loader::slotProjectDesignManualReloadDone);

                connect(this, &Loader::signalProjectLibraryManualReloadRun, this, &Loader::slotProjectLibraryManualReloadRun);
                connect(this, &Loader::signalProjectLibraryManualReloadDone, this, &Loader::slotProjectLibraryManualReloadDone);


                connect(_reloadWatcherDesign.get(), &QFutureWatcher<void>::finished, this, [this]() {
                    emit this->signalProjectDesignManualReloadDone(true);
                    });
                connect(_reloadWatcherLibrary.get(), &QFutureWatcher<void>::finished, this, [this]() {
                    emit this->signalProjectLibraryManualReloadDone(true);
                    });

                connect(AwmSignal::GetInst(), &AwmSignal::signalAppAboutToQuit, this, &Loader::slotAppAboutToQuit);

                // Changed: 17.09.2026 — New Design Run moved to Provider Design (Busy+Concurrent).
                connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectNewDesignDone, this, &Loader::slotProjectNewDesignDone);

                //Create Project
                connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectCreateRun, this, &Loader::slotProjectCreateRun);
                connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectCreateDone, this, &Loader::slotProjectCreateDone);

                //Remove
                connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectRemove, this, &Loader::slotProjectRemove);

			}
			
            void Loader::slotAppAboutToQuit()
            {
                if (_reloadWatcherDesign->isRunning())
                {
                    AwmAppLifecycle::WaitForFutureWatcherWithTimeout(_reloadWatcherDesign.data(), 3000);
                }
                if (_reloadWatcherLibrary->isRunning())
                {
                    AwmAppLifecycle::WaitForFutureWatcherWithTimeout(_reloadWatcherLibrary.data(), 3000);
                }
            }

            void Loader::slotProjectManualReloadRun()
            {
                if (AwmAppLifecycle::IsApplicationShuttingDown())
                {
                    return;
                }

                // Changed: 24.08.2026 — Sequential reload: Project Library first, then Project Design.
                _ManualReloadChainsToProjectDone = true;
                emit this->signalProjectLibraryManualReloadRun();
            }

            void Loader::onProjectManualReloadDone()
            {
                QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler = _ModelSet->ProjectDesignHandler();
                QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler = _ModelSet->ProjectLibraryHandler();

                QString prjPath = AwmProperties::Inst()->Project_Default()->Dir();

#if 0
                QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignComponent> systemComponent =
                    AL_Behavior::IPXact::Factory::SystemComponent(projectDesignHandler, projectLibraryHandler);
                if (systemComponent != nullptr)
                {
                    /*
                        [Project_Root]/designs/[Vendor]/system/[Name]/[Version]/xxx.xml Component ??? ??,
                        Sub Component/Sub Design? ?? Component?? verilog ?? ??? ???? ??? ????.
                    */
                    auto fileList = systemComponent->GetAllVerilogPathFileList(/*isRemote:*/ true);
                    auto filePathName = AwmProperties::Inst()->Project_Default_awm()->simulation_testbench__system_rtl_f();

                    QFileInfo fileInfo(filePathName);
                    QDir().mkpath(fileInfo.absolutePath());
                    QFile file(filePathName);
                    if (file.open(QIODevice::WriteOnly | QIODevice::Text))
                    {
                        QTextStream out(&file);
                        for (const QString& path : fileList)
                            out << path << '\n';
                        
                        out << "-y /home/awmroot/Xilinx/Vivado/2018.2/data/verilog/src/unisims" << '\n';
                        out << "+libext+.v /home/awmroot/Xilinx/Vivado/2018.2/data/verilog/src/glbl.v" << '\n';
                        
                        file.close();
                    }
                }
#endif
                
                //Update ProjectList
                _ModelSet->ProjectListModel()->UpdateData(AwmProperties::Inst()->getDir_AMagic_project());

                // Changed: 16.11.2026 — One simulation config loader is shared by both models.
                QSharedPointer<AL_Sim::Config::Loader::Base> simConfigLoader;
                AwmProperties* props = AwmProperties::Inst();
                const auto awm = props ? props->Project_Default_awm() : nullptr;
                const auto design = props ? props->Project_Default_design() : nullptr;
                const auto sim = props ? props->Project_Default_sim() : nullptr;
                const auto impl = props ? props->Project_Default_impl() : nullptr;
                const auto tool = props ? props->Project_Default_tool() : nullptr;
                if (props && awm && design && sim && impl && tool)
                {
                    QString remoteDesignDir;
                    QString remoteSimDir;
                    QString remoteImplDir;
                    QString remoteToolDir;
                    QString remoteAwmDir;
#if (AWM_OS == AWM_OS_WIN)
                    const auto remoteDesign = props->RemoteProject_Default_design();
                    const auto remoteSim = props->RemoteProject_Default_sim();
                    const auto remoteImpl = props->RemoteProject_Default_impl();
                    const auto remoteTool = props->RemoteProject_Default_tool();
                    const auto remoteAwm = props->RemoteProject_Default_awm();
                    if (remoteDesign && remoteSim && remoteImpl && remoteTool && remoteAwm)
                    {
                        remoteDesignDir = remoteDesign->Dir();
                        remoteSimDir = remoteSim->Dir();
                        remoteImplDir = remoteImpl->Dir();
                        remoteToolDir = remoteTool->Dir();
                        remoteAwmDir = remoteAwm->Dir();
                    }
#endif
                    simConfigLoader = AL_Sim::Factory::CreateConfigLoader(
                        awm->config_awm_sim_cfg(),
                        design->Dir(),
                        sim->Dir(),
                        impl->Dir(),
                        tool->Dir(),
                        awm->Dir(),
                        remoteDesignDir,
                        remoteSimDir,
                        remoteImplDir,
                        remoteToolDir,
                        remoteAwmDir);
                }
				_ModelSet->SimuationTestCaseModel()->UpdateData(simConfigLoader);
				_ModelSet->SimulationTestBenchModel()->UpdateData(simConfigLoader);
				// Changed: 18.11.2026 — Copy regression from the same simulation config loader.
				_ModelSet->SimulationRegressionModel()->UpdateData(simConfigLoader);
				// Changed: 24.11.2026 — Copy synthesis from the same simulation config loader.
				_ModelSet->SimulationSynthesisModel()->UpdateData(simConfigLoader);
				// Changed: 23.11.2026 — Store tool-server from the same simulation config loader.
				_ModelSet->SimulationToolServerModel()->UpdateData(simConfigLoader);
                //_ModelSet->SimuationTestCaseSourceModel()->UpdateData(prjPath);
                //_ModelSet->SimuationTestCaseFilesModel()->UpdateData();
                //_ModelSet->SimuationTestBenchFilesModel()->UpdateData();

                if (AwmProperties::Inst()->Project_Default()->eProjectVersionType() == EProjectVersionType::Ver_1) {
                    
                    _ModelSet->AwmFilesModel()->UpdateData();
                    _ModelSet->SimFilesModel()->UpdateData();
                    _ModelSet->ImplFilesModel()->UpdateData();
                    _ModelSet->ToolFilesModel()->UpdateData();
                    _ModelSet->DesignFilesModel()->UpdateData();
                    // Added: 14.12.2026 — Inventory files under the project flow directory.
                    _ModelSet->FlowFilesModel()->UpdateData();

                }

                //Update File
                // Changed: 09.09.2026 — Always refresh Prj-File filter (including empty = Close).
                QString msg;
                if (prjPath.length() == 0) {
                    msg = QString("Clear Project Default");
                }
                else {
                    msg = QString("Changed Project Default Path [%1]").arg(prjPath);
                }
                _ModelSet->FileFilter()->ChangeProjectPath(prjPath);
                emit AwmSignal::GetInst()->signalLogApp(msg);

                // Changed: 11.09.2026 — Log create provenance after project Default is loaded.
                if (prjPath.length() > 0)
                {
                    if (AwmProperties::Inst()->ProjectOriginKnown())
                    {
                        const AL_Comm::Props::Project::Origin& origin =
                            AwmProperties::Inst()->Project_Default()->ProjectOrigin();
                        emit AwmSignal::GetInst()->signalLogWork(
                            EWorkType::App,
                            ELogType::Info,
                            QStringLiteral("Project origin: templateId=%1 cpuType=%2 kind=%3")
                                .arg(origin.SourceTemplateId())
                                .arg(AwmConst::Inst()->GetECpuTypeToString(origin.CpuType()))
                                .arg(origin.CreationKind()));
                    }
                    else
                    {
                        emit AwmSignal::GetInst()->signalLogWork(
                            EWorkType::App,
                            ELogType::Info,
                            QStringLiteral("Project origin: unknown (no awm.project.json)"));
                    }
                }

                //Notify ProjectManualReloadDone
                emit AwmSignal2::GetInst()->signalProjectManualReloadDone();
            }

            void Loader::slotProjectDesignManualReloadRun()
            {
                if (AwmAppLifecycle::IsApplicationShuttingDown())
                {
                    return;
                }

                QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler = _ModelSet->ProjectDesignHandler();

                // Check if a previous reload is still running
                if (_reloadWatcherDesign->isRunning()) {
                    return; // or wait for it to finish
                }

                QString prjPath = AwmProperties::Inst()->Project_Default()->Dir();
                if ((prjPath.length() > 0) && (QDir(prjPath).exists()) ) {
                    QString msg;
                    if (prjPath.length() == 0) {
                        msg = QString("Clear Project Design... ");
                    }
                    else {
                        msg = QString("Loading Project Design... [%1]").arg(prjPath);
                    }
                    emit AwmSignal::GetInst()->signalLogApp(msg);

                    // Run the search operations in a background thread
                    QFuture<void> future = QtConcurrent::run([this](QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler) {
                        if (!AwmAppLifecycle::IsApplicationShuttingDown())
                        {
                            projectDesignHandler->SearchForIPXactFiles();
                        }
                        }, projectDesignHandler);

                    _reloadWatcherDesign->setFuture(future);
                    // signalProjectManualReloadDone will be emitted when finished via the watcher
                }
                else if (_ManualReloadChainsToProjectDone)
                {
                    // Changed: 24.08.2026 — No async Design load; finish Manual Reload chain.
                    // Changed: 09.09.2026 — Clear Prj-Design cache/model when project path is empty (Close).
                    emit AwmSignal::GetInst()->signalLogApp(QStringLiteral("Clear Project Design... "));
                    if (!AwmAppLifecycle::IsApplicationShuttingDown())
                    {
                        projectDesignHandler->SearchForIPXactFiles();
                    }
                    _ManualReloadChainsToProjectDone = false;
                    this->onProjectManualReloadDone();
                }
            }

            void Loader::slotProjectDesignManualReloadDone(bool bflag)
            {
                QString prjPath = AwmProperties::Inst()->Project_Default()->Dir();
                QString msg;
                if (prjPath.length() == 0) {
                    emit AwmSignal::GetInst()->signalLogApp("Clear Project Design...Done");
                }
                else {
                    emit AwmSignal::GetInst()->signalLogApp("Loading Project Design...Done");
                }

                // Changed: 24.08.2026 — Full Manual Reload ends here; Design-only reload keeps legacy behavior.
                if (_ManualReloadChainsToProjectDone)
                {
                    _ManualReloadChainsToProjectDone = false;
                    this->onProjectManualReloadDone();
                }
            }

			void Loader::slotProjectLibraryManualReloadRun()
			{
                if (AwmAppLifecycle::IsApplicationShuttingDown())
                {
                    return;
                }

                QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler = _ModelSet->ProjectLibraryHandler();

				// Check if a previous reload is still running
				if (_reloadWatcherLibrary->isRunning()) {
					return; // or wait for it to finish
				}

				QString prjPath = AwmProperties::Inst()->Project_Default()->Dir();
                // Changed: 09.09.2026 — Require non-empty path (QDir("") can look like cwd exists).
                if (!prjPath.isEmpty() && QDir(prjPath).exists()) {
                    QString msg = QString("Loading Project Library... [%1]").arg(prjPath);
                    emit AwmSignal::GetInst()->signalLogApp(msg);

                    // Run the search operations in a background thread
                    QFuture<void> future = QtConcurrent::run([this](QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler) {
                        if (!AwmAppLifecycle::IsApplicationShuttingDown())
                        {
                            projectLibraryHandler->SearchForIPXactFiles();
                        }
                        }, projectLibraryHandler);

                    _reloadWatcherLibrary->setFuture(future);
                    // Chains to Project Design via signalProjectLibraryManualReloadDone when finished.
                }
                else
                {
                    // Changed: 24.08.2026 — Library async skipped; chain to Design reload.
                    // Changed: 09.09.2026 — Clear Prj-Lib cache/model when project path is empty (Close).
                    emit AwmSignal::GetInst()->signalLogApp(QStringLiteral("Clear Project Library... "));
                    if (!AwmAppLifecycle::IsApplicationShuttingDown())
                    {
                        projectLibraryHandler->SearchForIPXactFiles();
                    }
                    emit this->signalProjectLibraryManualReloadDone(true);
                }
				
			}

			void Loader::slotProjectLibraryManualReloadDone(bool bflag)
			{
				QString prjPath = AwmProperties::Inst()->Project_Default()->Dir();
				QString msg;
				if (prjPath.length() == 0) {
					emit AwmSignal::GetInst()->signalLogApp("Clear Project Library...Done");
				}
				else {
					emit AwmSignal::GetInst()->signalLogApp("Loading Project Library...Done");
				}

				// Changed: 24.08.2026 — After Library reload, start Project Design reload (sequential).
				emit this->signalProjectDesignManualReloadRun();
			}

            // Changed: 17.09.2026 — Run removed (Provider Design Concurrent). Done still reloads tree.
            // Changed: 17.09.2026 — Skip full Design Manual Reload; UI Concurrent already
            // onAddVLNV via writeModelToFile. Python disk-only uses SearchForIPXactFiles(VLNV).
            void Loader::slotProjectNewDesignDone(bool bflag, const VLNV& vlnv)
            {
                if (!bflag || !vlnv.isValid())
                {
                    return;
                }

                QSharedPointer<AL_KactusAPI::ProjectDesignHandler> handler =
                    _ModelSet->ProjectDesignHandler();
                if (!handler)
                {
                    return;
                }

                // UI Concurrent NewDesign::Create already inserted cache + tree leaves.
                if (handler->contains(vlnv))
                {
                    return;
                }

                // Python CreateProjectDesign writes XMLs only; register that VLNV folder.
                handler->SearchForIPXactFiles(vlnv);
            }

            // Changed: 25.08.2026 — Pass socName into project create Behavior (V1 folder prefix).
            // Changed: 31.08.2026 — Factory::Create may return null if another job is running.
            // Changed: 04.09.2026 — Forward parentDir for custom New Project directory.
            // Changed: 09.09.2026 — Dismiss New Project Busy if create cannot start or fails.
            void Loader::slotProjectCreateRun(const QString& prjName, const QString& vendor, const QString& version, ECpuType cpuType, EProjectVersionType eProjectVersionType, const QString& socName, const QString& parentDir)
            {
                QSharedPointer<AL_Interface::BehaviorProject> behavior = AL_Behavior::Project::Factory::Create(prjName, vendor, version, cpuType, eProjectVersionType, socName, parentDir);
                if (!behavior)
                {
                    emit AwmSignal::GetInst()->signalLogError(
                        QStringLiteral("Project Create: another job is running; try again."));
                    // Changed: 09.09.2026 — MetroNewProjectDialog already showed Busy; dismiss it.
                    emit AwmSignal2::GetInst()->signalWindowBusyDialogHide();
                    return;
                }
                behavior->RunAsync();
            }

            // Changed: 04.09.2026 — Open the created project via prjPath from Create Behavior.
            // Changed: 09.09.2026 — Hide Busy on create failure (success waits for ManualReloadDone).
            // Changed: 11.09.2026 — WriteIfMissing Origin before setDir so Rebuild loads provenance.
            void Loader::slotProjectCreateDone(bool bFlag, const QString& prjName, const QString& vendor, const QString& version, EProjectVersionType eProjectVersionType, ECpuType cpuType, const QString& prjPath, const QString& socName)
            {
                if (bFlag)
                {
                    QString dirPrj = prjPath;
                    if (dirPrj.isEmpty())
                    {
                        dirPrj = AwmProperties::Inst()->getDir_AMagic_project(prjName);
                    }

                    // Ensure awm.project.json exists (Python Create / missed Create write).
                    const AL_Comm::Props::Project::Origin origin =
                        AL_Comm::Props::Project::Origin::MakeForNewFromSeed(
                            prjName, vendor, version, eProjectVersionType, cpuType, socName);
                    if (!AL_Comm::Props::Project::Origin::WriteIfMissing(dirPrj, origin))
                    {
                        emit AwmSignal::GetInst()->signalLogWork(
                            EWorkType::Project_Create,
                            ELogType::Warning,
                            QStringLiteral("Failed to write awm.project.json under %1").arg(dirPrj));
                    }

                    AwmProperties::Inst()->setDir_Project_Default(dirPrj);

                    // create conf file
                    QDate currentDate = QDate::currentDate();
                    QString iniFilePath = dirPrj + QStringLiteral("/" AWM_PROJECT_CONF_FILE_NAME);
                    QSettings settings(iniFilePath, QSettings::IniFormat);

                    settings.setValue("apr/valid", true);
                    settings.setValue("Project/name", QDir(dirPrj).dirName());
                    // Changed: 25.08.2026 — Persist CPU type so V1 models can special-case Custom (e.g. optional Makefile).
                    settings.setValue("Project/cpuType", AwmConst::Inst()->GetECpuTypeToString(cpuType));
                    settings.setValue("version/release", version);
                    settings.setValue("version/date", currentDate.toString("yyyyMMdd"));

                    emit AwmSignal2::GetInst()->signalProjectManualReloadRun();
                }
                else
                {
                    // Changed: 09.09.2026 — Create failed; no ManualReloadDone will Hide Busy.
                    emit AwmSignal2::GetInst()->signalWindowBusyDialogHide();
                }
            }

            void Loader::slotProjectRemove(const QString& removeProject)
            {
                if (removeProject.isEmpty())
                {
                    emit AwmSignal::GetInst()->signalLogError("Project Remove: no project path given.");
                    return;
                }

                if (!_ModelSet->ProjectListModel()->IsThisProjectExist(removeProject))
                {
                    emit AwmSignal::GetInst()->signalLogError("Project Remove: project not in list or invalid: " + removeProject);
                    return;
                }


                QDir prjDir(removeProject);
                if (!prjDir.exists())
                {
                    emit AwmSignal::GetInst()->signalLogError("Project Remove: folder does not exist: " + removeProject);
                    return;
                }

                emit AwmSignal::GetInst()->signalLogApp("Removing project: " + removeProject);
                if (!prjDir.removeRecursively())
                {
                    emit AwmSignal::GetInst()->signalLogError("Project Remove: failed to remove folder: " + removeProject);
                    return;
                }

                emit AwmSignal::GetInst()->signalLogApp("Project removed successfully.");
                _ModelSet->ProjectListModel()->UpdateData(AwmProperties::Inst()->getDir_AMagic_project());

                QString currentDefault = AwmProperties::Inst()->Project_Default()->Dir();
                if (QDir::cleanPath(currentDefault) == QDir::cleanPath(removeProject))
                {
                    AwmProperties::Inst()->setDir_Project_Default(QString());
                    emit AwmSignal2::GetInst()->signalProjectManualReloadRun();
                }
            }

		} //end of 'namespace Provider'
	} //end of 'namespace Project'
}//end of 'namespace AL_Model'
