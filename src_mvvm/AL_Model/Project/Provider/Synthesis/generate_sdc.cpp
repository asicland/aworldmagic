#include <AL_Model/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/Props/RepoMacroPathResolve.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_Behavior/Sdc/IpSdcGenerator.h>
#include <AL_Model/Project/ModelSet.h>
#include <AL_Model/Project/Provider/Synthesis/generate_sdc.h>

#include <IPXACTModels/Component/Component.h>
#include <AWorldMagicAPI/ProjectLibraryHandler.h>

#define eWorkType EWorkType::Synthesis_GenerateSdc

namespace AL_Model
{
	namespace Project
	{
		namespace Provider
		{
			namespace Synthesis
			{
				namespace
				{
					// Same module keys as Python generate_sdc.py. Added: 13.09.2026
					const QStringList& SupportedModuleKeys()
					{
						static const QStringList keys = {
							QStringLiteral("alclgpio0100"),
							QStringLiteral("alcluart0100"),
							QStringLiteral("alcldma0100"),
							QStringLiteral("alclspi0100"),
							QStringLiteral("alclqspi0100"),
						};
						return keys;
					}
				}

				//-----
				// Function: generate_sdc::generate_sdc()
				// Date: 13.09.2026
				// Connect menu signal and FutureWatcher finished to UI completion.
				//-----
				generate_sdc::generate_sdc(
					QSharedPointer<AL_Model::Project::ModelSet> modelSet,
					QObject* parent)
					: Base(modelSet, parent)
					, _FutureWatcher(new QFutureWatcher<void>(this))
				{
					connect(AwmSignal2::GetInst(),
						&AwmSignal2::signalProjectDesignSynthesis_GenerateSdc,
						this,
						&generate_sdc::slot_GenerateSdc);
					connect(_FutureWatcher.get(),
						&QFutureWatcher<void>::finished,
						this,
						&generate_sdc::slot_GenerateSdcFinished);
				}

				//-----
				// Function: generate_sdc::MatchSupportedModuleKey()
				// Date: 13.09.2026
				// Lower-case contains match against the five supported IP keys.
				//-----
				QString generate_sdc::MatchSupportedModuleKey(const QString& haystack) const
				{
					const QString lower = haystack.toLower();
					for (const QString& key : SupportedModuleKeys())
					{
						if (lower.contains(key))
						{
							return key;
						}
					}
					return QString();
				}

				//-----
				// Function: generate_sdc::ResolveSdcAbsolutePath()
				// Date: 13.09.2026
				// Prefer $(REPO_*) expansion, else resolve relative to the component XML dir.
				//-----
				QString generate_sdc::ResolveSdcAbsolutePath(
					const QString& fileNameFromXml,
					const QString& componentXmlDir) const
				{
					if (fileNameFromXml.isEmpty())
					{
						return QString();
					}

					const QString macroAbs = AL_Comm::Props::ResolveRepoMacroFilePath(fileNameFromXml);
					if (!macroAbs.isEmpty())
					{
						return QDir::cleanPath(macroAbs);
					}

					const QFileInfo asFile(fileNameFromXml);
					if (asFile.isAbsolute())
					{
						return QDir::cleanPath(fileNameFromXml);
					}

					return QDir::cleanPath(QDir(componentXmlDir).filePath(fileNameFromXml));
				}

