#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Design/DesignCmd.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Design/DesignCreate.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Design/DesignLog.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Design/DesignViewsDisplay.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Design/DesignViewsFiles.h>

namespace AL_ViewModel
{
	namespace TextArea
	{
		namespace DesignerCommand
		{
			//-----
			// Function: Design::Design()
			// Date: 17.09.2026
			// Register top-level design command set.
			//-----
			Design::Design(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain) :
				// Changed: 05.10.2026 — User-facing help text uses "help COMMAND" instead of "COMMAND help".
				Base(QStringLiteral("design"), QStringLiteral("Design related command set."), tcl_Interp, Help())
			{
				_TCL_Interp = tcl_Interp;
				_ModelMain = modelMain;
			}

			//-----
			// Function: Design::Help()
			// Changed: 12.10.2026 — List design views files in the top-level usage.
			// Changed: 12.10.2026 — List design views display in the top-level usage.
			// Changed: 05.10.2026 — List design log -connection=on|off in the top-level usage.
			// Date: 17.09.2026
			//-----
			QString Design::Help()
			{
				return QStringLiteral(
					"Usage:\n"
					"  design create\n"
					"  design create -vendor=... -library=... -name=... -version=...\n"
					"  design log -connection=on|off\n"
					"  design views display -vendor=... -library=... -name=... -version=... [-recursive]\n"
					"  design views files -vendor=... -library=... -name=... -version=... -view_name=... [-recursive]\n"
					"\n"
					"Design related command set.\n"
					"Type \"help design SUBCOMMAND\" for details (e.g. help design create).\n"
					"Requires an open project (unlike project create).\n");
			}

