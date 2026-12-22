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
				// Changed: 15.12.2026 — Connect GenerateVerilogList with chip VLNV and view.
				// Date: 13.09.2026
				// Connect menu signal and FutureWatcher finished for flist reveal/open.
				//-----
				generate_syn_list_f::generate_syn_list_f(
					QSharedPointer<AL_Model::Project::ModelSet> modelSet,
					QObject* parent)
					: Base(modelSet, parent)
					, _FutureWatcher(new QFutureWatcher<QString>(this))
				{
					connect(AwmSignal2::GetInst(),
						&AwmSignal2::signalProjectDesignSynthesisGenerateVerilogList,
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
				// Emit one Info line per Design / Library VLNV while preparing the flist.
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
				// Changed: 15.12.2026 — Chip VLNV/view FromView into awm_gen verilog list path.
				// Changed: 13.09.2026 — Demo only: write synthesis/f_list/system_rtl.f
				// (same algorithm as analyze/system_rtl.f; does not affect Run Synthesis).
				//-----
				void generate_syn_list_f::slot_generate_syn_list_f(
					const VLNV& chipVlnv,
					const QString& selectedView)
				{
					if (_FutureWatcher->isRunning())
					{
						emit AwmSignal::GetInst()->signalLogWork(
							eWorkType,
							ELogType::Warning,
							QStringLiteral("Generate Verilog List is already running."));
						return;
					}

					const QSharedPointer<AL_Sim::Config::Item::Synthesis> synthesis =
						this->GetModelSet()->SimulationSynthesisModel()->GetSimConfigSynthesis();
					const QString verilogListPath = synthesis.isNull()
						? QString()
						: synthesis->GetAwmGenFileVerilogListLocalPathFileName();
					if (synthesis.isNull() || verilogListPath.isEmpty())
					{
						emit AwmSignal::GetInst()->signalLogWork(
							eWorkType,
							ELogType::Error,
							QStringLiteral(
								"Generate Verilog List failed: synthesis.awm_gen_file_verilog_list was not resolved."));
						return;
					}

					const QString listDir = QFileInfo(verilogListPath).path();
					if (!listDir.isEmpty() && !QDir(listDir).exists())
					{
						if (!QDir().mkpath(listDir))
						{
							emit AwmSignal::GetInst()->signalLogWork(
								eWorkType,
								ELogType::Error,
								QStringLiteral("Cannot create Verilog list folder: %1").arg(listDir));
							return;
						}
					}

					emit AwmSignal2::GetInst()->signalWindowBusyDialogShow(
						QStringLiteral("Generate Verilog List"),
						QStringLiteral("Building synthesis Verilog list..."));

					LogProjectDesignAndLibraryVlnvs();

					emit AwmSignal::GetInst()->signalLogWork(
						eWorkType,
						ELogType::Info,
						QStringLiteral("Generate Verilog List → %1 (chip=%2 view=%3)")
							.arg(verilogListPath, chipVlnv.toString(), selectedView));

					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> designHandler =
						this->GetModelSet()->ProjectDesignHandler();
					QSharedPointer<AL_AwmApi::ProjectLibraryHandler> libraryHandler =
						this->GetModelSet()->ProjectLibraryHandler();
					const QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer =
						this->GetModelSet()->SimulationToolServerModel()->GetSimConfigToolServer();

					QFuture<QString> future = QtConcurrent::run(
						[designHandler, libraryHandler, toolServer, chipVlnv, selectedView, verilogListPath]() -> QString
						{
							QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignComponentChip> chip =
								AL_Behavior::IPXact::Factory::ChipComponent(
									designHandler, libraryHandler);
							if (!chip || !chip->IsValid())
							{
								emit AwmSignal::GetInst()->signalLogWork(
									eWorkType,
									ELogType::Error,
									QStringLiteral(
										"Generate Verilog List failed: invalid Chip component."));
								return QString();
							}

							QString listError;
							if (!chip->SynthesisGenerateVerilogListFromView(
									chipVlnv,
									selectedView,
									verilogListPath,
									toolServer,
									&listError))
							{
								emit AwmSignal::GetInst()->signalLogWork(
									eWorkType,
									ELogType::Error,
									QStringLiteral("Generate Verilog List failed: %1")
										.arg(listError.isEmpty() ? verilogListPath : listError));
								return QString();
							}

							return verilogListPath;
						});

					_FutureWatcher->setFuture(future);
				}

				//-----
				// Function: generate_syn_list_f::slot_GenerateFinished()
				// Changed: 15.12.2026 — Reveal awm_gen verilog list instead of demo f_list path.
				// Date: 13.09.2026
				// Hide Busy, reveal file in Prj-File, open built-in text editor.
				//-----
				void generate_syn_list_f::slot_GenerateFinished()
				{
					emit AwmSignal2::GetInst()->signalWindowBusyDialogHide();

					const QString listPath = _FutureWatcher->result();
					if (listPath.isEmpty() || !QFileInfo::exists(listPath))
					{
						emit AwmSignal::GetInst()->signalLogWork(
							eWorkType,
							ELogType::Error,
							QStringLiteral("Generate Verilog List did not produce a file."));
						return;
					}

					emit AwmSignal::GetInst()->signalLogWork(
						eWorkType,
						ELogType::Info,
						QStringLiteral("Verilog list ready: %1").arg(listPath));

					emit AwmSignal2::GetInst()->signalWindowActivateProjectFileTab();
					emit AwmSignal2::GetInst()->signalProjectFileRequestRevealPath(listPath);
					emit AwmSignal::GetInst()->signalOpenTextEditor(listPath, 0, 0);
				}
			}
		}
	}
}