				//-----
				// Function: generate_sdc::CollectSupportedSdcJobs()
				// Date: 13.09.2026
				// Changed: 13.09.2026 — Drop const; Base::GetModelSet() is non-const.
				// Walk Project Library components; keep fileType SDC matching supported IPs.
				//-----
				QList<QPair<QString, QString>> generate_sdc::CollectSupportedSdcJobs()
				{
					QList<QPair<QString, QString>> jobs;
					QSharedPointer<AL_AwmApi::ProjectLibraryHandler> handler =
						this->GetModelSet()->ProjectLibraryHandler();
					if (!handler)
					{
						return jobs;
					}

					// One output per module key (first match wins). Added: 13.09.2026
					QStringList seenKeys;

					for (const VLNV& vlnv : handler->getAllVLNVs())
					{
						if (vlnv.getType() != VLNV::COMPONENT)
						{
							continue;
						}

						QSharedPointer<AL_IPXACTModels::Document> doc = handler->getModel(vlnv);
						QSharedPointer<AL_IPXACTModels::Component> comp =
							doc.dynamicCast<AL_IPXACTModels::Component>();
						if (!comp)
						{
							continue;
						}

						const QString xmlPath = handler->getPath(vlnv);
						const QString xmlDir = QFileInfo(xmlPath).absolutePath();
						const QStringList sdcNames =
							comp->findFilesByFileType(QStringLiteral("SDC"));

						for (const QString& sdcName : sdcNames)
						{
							QString moduleKey = MatchSupportedModuleKey(sdcName);
							if (moduleKey.isEmpty())
							{
								moduleKey = MatchSupportedModuleKey(vlnv.getName());
							}
							if (moduleKey.isEmpty() || seenKeys.contains(moduleKey))
							{
								continue;
							}

							const QString absPath = ResolveSdcAbsolutePath(sdcName, xmlDir);
							if (absPath.isEmpty() || !QFileInfo::exists(absPath))
							{
								emit AwmSignal::GetInst()->signalLogWork(
									eWorkType,
									ELogType::Warning,
									QStringLiteral("Skip SDC (missing file): %1").arg(sdcName));
								continue;
							}

							seenKeys.append(moduleKey);
							jobs.append(qMakePair(moduleKey, absPath));
						}
					}

					return jobs;
				}

				//-----
				// Function: generate_sdc::CopyRoaTopSdcSeeds()
				// Date: 13.09.2026
				// Copy [SOC]_impl/sdc/ROA_TOP/*.sdc into demo synthesis/sdc; skip missing.
				//-----
				void generate_sdc::CopyRoaTopSdcSeeds(const QString& outDir) const
				{
					const QSharedPointer<AL_Comm::Props::Project::Default_impl const> impl =
						AwmProperties::Inst()->Project_Default_impl();
					if (!impl)
					{
						emit AwmSignal::GetInst()->signalLogWork(
							eWorkType,
							ELogType::Warning,
							QStringLiteral("Skip ROA_TOP SDC copy: Project_Default_impl is null."));
						return;
					}

					const QString roaTopDir = QDir(impl->Dir()).filePath(
						QStringLiteral("sdc") + QStringLiteral("/") + QStringLiteral("ROA_TOP"));

					struct SeedCopy
					{
						QString SourceName;
						QString DestName;
					};
					// ROA_TOP.sdc and CMU_TOP.sdc keep names. Added: 13.09.2026
					// Changed: 22.09.2026 — Drop ALA53_TOP.sdc rename (CA53 removed).
					const SeedCopy seeds[] = {
						{ QStringLiteral("ROA_TOP.sdc"), QStringLiteral("ROA_TOP.sdc") },
						{ QStringLiteral("CMU_TOP.sdc"), QStringLiteral("CMU_TOP.sdc") },
					};

					for (const SeedCopy& seed : seeds)
					{
						const QString srcAbs = QDir(roaTopDir).filePath(seed.SourceName);
						if (!QFileInfo::exists(srcAbs))
						{
							emit AwmSignal::GetInst()->signalLogWork(
								eWorkType,
								ELogType::Info,
								QStringLiteral("Skip ROA_TOP SDC (missing): %1").arg(srcAbs));
							continue;
						}

						const QString destAbs = QDir(outDir).filePath(seed.DestName);
						if (QFileInfo::exists(destAbs))
						{
							QFile::remove(destAbs);
						}

						if (QFile::copy(srcAbs, destAbs))
						{
							emit AwmSignal::GetInst()->signalLogWork(
								eWorkType,
								ELogType::Info,
								QStringLiteral("Copied ROA_TOP SDC: %1 → %2")
									.arg(srcAbs, destAbs));
						}
						else
						{
							emit AwmSignal::GetInst()->signalLogWork(
								eWorkType,
								ELogType::Error,
								QStringLiteral("Failed to copy ROA_TOP SDC: %1 → %2")
									.arg(srcAbs, destAbs));
						}
					}
				}

