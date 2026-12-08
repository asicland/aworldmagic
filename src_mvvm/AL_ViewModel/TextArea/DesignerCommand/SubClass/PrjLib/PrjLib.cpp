#include <AL_ViewModel/BuildOptions.h>
#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/PrjLib/PrjLib.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/PrjLib/PrjLibRename.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/PrjLib/PrjLibCopy.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            //-----
            // Function: PrjLib::PrjLib()
            // Date: 05.11.2026
            // Register the Tcl command name prjlib. A leading # would be a Tcl comment.
            //-----
            PrjLib::PrjLib(Tcl_Interp* tclInterp, QSharedPointer<AL_Interface::ModelMain> modelMain)
                : Base(QStringLiteral("prjlib"), QStringLiteral("Project Library commands."), tclInterp, Help())
                , _TCL_Interp(tclInterp)
                , _ModelMain(modelMain)
            {
            }

            //-----
            // Function: PrjLib::Help()
            // Date: 05.11.2026
            // Top-level usage. Subcommand details are help prjlib rename and help prjlib copy.
            // Changed: 05.11.2026 — List prjlib copy beside rename.
            //-----
            QString PrjLib::Help()
            {
                return QStringLiteral(
                    "Usage:\n"
                    "  prjlib rename -cur-vlnv=vendor:library:name:version -new-vlnv=vendor:library:name:version\n"
                    "  prjlib copy -cur-vlnv=vendor:library:name:version -new-vlnv=vendor:library:name:version\n"
                    "\n"
                    "Project Library commands.\n"
                    "Type \"help prjlib rename\" or \"help prjlib copy\" for details.\n");
            }

            //-----
            // Function: PrjLib::CmdProc()
            // Date: 05.11.2026
            // Dispatch help and rename. Rename emits a signal and returns when the worker has been requested.
            // Changed: 05.11.2026 — Also dispatch prjlib copy. Copy returns when the worker has been requested.
            //-----
            QSharedPointer<ResponseR> PrjLib::CmdProc(int argc, const char* argv[])
            {
                QSharedPointer<ResponseW> resW(new ResponseW());
                int resultValue = TCL_ERROR;
                QString resultText = QStringLiteral("[ ERROR ] | prjlib | Not intended error.\n"
                    "    : Something not intended action has been occurred.\n"
                    "    : Please contact support center.");

                if (argc >= 2)
                {
                    QString const commandType = QString::fromUtf8(argv[1]);
                    if (commandType == QStringLiteral("help") || commandType == QStringLiteral("?"))
                    {
                        if (argc >= 3 && QString::fromUtf8(argv[2]) == QStringLiteral("rename"))
                        {
                            PrjLibCommand::PrjLibRename rename(_TCL_Interp, _ModelMain);
                            resultValue = TCL_OK;
                            resultText = rename.Help();
                        }
                        else if (argc >= 3 && QString::fromUtf8(argv[2]) == QStringLiteral("copy"))
                        {
                            PrjLibCommand::PrjLibCopy copy(_TCL_Interp, _ModelMain);
                            resultValue = TCL_OK;
                            resultText = copy.Help();
                        }
                        else
                        {
                            resultValue = TCL_OK;
                            resultText = Help();
                        }
                    }
                    else if (commandType == QStringLiteral("rename"))
                    {
                        PrjLibCommand::PrjLibRename rename(_TCL_Interp, _ModelMain);
                        QPair<int, QString> const result = rename.Execute(argc, argv);
                        resultValue = result.first;
                        resultText = result.second;
                    }
                    else if (commandType == QStringLiteral("copy"))
                    {
                        PrjLibCommand::PrjLibCopy copy(_TCL_Interp, _ModelMain);
                        QPair<int, QString> const result = copy.Execute(argc, argv);
                        resultValue = result.first;
                        resultText = result.second;
                    }
                    else
                    {
                        resultValue = TCL_ERROR;
                        resultText = QStringLiteral("[ ERROR ] | prjlib | Command error.\n"
                            "    : Unknown command : %1\n"
                            "    : Type \"help prjlib\" or \"? prjlib\" to get command information.").arg(commandType);
                    }
                }
                else
                {
                    resultValue = TCL_ERROR;
                    resultText = QStringLiteral("[ ERROR ] | prjlib | Argument error.\n"
                        "    : Too few or many argument.\n"
                        "    : Type \"help prjlib\" or \"? prjlib\" to get command information.");
                }

                resW->SetValue(resultValue);
                resW->SetMsg(resultText);
                return QSharedPointer<ResponseR>(new ResponseR(resW));
            }

            void PrjLib::CmdDeleteProc()
            {
            }
        }
    }
}
