#include <AL_ViewModel/BuildOptions.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Validation/Project/Create.h>

#include <AL_ViewModel/TextArea/DesignerCommand/ArgParse.h>
#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Project/ProjectCreate.h>

namespace AL_ViewModel
{
	namespace TextArea
	{
		namespace DesignerCommand
		{
			namespace ProjectCommand
			{
				namespace
				{
					using AL_Comm::Validation::Project::Create;
					using AL_Comm::Validation::Project::CreateError;
					using AL_Comm::Validation::Project::CreateInput;

					//-----
					// Function: ParseCpuTypeToken()
					// Date: 17.09.2026
					// Accept Dialog display names and lowercase shell tokens.
					//-----
					ECpuType ParseCpuTypeToken(QString const& token)
					{
						QString const t = token.trimmed();
						if (t.isEmpty())
						{
							return ECpuType::Unknown;
						}
						ECpuType fromDisplay = AwmConst::Inst()->GetECpuTypeFromString(t);
						if (fromDisplay != ECpuType::Unknown)
						{
							return fromDisplay;
						}
						QString const lower = t.toLower();
						if (lower == QStringLiteral("cm0"))
						{
							return ECpuType::CM0;
						}
						if (lower == QStringLiteral("cm3"))
						{
							return ECpuType::CM3;
						}
						if (lower == QStringLiteral("riscv") || lower == QStringLiteral("risc-v"))
						{
							return ECpuType::RISC_V;
						}
						if (lower == QStringLiteral("custom"))
						{
							return ECpuType::Custom;
						}
						return ECpuType::Unknown;
					}

					//-----
					// Function: ParseProjectVersionToken()
					// Date: 17.09.2026
					// Map 0/1/ver0/ver1 to index; empty -> -1.
					//-----
					int ParseProjectVersionToken(QString const& token)
					{
						QString const t = token.trimmed().toLower();
						if (t.isEmpty())
						{
							return -1;
						}
						if (t == QStringLiteral("0") || t == QStringLiteral("ver0"))
						{
							return 0;
						}
						if (t == QStringLiteral("1") || t == QStringLiteral("ver1"))
						{
							return 1;
						}
						return -1;
					}

					//-----
					// Function: TryCloseAllOpenDocuments()
					// Date: 17.09.2026
					// Same MainWindow probe as MetroNewProjectDialog before create.
					//-----
					bool TryCloseAllOpenDocuments()
					{
						auto tryInvoke = [](QWidget* w, bool* closedOut) -> bool
						{
							if (w == nullptr || w->metaObject() == nullptr)
							{
								return false;
							}
							if (w->metaObject()->indexOfMethod("TryCloseAllOpenDocuments()") < 0)
							{
								return false;
							}
							return QMetaObject::invokeMethod(
								w,
								"TryCloseAllOpenDocuments",
								Qt::DirectConnection,
								Q_RETURN_ARG(bool, *closedOut));
						};

						for (QWidget* tl : QApplication::topLevelWidgets())
						{
							bool closed = false;
							if (tryInvoke(tl, &closed))
							{
								return closed;
							}
						}
						return true;
					}

					struct ParsedCreateArgs
					{
						QString Name;
						QString Vendor;
						QString Version;
						QString Cpu;
						QString Soc;
						QString Parent;
						QString ProjectVersion;
						bool Ok = true;
						QString ErrorText;
					};

