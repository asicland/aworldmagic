#include <AL_ViewModel/BuildOptions.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/Validation/Design/Create.h>

#include <AL_ViewModel/TextArea/DesignerCommand/ArgParse.h>
#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Design/DesignCreate.h>

namespace AL_ViewModel
{
	namespace TextArea
	{
		namespace DesignerCommand
		{
			namespace DesignCommand
			{
				namespace
				{
					using AL_Comm::Validation::Design::Create;
					using AL_Comm::Validation::Design::CreateError;
					using AL_Comm::Validation::Design::CreateInput;

					//! True when Project_Default Dir is non-empty. Added: 17.09.2026
					bool IsProjectOpen()
					{
						auto prj = AwmProperties::Inst()->Project_Default();
						return prj && !prj->Dir().trimmed().isEmpty();
					}
				}

				DesignCreate::DesignCreate()
				{
				}

				DesignCreate::DesignCreate(
					Tcl_Interp* tcl_Interp,
					QSharedPointer<AL_Interface::ModelMain> modelMain)
				{
					Q_UNUSED(tcl_Interp)
					Q_UNUSED(modelMain)
				}

				//-----
				// Function: DesignCreate::Help()
				// Changed: 22.10.2026 — Library help lists subplat0 and subplat1.
				// Date: 17.09.2026
				// Linux-style Usage for design create.
				//-----
				QString DesignCreate::Help()
				{
					return QStringLiteral(
						"Usage:\n"
						"  design create\n"
						"  design create -vendor=VENDOR -library=LIB -name=NAME -version=VER\n"
						"\n"
						"With no options, opens the New Design dialog (project must be open).\n"
						"With options, validates arguments and emits signalProjectNewDesignRun.\n"
						"Library must be system, chip, platform, subplat0, or subplat1.\n"
						"Unlike project create, signals are not sent when no project is open.\n"
						"\n"
						"Examples:\n"
						"  design create\n"
						"  design create -vendor=asicland -library=platform -name=my_design -version=1.0");
				}

				//-----
				// Function: DesignCreate::Execute()
				// Date: 17.09.2026
				// Open dialog or -key=value create via Validation::Design::Create.
				// Project closed → TCL_ERROR, no signal.
				//-----
				QPair<int, QString> DesignCreate::Execute(int argc, const char* argv[])
				{
					if (argc == 2)
					{
						if (!IsProjectOpen())
						{
							return {
								TCL_ERROR,
								QStringLiteral("Design Create: no project is open.")
							};
						}
						emit AwmSignal2::GetInst()->signalWindowDialogProjectNewDesign(VLNV());
						return {
							TCL_OK,
							QStringLiteral("Design Create: New Design dialog signal sent.")
						};
					}

					if (argc < 3)
					{
						return {
							TCL_ERROR,
							QStringLiteral(
								"Design Create: too few or many arguments.\n"
								"Type \"help design create\" or \"? design create\".")
						};
					}

					static QSet<QString> const allowedKeys = {
						QStringLiteral("vendor"),
						QStringLiteral("library"),
						QStringLiteral("name"),
						QStringLiteral("version"),
					};
					DashParseResult const dash =
						ArgParse::ParseDashKeyValues(argc, argv, 2, allowedKeys);
					if (!dash.Ok)
					{
						return { TCL_ERROR, QStringLiteral("Design Create: %1").arg(dash.Error) };
					}

					CreateInput input;
					input.Vendor = dash.Values.value(QStringLiteral("vendor")).trimmed();
					input.Library = dash.Values.value(QStringLiteral("library")).trimmed();
					input.Name = dash.Values.value(QStringLiteral("name")).trimmed();
					input.Version = dash.Values.value(QStringLiteral("version")).trimmed();
					input.CheckOccupied = true;
					input.CheckProjectOpen = true;

					CreateError const error = Create::Validate(input);
					if (error != CreateError::None)
					{
						return {
							TCL_ERROR,
							QStringLiteral("Design Create: %1").arg(Create::Message(error))
						};
					}

					VLNV const vlnv = Create::BuildComponentVlnv(input);
					emit AwmSignal2::GetInst()->signalProjectNewDesignRun(vlnv);

					QString resultText = QStringLiteral(
						"Design Create signal sent (signalProjectNewDesignRun).\n"
						"  -vendor=%1\n"
						"  -library=%2\n"
						"  -name=%3\n"
						"  -version=%4")
						.arg(vlnv.getVendor(),
							vlnv.getLibrary(),
							vlnv.getName(),
							vlnv.getVersion());

					return { TCL_OK, resultText };
				}
			}
		}
	}
}