				//-----
				// Function: generate_sdc::slot_GenerateSdc()
				// Date: 13.09.2026
				// Changed: 13.09.2026 — Also copy ROA_TOP/CMU_TOP SDC seeds into demo folder;
				//   continue to reveal even when no IP Library SDC jobs exist.
				// Show Busy, collect jobs, run IpSdcGenerator on a worker thread (demo only).
				//-----
				void generate_sdc::slot_GenerateSdc()
				{
					if (_FutureWatcher->isRunning())
					{
						emit AwmSignal::GetInst()->signalLogWork(
							eWorkType,
							ELogType::Warning,
							QStringLiteral("Generate SDC is already running."));
						return;
					}

					emit AwmSignal2::GetInst()->signalWindowBusyDialogShow(
						QStringLiteral("Generate SDC"),
						QStringLiteral("Converting Project Library SDC files (demo)..."));

					const QList<QPair<QString, QString>> jobs = CollectSupportedSdcJobs();
					if (jobs.isEmpty())
					{
						emit AwmSignal::GetInst()->signalLogWork(
							eWorkType,
							ELogType::Warning,
							QStringLiteral(
								"No supported Project Library SDC files found "
								"(alclgpio/uart/dma/spi/qspi); still copying ROA_TOP seeds."));
					}

					const QString outDir =
						AwmProperties::Inst()->Project_Default_awm()->synthesis_sdc();
					if (!QDir().mkpath(outDir))
					{
						emit AwmSignal::GetInst()->signalLogWork(
							eWorkType,
							ELogType::Error,
							QStringLiteral("Cannot create demo SDC folder: %1").arg(outDir));
						emit AwmSignal2::GetInst()->signalWindowBusyDialogHide();
						return;
					}

					// Copy [SOC]_impl/sdc/ROA_TOP seeds before IP conversion. Added: 13.09.2026
					CopyRoaTopSdcSeeds(outDir);

					emit AwmSignal::GetInst()->signalLogWork(
						eWorkType,
						ELogType::Info,
						QStringLiteral(
							"Demo Generate SDC: %1 file(s) → %2 "
							"(does not affect Run Synthesis).")
							.arg(jobs.size())
							.arg(outDir));

					QFuture<void> future = QtConcurrent::run(
						[jobs, outDir]()
						{
							for (const QPair<QString, QString>& job : jobs)
							{
								const QString& moduleKey = job.first;
								const QString& originAbs = job.second;
								const QString outAbs =
									QDir(outDir).filePath(moduleKey + QStringLiteral(".sdc"));

								emit AwmSignal::GetInst()->signalLogWork(
									eWorkType,
									ELogType::Info,
									QStringLiteral("Starting demo SDC for %1 ← %2")
										.arg(moduleKey, originAbs));

								const AL_Behavior::Sdc::GenerateResult result =
									AL_Behavior::Sdc::IpSdcGenerator::Generate(originAbs, outAbs);

								for (const QString& line : result.InfoLines)
								{
									emit AwmSignal::GetInst()->signalLogWork(
										eWorkType, ELogType::Info, line);
								}

								if (result.Success)
								{
									emit AwmSignal::GetInst()->signalLogWork(
										eWorkType,
										ELogType::Info,
										QStringLiteral("Demo output: %1").arg(outAbs));
								}
								else
								{
									emit AwmSignal::GetInst()->signalLogWork(
										eWorkType,
										ELogType::Error,
										QStringLiteral("Generate SDC failed for %1: %2")
											.arg(moduleKey, result.ErrorMessage));
								}
							}
						});

					_FutureWatcher->setFuture(future);
				}

				//-----
				// Function: generate_sdc::slot_GenerateSdcFinished()
				// Date: 13.09.2026
				// Hide Busy, activate Prj-File tab, reveal demo synthesis/sdc folder.
				//-----
				void generate_sdc::slot_GenerateSdcFinished()
				{
					emit AwmSignal2::GetInst()->signalWindowBusyDialogHide();

					const QString outDir =
						AwmProperties::Inst()->Project_Default_awm()->synthesis_sdc();

					emit AwmSignal::GetInst()->signalLogWork(
						eWorkType,
						ELogType::Info,
						QStringLiteral("Generate SDC demo finished."));

					emit AwmSignal2::GetInst()->signalWindowActivateProjectFileTab();
					emit AwmSignal2::GetInst()->signalProjectFileRequestRevealPath(outDir);
				}
			}
		}
	}
}