					//-----
					// Function: ParseDashArgs()
					// Date: 17.09.2026
					// Changed: 17.09.2026 — Keys: -prjname -vendor -version -cputype -soc
					//   -parent/-directory -prjver; removed -library.
					// Changed: 17.09.2026 — Delegate -key=value parsing to ArgParse SSOT.
					// Parse argv[2..] as -key=value (optional surrounding quotes on value).
					//-----
					ParsedCreateArgs ParseDashArgs(int argc, const char* argv[])
					{
						ParsedCreateArgs out;
						static QSet<QString> const allowedKeys = {
							QStringLiteral("prjname"),
							QStringLiteral("vendor"),
							QStringLiteral("version"),
							QStringLiteral("cputype"),
							QStringLiteral("soc"),
							QStringLiteral("parent"),
							QStringLiteral("directory"),
							QStringLiteral("prjver"),
						};

						DashParseResult const dash =
							ArgParse::ParseDashKeyValues(argc, argv, 2, allowedKeys);
						if (!dash.Ok)
						{
							out.Ok = false;
							out.ErrorText = QStringLiteral(
								"Project Create: %1")
								.arg(dash.Error);
							return out;
						}

						out.Name = dash.Values.value(QStringLiteral("prjname"));
						out.Vendor = dash.Values.value(QStringLiteral("vendor"));
						out.Version = dash.Values.value(QStringLiteral("version"));
						out.Cpu = dash.Values.value(QStringLiteral("cputype"));
						out.Soc = dash.Values.value(QStringLiteral("soc"));
						out.Parent = dash.Values.value(QStringLiteral("parent"));
						if (out.Parent.isEmpty())
						{
							out.Parent = dash.Values.value(QStringLiteral("directory"));
						}
						out.ProjectVersion = dash.Values.value(QStringLiteral("prjver"));
						return out;
					}
				} // namespace

				ProjectCreate::ProjectCreate()
				{
				}

				ProjectCreate::ProjectCreate(
					Tcl_Interp* tcl_Interp,
					QSharedPointer<AL_Interface::ModelMain> modelMain)
				{
					Q_UNUSED(tcl_Interp);
					Q_UNUSED(modelMain);
				}

				//-----
				// Function: ProjectCreate::Help()
				// Changed: 17.09.2026 — Document -key=value New Project create (Dialog parity).
				// Changed: 17.09.2026 — Keys -prjname -cputype -soc -prjver; drop -library.
				// Changed: 17.09.2026 — Linux-style Usage/Options help (no "Help | ..." banner).
				//-----
				QString ProjectCreate::Help()
				{
					return QStringLiteral(
						"Usage:\n"
						"  project create\n"
						"  project create -prjname=NAME -vendor=VENDOR -version=VER -cputype=CPU\n"
						"                 [-soc=SOC] [-parent=DIR] [-prjver=0|1]\n"
						"\n"
						"Create a new project (same rules as the New Project dialog).\n"
						"With no options, opens the New Project dialog.\n"
						"With options, validates arguments and emits signalProjectCreateRun.\n"
						"\n"
						"Options:\n"
						"  -prjname=NAME     Project folder name (required with options)\n"
						"  -vendor=VENDOR    Design vendor (required with options)\n"
						"  -version=VER      Design version (required with options)\n"
						"  -cputype=CPU      cm0|cm3|riscv|custom\n"
						"                    (also CM0|CM3|RISC-V|Custom)\n"
						"  -soc=SOC          SOC name (required when project version is Ver1)\n"
						"  -prjver=N         Project version: 0|1|ver0|ver1\n"
						"                    (forced for some CPU types)\n"
						"  -parent=DIR       Parent directory (default: AMagic/project)\n"
						"\n"
						"Notes:\n"
						"  -vendor=\"asicland\" and -vendor=asicland are equivalent.\n"
						"\n"
						"Examples:\n"
						"  project create\n"
						"  project create -prjname=MyPrj -vendor=asicland -version=1.0 \\\n"
						"                 -cputype=cm3 -prjver=1 -soc=soc");
				}