			//-----
			// Function: Design::CmdProc()
			// Changed: 12.10.2026 — Dispatch design views files and its help.
			// Changed: 12.10.2026 — Dispatch design views display and its help.
			// Changed: 05.10.2026 — Dispatch design log and help design log.
			// Date: 17.09.2026
			// Dispatch design create / help.
			//-----
			QSharedPointer<ResponseR> Design::CmdProc(int argc, const char* argv[])
			{
				QSharedPointer<ResponseR> resR;
				QSharedPointer<ResponseW> resW(new ResponseW());

				int resultValue = TCL_ERROR;
				QString resultText = QStringLiteral(
					"[ ERROR ] | Design | Not intended error.\n"
					"    : Something not intended action has been occurred.\n"
					"    : Please contact support center.");

				if (argc >= 2)
				{
					QString commandType = QString::fromUtf8(argv[1]);

					if (commandType == QStringLiteral("help") || commandType == QStringLiteral("?"))
					{
						if (argc >= 3)
						{
							QString subCommandType = QString::fromUtf8(argv[2]);
							if (subCommandType == QStringLiteral("create"))
							{
								QSharedPointer<DesignCommand::DesignCreate> designCreate =
									QSharedPointer<DesignCommand::DesignCreate>::create(_TCL_Interp, _ModelMain);
								resultValue = TCL_OK;
								resultText = designCreate->Help();
							}
							else if (subCommandType == QStringLiteral("log"))
							{
								QSharedPointer<DesignCommand::DesignLog> designLog =
									QSharedPointer<DesignCommand::DesignLog>::create(_TCL_Interp, _ModelMain);
								resultValue = TCL_OK;
								resultText = designLog->Help();
							}
							else if (subCommandType == QStringLiteral("views"))
							{
								QSharedPointer<DesignCommand::DesignViewsDisplay> designViews =
									QSharedPointer<DesignCommand::DesignViewsDisplay>::create(_TCL_Interp, _ModelMain);
								if (argc >= 4)
								{
									QString const viewsSubCommand = QString::fromUtf8(argv[3]);
									if (viewsSubCommand == QStringLiteral("display"))
									{
										resultValue = TCL_OK;
										resultText = designViews->Help();
									}
									else if (viewsSubCommand == QStringLiteral("files"))
									{
										QSharedPointer<DesignCommand::DesignViewsFiles> designViewsFiles =
											QSharedPointer<DesignCommand::DesignViewsFiles>::create(_TCL_Interp, _ModelMain);
										resultValue = TCL_OK;
										resultText = designViewsFiles->Help();
									}
									else
									{
										resultValue = TCL_ERROR;
										resultText = QStringLiteral(
											"[ ERROR ] | Design | Command error.\n"
											"    : No help for unknown command : %1\n"
											"    : Type \"help design views\" or \"? design views\" to get command information.")
											.arg(viewsSubCommand);
									}
								}
								else
								{
									resultValue = TCL_OK;
									resultText = designViews->ViewsHelp();
								}
							}
							else
							{
								resultValue = TCL_ERROR;
								resultText = QStringLiteral(
									"[ ERROR ] | Design | Command error.\n"
									"    : No help for unknown command : %1\n"
									"    : Type \"help design\" or \"? design\" to get command information.")
									.arg(subCommandType);
							}
						}
						else
						{
							resultValue = TCL_OK;
							resultText = Help();
						}
					}
					else if (commandType == QStringLiteral("create"))
					{
						QSharedPointer<DesignCommand::DesignCreate> designCreate =
							QSharedPointer<DesignCommand::DesignCreate>::create(_TCL_Interp, _ModelMain);
						_Result = designCreate->Execute(argc, argv);
						resultValue = _Result.first;
						resultText = _Result.second;
					}
					else if (commandType == QStringLiteral("log"))
					{
						QSharedPointer<DesignCommand::DesignLog> designLog =
							QSharedPointer<DesignCommand::DesignLog>::create(_TCL_Interp, _ModelMain);
						_Result = designLog->Execute(argc, argv);
						resultValue = _Result.first;
						resultText = _Result.second;
					}
					else if (commandType == QStringLiteral("views"))
					{
						QSharedPointer<DesignCommand::DesignViewsDisplay> designViews =
							QSharedPointer<DesignCommand::DesignViewsDisplay>::create(_TCL_Interp, _ModelMain);
						if (argc >= 3 && QString::fromUtf8(argv[2]) == QStringLiteral("display"))
						{
							_Result = designViews->Execute(argc, argv);
							resultValue = _Result.first;
							resultText = _Result.second;
						}
						else if (argc >= 3 && QString::fromUtf8(argv[2]) == QStringLiteral("files"))
						{
							QSharedPointer<DesignCommand::DesignViewsFiles> designViewsFiles =
								QSharedPointer<DesignCommand::DesignViewsFiles>::create(_TCL_Interp, _ModelMain);
							_Result = designViewsFiles->Execute(argc, argv);
							resultValue = _Result.first;
							resultText = _Result.second;
						}
						else if (argc == 2)
						{
							resultValue = TCL_OK;
							resultText = designViews->ViewsHelp();
						}
						else
						{
							resultValue = TCL_ERROR;
							resultText = QStringLiteral(
								"[ ERROR ] | Design | Command error.\n"
								"    : Unknown command : %1\n"
								"    : Type \"help design views\" or \"? design views\" to get command information.")
								.arg(QString::fromUtf8(argv[2]));
						}
					}
					else
					{
						resultValue = TCL_ERROR;
						resultText = QStringLiteral(
							"[ ERROR ] | Design | Command error.\n"
							"    : Unknown command : %1\n"
							"    : Type \"help design\" or \"? design\" to get command information.")
							.arg(commandType);
					}
				}
				else
				{
					resultValue = TCL_OK;
					resultText = Help();
				}

				resW->SetValue(resultValue);
				resW->SetMsg(resultText);
				resR = QSharedPointer<ResponseR>(new ResponseR(resW));
				return resR;
			}

			void Design::CmdDeleteProc()
			{
			}
		}
	}
}
