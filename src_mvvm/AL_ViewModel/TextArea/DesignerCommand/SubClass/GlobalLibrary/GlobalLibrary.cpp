#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/GlobalLibrary/GlobalLibrary.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/GlobalLibrary/GlobalLibraryCreate.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/GlobalLibrary/GlobalLibraryComponentWizard.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/GlobalLibrary/GlobalLibraryList.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/GlobalLibrary/GlobalLibraryRemove.h>



namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            //-----
            // Function: GlobalLibrary::GlobalLibrary()
            // Changed: 02.10.2026 — Shell command name changed from library to glib.
            // Changed: 02.10.2026 — Class renamed from Library to GlobalLibrary.
            //-----
            GlobalLibrary::GlobalLibrary(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain) :
                Base("glib", "Library related command set.", tcl_Interp, Help())
            {
                _TCL_Interp = tcl_Interp;
                _ModelMain = modelMain;

                _GlobalLibraryHandler = modelMain->ModelGlobalLibrary()->GetGlobalLibraryHandler();
                _ProjectDesignHandler = modelMain->ModelProject()->GetProjectDesignHandler();
                _ProjectLibraryHandler = modelMain->ModelProject()->GetProjectLibraryHandler();
            }

            //-----
            // Function: GlobalLibrary::Help()
            // Changed: 02.10.2026 — Usage text uses the glib command name.
            // Changed: 02.10.2026 — Class renamed from Library to GlobalLibrary.
            // Changed: 02.10.2026 — Add glib component wizard usage line.
            // Changed: 17.09.2026 — Linux-style Usage help.
            //-----
            QString GlobalLibrary::Help()
            {
                // Changed: 05.10.2026 — User-facing help text uses "help COMMAND" instead of "COMMAND help".
                return QStringLiteral(
                    "Usage:\n"
                    "  glib list\n"
                    "  glib create VENDOR LIBRARY NAME VERSION\n"
                    "  glib remove VENDOR LIBRARY NAME VERSION\n"
                    "  glib component wizard -vendor=... -library=... -name=... -version=...\n"
                    "\n"
                    "Library related command set (Global Library).\n"
                    "Type \"help glib SUBCOMMAND\" for details.\n");
            }

            //-----
            // Function: GlobalLibrary::CmdProc()
            // Changed: 02.10.2026 — Error text refers to the glib command name.
            // Changed: 02.10.2026 — Dispatch types renamed to GlobalLibraryList,
            // GlobalLibraryCreate, and GlobalLibraryRemove.
            //-----
            QSharedPointer<ResponseR> GlobalLibrary::CmdProc(int argc, const char* argv[])
            {
                QSharedPointer<ResponseR> resR;
                QSharedPointer<ResponseW> resW(new ResponseW());

                int resultValue = TCL_ERROR;
                QString resultText = QString("[ ERROR ] | glib | Not intended error.\n"
                    "    : Something not intended action has been occurred.\n"
                    "    : Please contact support center.");

                if (argc >= 2)
                {
                    QSharedPointer<ResponseR> resR;
                    QSharedPointer<ResponseW> resW(new ResponseW());

                    QString commandType = QString::fromUtf8(argv[1]);

                    if (commandType == "help" || commandType == "?")
                    {
                        if (argc >= 3)
                        {
                            QString subCommandType = QString::fromUtf8(argv[2]);

                            if (subCommandType == "list")
                            {
                                QSharedPointer<LibraryCommand::GlobalLibraryList> _LibraryList = QSharedPointer<LibraryCommand::GlobalLibraryList>::create(_TCL_Interp, _ModelMain);

                                resultValue = TCL_OK;
                                resultText = _LibraryList->Help();
                            }
                            else if (subCommandType == "create")
                            {
                                QSharedPointer<LibraryCommand::GlobalLibraryCreate> _LibraryCreate = QSharedPointer<LibraryCommand::GlobalLibraryCreate>::create(_TCL_Interp, _ModelMain);

                                resultValue = TCL_OK;
                                resultText = _LibraryCreate->Help();
                            }
                            else if (subCommandType == "remove")
                            {
                                QSharedPointer<LibraryCommand::GlobalLibraryRemove> _LibraryRemove = QSharedPointer<LibraryCommand::GlobalLibraryRemove>::create(_TCL_Interp, _ModelMain);

                                resultValue = TCL_OK;
                                resultText = _LibraryRemove->Help();
                            }
                            else if (subCommandType == "component")
                            {
                                // Added: 02.10.2026 — Help for glib component wizard.
                                QSharedPointer<LibraryCommand::GlobalLibraryComponentWizard> componentWizard =
                                    QSharedPointer<LibraryCommand::GlobalLibraryComponentWizard>::create(_TCL_Interp, _ModelMain);

                                resultValue = TCL_OK;
                                resultText = componentWizard->Help();
                            }
                            else
                            {
                                resultValue = TCL_ERROR;
                                resultText = QString("[ ERROR ] | glib | Command error.\n"
                                    "    : No help for unknown command : %1\n"
                                    "    : Type \"help glib\" or \"? glib\" to get command information.").arg(commandType);
                            }
                        }
                        else
                        {
                            resultValue = TCL_OK;
                            resultText = Help();
                        }
                    }
                    else if (commandType == "list")
                    {
                        QSharedPointer<LibraryCommand::GlobalLibraryList> _LibraryList = QSharedPointer<LibraryCommand::GlobalLibraryList>::create(_TCL_Interp, _ModelMain);

                        _Result = _LibraryList->Execute(argc, argv);

                        resultValue = _Result.first;
                        resultText = _Result.second;
                    }
                    else if (commandType == "create")
                    {
                        QSharedPointer<LibraryCommand::GlobalLibraryCreate> _LibraryCreate = QSharedPointer<LibraryCommand::GlobalLibraryCreate>::create(_TCL_Interp, _ModelMain);

                        _Result = _LibraryCreate->Execute(argc, argv);

                        resultValue = _Result.first;
                        resultText = _Result.second;
                    }
                    else if (commandType == "remove")
                    {
                        QSharedPointer<LibraryCommand::GlobalLibraryRemove> _LibraryRemove = QSharedPointer<LibraryCommand::GlobalLibraryRemove>::create(_TCL_Interp, _ModelMain);

                        _Result = _LibraryRemove->Execute(argc, argv);

                        resultValue = _Result.first;
                        resultText = _Result.second;
                    }
                    else if (commandType == "component")
                    {
                        // Added: 02.10.2026 — Dispatch glib component wizard.
                        QSharedPointer<LibraryCommand::GlobalLibraryComponentWizard> componentWizard =
                            QSharedPointer<LibraryCommand::GlobalLibraryComponentWizard>::create(_TCL_Interp, _ModelMain);

                        _Result = componentWizard->Execute(argc, argv);

                        resultValue = _Result.first;
                        resultText = _Result.second;
                    }
                    else
                    {
                        resultValue = TCL_ERROR;
                        resultText = QString("[ ERROR ] | glib | Command error.\n"
                            "    : Unknown command : %1\n"
                            "    : Type \"help glib\" or \"? glib\" to get command information.").arg(commandType);
                    }
                }
                else
                {
                    resultValue = TCL_ERROR;
                    resultText = QString("[ ERROR ] | glib | Argument error.\n"
                        "    : Too few or many argument.\n"
                        "    : Type \"help glib\" or \"? glib\" to get command information.");
                }

                resW->SetValue(resultValue);
                resW->SetMsg(resultText);
                resR = QSharedPointer<ResponseR>(new ResponseR(resW));

                return resR;
            }

            //-----
            // Function: GlobalLibrary::CmdDeleteProc()
            // Changed: 02.10.2026 — Class renamed from Library to GlobalLibrary.
            //-----
            void GlobalLibrary::CmdDeleteProc()
            {

            }
        }
    }
}