				//-----
				// Function: ProjectCreate::Execute()
				// Changed: 17.09.2026 — -key=value create via Validation::Project::Create;
				//   argc==2 still opens New Project dialog.
				//-----
				QPair<int, QString> ProjectCreate::Execute(int argc, const char* argv[])
				{
					if (argc == 2)
					{
						emit AwmSignal2::GetInst()->signalWindowDialogProjectNewProject();
						return {
							TCL_OK,
							QStringLiteral("Project Create: New Project dialog signal sent.")
						};
					}

					if (argc < 3)
					{
						return {
							TCL_ERROR,
							QStringLiteral(
								"Project Create: too few or many arguments.\n"
								"Type \"help project create\" or \"? project create\".")
						};
					}

					ParsedCreateArgs const parsed = ParseDashArgs(argc, argv);
					if (!parsed.Ok)
					{
						return { TCL_ERROR, parsed.ErrorText };
					}

					QString parentDir = parsed.Parent.trimmed();
					if (parentDir.isEmpty())
					{
						parentDir = Create::DefaultParentDirectory();
					}

					ECpuType const cpuType = ParseCpuTypeToken(parsed.Cpu);
					// Raw index so Validate can report CpuTypeVersionMismatch. Added: 17.09.2026
					int rawProjectVersionIndex = -1;
					if (!parsed.ProjectVersion.trimmed().isEmpty())
					{
						rawProjectVersionIndex =
							ParseProjectVersionToken(parsed.ProjectVersion);
						if (rawProjectVersionIndex < 0)
						{
							return {
								TCL_ERROR,
								QStringLiteral(
									"Project Create: invalid -prjver (use 0, 1, ver0, or ver1).")
							};
						}
					}

					CreateInput input;
					input.ParentDir = parentDir;
					input.ProjectName = parsed.Name.trimmed();
					input.SocName = parsed.Soc.trimmed();
					input.Vendor = parsed.Vendor.trimmed();
					input.DesignVersion = parsed.Version.trimmed();
					input.CpuType = cpuType;
					input.ProjectVersionIndex = rawProjectVersionIndex;
					input.CheckOccupied = true;

					CreateError const error = Create::Validate(input);
					if (error != CreateError::None)
					{
						int const resolvedForMsg =
							Create::ResolveProjectVersion(cpuType, rawProjectVersionIndex);
						QString pathArg;
						if (error == CreateError::ParentDirMissing)
						{
							pathArg = parentDir;
						}
						else if (error == CreateError::TemplateMissing)
						{
							pathArg = Create::ResolveTemplatePath(
								cpuType,
								Create::ToEProjectVersionType(resolvedForMsg));
						}
						return {
							TCL_ERROR,
							QStringLiteral("Project Create: %1")
								.arg(Create::Message(error, pathArg))
						};
					}

					int const projectVersionIndex =
						Create::ResolveProjectVersion(cpuType, rawProjectVersionIndex);

					if (!TryCloseAllOpenDocuments())
					{
						return {
							TCL_ERROR,
							QStringLiteral(
								"Project Create: open documents were not closed.")
						};
					}

					QString const socName =
						Create::NormalizeSocName(projectVersionIndex, parsed.Soc);
					EProjectVersionType const eVer =
						Create::ToEProjectVersionType(projectVersionIndex);

					emit AwmSignal2::GetInst()->signalWindowBusyDialogShow(
						QStringLiteral("New Project"),
						QStringLiteral("Creating project..."));

					QString const cleanedParent = QDir::cleanPath(parentDir);
					QString const cpuToken =
						AwmConst::Inst()->GetECpuTypeToPyArgString(cpuType);
					QString const prjVerToken = projectVersionIndex == 1
						? QStringLiteral("1")
						: QStringLiteral("0");

					emit AwmSignal2::GetInst()->signalProjectCreateRun(
						input.ProjectName,
						input.Vendor,
						input.DesignVersion,
						cpuType,
						eVer,
						socName,
						cleanedParent);

					// Changed: 17.09.2026 — Report signal emit (not create done) with args; drop [SYSTEM] prefix.
					QString resultText = QStringLiteral(
						"Project Create signal sent (signalProjectCreateRun).\n"
						"  -prjname=%1\n"
						"  -vendor=%2\n"
						"  -version=%3\n"
						"  -cputype=%4\n"
						"  -soc=%5\n"
						"  -prjver=%6\n"
						"  -parent=%7")
						.arg(input.ProjectName,
							input.Vendor,
							input.DesignVersion,
							cpuToken,
							socName,
							prjVerToken,
							cleanedParent);

					return { TCL_OK, resultText };
				}
			}
		}
	}
}
