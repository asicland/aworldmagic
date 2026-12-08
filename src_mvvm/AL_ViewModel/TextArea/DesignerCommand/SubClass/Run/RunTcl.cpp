#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerCommand/ArgParse.h>
#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Run/RunTcl.h>



namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace RunCommand
            {
                RunTcl::RunTcl()
                {

                }

                RunTcl::RunTcl(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain)
                {
                    _TCL_Interp = tcl_Interp;
                    //_ModelMain = modelMain;

                    //_GlobalLibraryHandler = modelMain->GetModelGlobalLibrary()->GetGlobalLibraryHandler();
                    //_ProjectDesignHandler = modelMain->GetModelProject()->GetProjectDesignHandler();
                    //_ProjectLibraryHandler = modelMain->GetModelProject()->GetProjectLibraryHandler();
                }

                QString RunTcl::Help()
                {
                // Changed: 17.09.2026 — Linux-style Usage help.

                    QString helpText = QStringLiteral(
                        "Usage:\n"
                        "  run tcl {Tcl File Path}\n"
                        "\n"
                        "Run Tcl Script file.\n");

                    return helpText;
                }

                //-----
                // Function: RunTcl::Execute()
                // Changed: 17.09.2026 — Tcl path via ArgParse -file=.
                //-----
                QPair<int, QString> RunTcl::Execute(int argc, const char* argv[])
                {
                    int resultValue = TCL_ERROR;
                    QString resultText = QString("[ ERROR ] | Run - Tcl | Not intended error.\n"
                        "    : Something not intended action has been occurred.\n"
                        "    : Please contact support center.");

                    if (argc < 3)
                    {
                        resultValue = TCL_ERROR;
                        resultText = QString("[ ERROR ] | Run - Tcl | Argument error.\n"
                            "    : Too few or many argument.\n"
                            "    : Type \"help run tcl\" or \"? run tcl\" to get command information.");
                        return { resultValue, resultText };
                    }

                    static QSet<QString> const allowedKeys = {
                        QStringLiteral("file"),
                    };
                    DashParseResult const dash =
                        ArgParse::ParseDashKeyValues(argc, argv, 2, allowedKeys);
                    if (!dash.Ok)
                    {
                        return { TCL_ERROR, QStringLiteral("Run - Tcl: %1").arg(dash.Error) };
                    }

                    QString const subcommandTcl =
                        dash.Values.value(QStringLiteral("file")).trimmed();
                    if (subcommandTcl.isEmpty())
                    {
                        return {
                            TCL_ERROR,
                            QStringLiteral(
                                "[ ERROR ] | Run - Tcl | Argument error.\n"
                                "    : -file is required.\n"
                                "    : Type \"help run tcl\" or \"? run tcl\" to get command information.")
                        };
                    }

                    if (QFile::exists(subcommandTcl))
                    {
                        Tcl_EvalFile(_TCL_Interp, subcommandTcl.toStdString().c_str());
                        const char* result = Tcl_GetStringResult(_TCL_Interp);

                        resultValue = TCL_OK;
                        resultText = QString::fromUtf8(result);
                        resultText += QString("\n[ SYSTEM ] | Run - Tcl | Done.");
                    }
                    else
                    {
                        resultValue = TCL_ERROR;
                        resultText = QString("[ ERROR ] | Run - Tcl | File error.\n"
                            "    : File not found.");
                    }

                    return { resultValue, resultText };
                }
            }
        }
    }
}
