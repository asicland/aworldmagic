#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Project/Project.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Project/ProjectClose.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Project/ProjectComponentWizard.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Project/ProjectCreate.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Project/ProjectDesignNew.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Project/ProjectExport.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Project/ProjectGet.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Project/ProjectImport.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Project/ProjectList.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Project/ProjectOpen.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Project/ProjectRemove.h>



namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            Project::Project(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain) :
                Base("project", "Project related command set.", tcl_Interp, Help())
            {
                _TCL_Interp = tcl_Interp;
                _ModelMain = modelMain;

                _GlobalLibraryHandler = modelMain->ModelGlobalLibrary()->GetGlobalLibraryHandler();
                _ProjectDesignHandler = modelMain->ModelProject()->GetProjectDesignHandler();
                _ProjectLibraryHandler = modelMain->ModelProject()->GetProjectLibraryHandler();
            }

            QString Project::Help()
            {
                // Changed: 17.09.2026 — Linux-style Usage help.
                // Changed: 01.10.2026 — Add project component wizard usage line.
                // Changed: 05.10.2026 — User-facing help text uses "help COMMAND" instead of "COMMAND help".
                return QStringLiteral(
                    "Usage:\n"
                    "  project list\n"
                    "  project open\n"
                    "  project close\n"
                    "  project import\n"
                    "  project export\n"
                    "  project create\n"
                    "  project create -prjname=... -vendor=... -version=... -cputype=...\n"
                    "  project design new VENDOR LIBRARY NAME VERSION\n"
                    "  project component wizard -vendor=... -library=... -name=... -version=...\n"
                    "  project remove\n"
                    "  project get\n"
                    "\n"
                    "Project related command set.\n"
                    "Type \"help project SUBCOMMAND\" for details (e.g. help project create).\n");
            }

            QSharedPointer<ResponseR> Project::CmdProc(int argc, const char* argv[])
            {
                QSharedPointer<ResponseR> resR;
                QSharedPointer<ResponseW> resW(new ResponseW());

                int resultValue = TCL_ERROR;
                QString resultText = QString("[ ERROR ] | Project | Not intended error.\n"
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
                                QSharedPointer<ProjectCommand::ProjectList> _ProjectList = QSharedPointer<ProjectCommand::ProjectList>::create(_TCL_Interp, _ModelMain);

                                resultValue = TCL_OK;
                                resultText = _ProjectList->Help();
                            }
                            else if (subCommandType == "open")
                            {
                                QSharedPointer<ProjectCommand::ProjectOpen> _ProjectOpen = QSharedPointer<ProjectCommand::ProjectOpen>::create(_TCL_Interp, _ModelMain);

                                resultValue = TCL_OK;
                                resultText = _ProjectOpen->Help();
                            }
                            else if (subCommandType == "close")
                            {
                                QSharedPointer<ProjectCommand::ProjectClose> _ProjectClose = QSharedPointer<ProjectCommand::ProjectClose>::create(_TCL_Interp, _ModelMain);

                                resultValue = TCL_OK;
                                resultText = _ProjectClose->Help();
                            }
                            else if (subCommandType == "import")
                            {
                                QSharedPointer<ProjectCommand::ProjectImport> _ProjectImport = QSharedPointer<ProjectCommand::ProjectImport>::create(_TCL_Interp, _ModelMain);

                                resultValue = TCL_OK;
                                resultText = _ProjectImport->Help();
                            }
                            else if (subCommandType == "export")
                            {
                                QSharedPointer<ProjectCommand::ProjectExport> _ProjectExport = QSharedPointer<ProjectCommand::ProjectExport>::create(_TCL_Interp, _ModelMain);

                                resultValue = TCL_OK;
                                resultText = _ProjectExport->Help();
                            }
                            else if (subCommandType == "create")
                            {
                                QSharedPointer<ProjectCommand::ProjectCreate> _ProjectCreate = QSharedPointer<ProjectCommand::ProjectCreate>::create(_TCL_Interp, _ModelMain);

                                resultValue = TCL_OK;
                                resultText = _ProjectCreate->Help();
                            }
                            else if (subCommandType == "remove")
                            {
                                QSharedPointer<ProjectCommand::ProjectRemove> _ProjectRemove = QSharedPointer<ProjectCommand::ProjectRemove>::create(_TCL_Interp, _ModelMain);

                                resultValue = TCL_OK;
                                resultText = _ProjectRemove->Help();
                            }
                            else if (subCommandType == "get")
                            {
                                QSharedPointer<ProjectCommand::ProjectGet> _ProjectGet = QSharedPointer<ProjectCommand::ProjectGet>::create(_TCL_Interp, _ModelMain);

                                resultValue = TCL_OK;
                                resultText = _ProjectGet->Help();
                            }
                            else if (subCommandType == "design")
                            {
                                QSharedPointer<ProjectCommand::ProjectDesignNew> _ProjectDesignNew = QSharedPointer<ProjectCommand::ProjectDesignNew>::create(_TCL_Interp, _ModelMain);

                                resultValue = TCL_OK;
                                resultText = _ProjectDesignNew->Help();
                            }
                            else if (subCommandType == "component")
                            {
                                // Added: 01.10.2026 — Help for project component wizard.
                                QSharedPointer<ProjectCommand::ProjectComponentWizard> projectComponentWizard =
                                    QSharedPointer<ProjectCommand::ProjectComponentWizard>::create(_TCL_Interp, _ModelMain);

                                resultValue = TCL_OK;
                                resultText = projectComponentWizard->Help();
                            }
                            else
                            {
                                resultValue = TCL_ERROR;
                                resultText = QString("[ ERROR ] | Project | Command error.\n"
                                    "    : No help for unknown command : %1\n"
                                    "    : Type \"help project\" or \"? project\" to get command information.").arg(commandType);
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
                        QSharedPointer<ProjectCommand::ProjectList> _ProjectList = QSharedPointer<ProjectCommand::ProjectList>::create(_TCL_Interp, _ModelMain);

                        _Result = _ProjectList->Execute(argc, argv);

                        resultValue = _Result.first;
                        resultText = _Result.second;
                    }
                    else if (commandType == "open")
                    {
                        QSharedPointer<ProjectCommand::ProjectOpen> _ProjectOpen = QSharedPointer<ProjectCommand::ProjectOpen>::create(_TCL_Interp, _ModelMain);

                        _Result = _ProjectOpen->Execute(argc, argv);

                        resultValue = _Result.first;
                        resultText = _Result.second;
                    }
                    else if (commandType == "close")
                    {
                        QSharedPointer<ProjectCommand::ProjectClose> _ProjectClose = QSharedPointer<ProjectCommand::ProjectClose>::create(_TCL_Interp, _ModelMain);

                        _Result = _ProjectClose->Execute(argc, argv);

                        resultValue = _Result.first;
                        resultText = _Result.second;
                    }
                    else if (commandType == "import")
                    {
                        QSharedPointer<ProjectCommand::ProjectImport> _ProjectImport = QSharedPointer<ProjectCommand::ProjectImport>::create(_TCL_Interp, _ModelMain);

                        _Result = _ProjectImport->Execute(argc, argv);

                        resultValue = _Result.first;
                        resultText = _Result.second;
                    }
                    else if (commandType == "export")
                    {
                        QSharedPointer<ProjectCommand::ProjectExport> _ProjectExport = QSharedPointer<ProjectCommand::ProjectExport>::create(_TCL_Interp, _ModelMain);

                        _Result = _ProjectExport->Execute(argc, argv);

                        resultValue = _Result.first;
                        resultText = _Result.second;
                    }
                    else if (commandType == "create")
                    {
                        QSharedPointer<ProjectCommand::ProjectCreate> _ProjectCreate = QSharedPointer<ProjectCommand::ProjectCreate>::create(_TCL_Interp, _ModelMain);

                        _Result = _ProjectCreate->Execute(argc, argv);

                        resultValue = _Result.first;
                        resultText = _Result.second;
                    }
                    else if (commandType == "remove")
                    {
                        QSharedPointer<ProjectCommand::ProjectRemove> _ProjectRemove = QSharedPointer<ProjectCommand::ProjectRemove>::create(_TCL_Interp, _ModelMain);

                        _Result = _ProjectRemove->Execute(argc, argv);

                        resultValue = _Result.first;
                        resultText = _Result.second;
                    }
                    else if (commandType == "get")
                    {
                        QSharedPointer<ProjectCommand::ProjectGet> _ProjectGet = QSharedPointer<ProjectCommand::ProjectGet>::create(_TCL_Interp, _ModelMain);

                        _Result = _ProjectGet->Execute(argc, argv);

                        resultValue = _Result.first;
                        resultText = _Result.second;
                    }
                    else if (commandType == "design")
                    {
                        QSharedPointer<ProjectCommand::ProjectDesignNew> _ProjectDesignNew = QSharedPointer<ProjectCommand::ProjectDesignNew>::create(_TCL_Interp, _ModelMain);

                        _Result = _ProjectDesignNew->Execute(argc, argv);

                        resultValue = _Result.first;
                        resultText = _Result.second;
                    }
                    else if (commandType == "component")
                    {
                        // Added: 01.10.2026 — Dispatch project component wizard.
                        QSharedPointer<ProjectCommand::ProjectComponentWizard> projectComponentWizard =
                            QSharedPointer<ProjectCommand::ProjectComponentWizard>::create(_TCL_Interp, _ModelMain);

                        _Result = projectComponentWizard->Execute(argc, argv);

                        resultValue = _Result.first;
                        resultText = _Result.second;
                    }
                    else
                    {
                        resultValue = TCL_ERROR;
                        resultText = QString("[ ERROR ] | Project | Command error.\n"
                            "    : Unknown command : %1\n"
                            "    : Type \"help project\" or \"? project\" to get command information.").arg(commandType);
                    }
                }
                else
                {
                    resultValue = TCL_ERROR;
                    resultText = QString("[ ERROR ] | Project | Argument error.\n"
                        "    : Too few or many argument.\n"
                        "    : Type \"help project\" or \"? project\" to get command information.");
                }

                resW->SetValue(resultValue);
                resW->SetMsg(resultText);
                resR = QSharedPointer<ResponseR>(new ResponseR(resW));

                return resR;
            }

            void Project::CmdDeleteProc()
            {

            }
        }
    }
}
