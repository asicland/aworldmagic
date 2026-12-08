#include <AL_Model/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Behavior/Factory.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_Model/Project/ModelSet.h>
#include <AL_Model/Project/Provider/Synthesis/generate_syn_list_f.h>

#include <AWorldMagicAPI/ProjectLibraryHandler.h>
#include <KactusAPI/ProjectDesignHandler.h>

#define eWorkType EWorkType::Synthesis_generate_syn_list_f

namespace AL_Model
{
	namespace Project
	{
		namespace Provider
		{
			namespace Synthesis
			{
				//-----
				// Function: generate_syn_list_f::generate_syn_list_f()
				// Date: 13.09.2026
				// Connect menu signal and FutureWatcher finished for demo flist reveal/open.
				//-----
				generate_syn_list_f::generate_syn_list_f(
					QSharedPointer<AL_Model::Project::ModelSet> modelSet,
					QObject* parent)
					: Base(modelSet, parent)
					, _FutureWatcher(new QFutureWatcher<QString>(this))
				{
					connect(AwmSignal2::GetInst(),
						&AwmSignal2::signalProjectDesignSynthesis_generate_syn_list_f,
						this,
						&generate_syn_list_f::slot_generate_syn_list_f);
					connect(_FutureWatcher.get(),
						&QFutureWatcher<QString>::finished,
						this,
						&generate_syn_list_f::slot_GenerateFinished);
				}

				//-----
				// Function: generate_syn_list_f::LogProjectDesignAndLibraryVlnvs()
				// Date: 13.09.2026
				// Emit one Info line per Design / Library VLNV while preparing the demo flist.
				//-----
				void generate_syn_list_f::LogProjectDesignAndLibraryVlnvs()
				{
					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> designHandler =
						this->GetModelSet()->ProjectDesignHandler();
					if (designHandler)
					{
						emit AwmSignal::GetInst()->signalLogWork(
							eWorkType,
							ELogType::Info,
							QStringLiteral("=== Project Design VLNVs ==="));
						for (const VLNV& vlnv : designHandler->getAllVLNVs())
						{
							emit AwmSignal::GetInst()->signalLogWork(
								eWorkType,
								ELogType::Info,
								QStringLiteral("Design VLNV: %1").arg(vlnv.toString()));
						}
					}

					QSharedPointer<AL_AwmApi::ProjectLibraryHandler> libraryHandler =
						this->GetModelSet()->ProjectLibraryHandler();
					if (libraryHandler)
					{
						emit AwmSignal::GetInst()->signalLogWork(
							eWorkType,
							ELogType::Info,
							QStringLiteral("=== Project Library VLNVs ==="));
						for (const VLNV& vlnv : libraryHandler->getAllVLNVs())
						{
							emit AwmSignal::GetInst()->signalLogWork(
								eWorkType,
								ELogType::Info,
								QStringLiteral("Library VLNV: %1").arg(vlnv.toString()));
						}
					}
				}

				//-----
				// Function: generate_syn_list_f::slot_generate_syn_list_f()
				// Changed: 13.09.2026 — Demo only: write synthesis/f_list/system_rtl.f
				// (same algorithm as analyze/system_rtl.f; does not affect Run Synthesis).
				//-----
				void generate_syn_list_f::slot_generate_syn_list_f()
				{
					if (_FutureWatcher->isRunning())
					{
						emit AwmSignal::GetInst()->signalLogWork(
							eWorkType,
							ELogType::Warning,
							QStringLiteral("Generate Verilog List is already running."));
						return;
					}

					emit AwmSignal2::GetInst()->signalWindowBusyDialogShow(
						QStringLiteral("Generate Verilog List"),
						QStringLiteral("Building demo flist (synthesis/f_list)..."));

					LogProjectDesignAndLibraryVlnvs();

					const QString demoPath =
						AwmProperties::Inst()->Project_Default_awm()->synthesis_f_list__system_rtl_f();
					const QString demoDir =
						AwmProperties::Inst()->Project_Default_awm()->synthesis_f_list();

					if (!QDir().mkpath(demoDir))
					{
						emit AwmSignal::GetInst()->signalLogWork(
							eWorkType,
							ELogType::Error,
							QStringLiteral("Cannot create demo flist folder: %1").arg(demoDir));
						emit AwmSignal2::GetInst()->signalWindowBusyDialogHide();
						return;
					}

					emit AwmSignal::GetInst()->signalLogWork(
						eWorkType,
						ELogType::Info,
						QStringLiteral(
							"Demo Generate Verilog List → %1 "
							"(does not affect Run Synthesis / analyze/system_rtl.f).")
							.arg(demoPath));

					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> designHandler =
						this->GetModelSet()->ProjectDesignHandler();
					QSharedPointer<AL_AwmApi::ProjectLibraryHandler> libraryHandler =
						this->GetModelSet()->ProjectLibraryHandler();

					QFuture<QString> future = QtConcurrent::run(
						[designHandler, libraryHandler, demoPath]() -> QString
						{
							QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignComponent> chip =
								AL_Behavior::IPXact::Factory::ChipComponent(
									designHandler, libraryHandler);
							if (!chip || !chip->IsValid())
							{
								emit AwmSignal::GetInst()->signalLogWork(
									eWorkType,
									ELogType::Error,
									QStringLiteral(
										"Demo Generate Verilog List failed: invalid Chip component."));
								return QString();
							}

							// Same WriteVerilogListFile algorithm; local paths for editor.
							// Added: 13.09.2026
							chip->SynthesisGenerateVerilogList(demoPath, /*isRemote:*/ false);
							return demoPath;
						});

					_FutureWatcher->setFuture(future);
				}

				//-----
				// Function: generate_syn_list_f::slot_GenerateFinished()
				// Date: 13.09.2026
				// Hide Busy, reveal demo file in Prj-File, open built-in text editor.
				//-----
				void generate_syn_list_f::slot_GenerateFinished()
				{
					emit AwmSignal2::GetInst()->signalWindowBusyDialogHide();

					const QString demoPath = _FutureWatcher->result();
					if (demoPath.isEmpty() || !QFileInfo::exists(demoPath))
					{
						emit AwmSignal::GetInst()->signalLogWork(
							eWorkType,
							ELogType::Error,
							QStringLiteral("Demo Generate Verilog List did not produce a file."));
						return;
					}

					emit AwmSignal::GetInst()->signalLogWork(
						eWorkType,
						ELogType::Info,
						QStringLiteral("Demo flist ready: %1").arg(demoPath));

					emit AwmSignal2::GetInst()->signalWindowActivateProjectFileTab();
					emit AwmSignal2::GetInst()->signalProjectFileRequestRevealPath(demoPath);
					emit AwmSignal::GetInst()->signalOpenTextEditor(demoPath, 0, 0);
				}
			}
		}
	}
}
