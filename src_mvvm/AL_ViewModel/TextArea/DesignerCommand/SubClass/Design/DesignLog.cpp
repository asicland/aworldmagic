#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerCommand/ArgParse.h>
#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Design/DesignLog.h>

namespace AL_ViewModel
{
	namespace TextArea
	{
		namespace DesignerCommand
		{
			namespace DesignCommand
			{
				DesignLog::DesignLog()
				{
				}

				DesignLog::DesignLog(
					Tcl_Interp* tcl_Interp,
					QSharedPointer<AL_Interface::ModelMain> modelMain)
				{
					Q_UNUSED(tcl_Interp)
					Q_UNUSED(modelMain)
				}

				//-----
				// Function: DesignLog::Help()
				// Date: 05.10.2026
				// Usage for the dummy design log connection switch.
				//-----
				QString DesignLog::Help()
				{
					return QStringLiteral(
						"Usage:\n"
						"  design log -connection=on\n"
						"  design log -connection=off\n"
						"\n"
						"Request design-connection logging when a connection is selected.\n"
						"This command currently prints a dummy message only.\n"
						"Selecting a connection does not write design connection info yet.\n"
						"\n"
						"Examples:\n"
						"  design log -connection=on\n"
						"  design log -connection=off");
				}

				//-----
				// Function: DesignLog::Execute()
				// Date: 05.10.2026
				// Accept -connection=on|off and return a dummy shell message.
				//-----
				QPair<int, QString> DesignLog::Execute(int argc, const char* argv[])
				{
					if (argc < 3)
					{
						return {
							TCL_ERROR,
							QStringLiteral(
								"Design Log: -connection=on or -connection=off is required.\n"
								"Type \"help design log\" or \"? design log\".")
						};
					}

					static QSet<QString> const allowedKeys = {
						QStringLiteral("connection"),
					};
					DashParseResult const dash =
						ArgParse::ParseDashKeyValues(argc, argv, 2, allowedKeys);
					if (!dash.Ok)
					{
						return { TCL_ERROR, QStringLiteral("Design Log: %1").arg(dash.Error) };
					}

					// Connection switch text from -connection=. Added: 05.10.2026
					QString const connection = dash.Values.value(QStringLiteral("connection")).trimmed().toLower();
					if (connection != QStringLiteral("on") && connection != QStringLiteral("off"))
					{
						return {
							TCL_ERROR,
							QStringLiteral(
								"Design Log: -connection must be on or off.\n"
								"Type \"help design log\" or \"? design log\".")
						};
					}

					return {
						TCL_OK,
						QStringLiteral(
							"Design Log: connection logging requested %1. "
							"(dummy; selecting a connection does not write design connection info yet.)")
							.arg(connection)
					};
				}
			}
		}
	}
}
