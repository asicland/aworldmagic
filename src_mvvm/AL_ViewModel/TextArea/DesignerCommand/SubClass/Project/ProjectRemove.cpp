#include <AL_ViewModel/BuildOptions.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_ViewModel/TextArea/DesignerCommand/ArgParse.h>
#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Project/ProjectRemove.h>



namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace ProjectCommand
            {
                ProjectRemove::ProjectRemove()
                {

                }

                ProjectRemove::ProjectRemove(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain)
                {
                    //_TCL_Interp = tcl_Interp;
                    //_ModelMain = modelMain;

                    //_GlobalLibraryHandler = modelMain->GetModelGlobalLibrary()->GetGlobalLibraryHandler();
                    //_ProjectDesignHandler = modelMain->GetModelProject()->GetProjectDesignHandler();
                    //_ProjectLibraryHandler = modelMain->GetModelProject()->GetProjectLibraryHandler();
                }

                QString ProjectRemove::Help()
                {
                // Changed: 17.09.2026 — Linux-style Usage help.

                    QString helpText = QStringLiteral(
                        "Usage:\n"
                        "  project remove [io/ip] {Vendor} {Library} {Name} {Verison}\n"
                        "  project remove project {Project Name}\n"
                        "  project remove design {Vendor} {Library} {Name} {Verison}\n"
                        "\n"
                        "Remove selected file from Project.\n"
                        "This action will remove file from disk permanently.\n");

                    return helpText;
                }

                //-----
                // Function: ProjectRemove::Execute()
                // Changed: 17.09.2026 — Data args via ArgParse (-vlnv or -prjname).
                //-----
                QPair<int, QString> ProjectRemove::Execute(int argc, const char* argv[])
                {
                    int resultValue = TCL_ERROR;
                    QString resultText = QString("[ ERROR ] | Project - Remove | Not intended error.\n"
                        "    : Something not intended action has been occurred.\n"
                        "    : Please contact support center.");

                    if (argc == 2) {

                        emit AwmSignal2::GetInst()->signalWindowDialogProjectRemove();
                        resultValue = TCL_OK;
                        resultText = QString("[ SYSTEM ] | Project - Remove | Done.");
                    }
                    else if (argc >= 3)
                    {
                        QString subCommandType = QString::fromUtf8(argv[2]);

                        if (subCommandType == "io" || subCommandType == "ip" || subCommandType == "design")
                        {
                            static QSet<QString> const allowedKeys = {
                                QStringLiteral("vendor"),
                                QStringLiteral("library"),
                                QStringLiteral("name"),
                                QStringLiteral("version"),
                            };
                            DashParseResult const dash =
                                ArgParse::ParseDashKeyValues(argc, argv, 3, allowedKeys);
                            if (!dash.Ok)
                            {
                                return { TCL_ERROR, QStringLiteral("Project - Remove: %1").arg(dash.Error) };
                            }

                            QString const vendor = dash.Values.value(QStringLiteral("vendor")).trimmed();
                            QString const library = dash.Values.value(QStringLiteral("library")).trimmed();
                            QString const name = dash.Values.value(QStringLiteral("name")).trimmed();
                            QString const version = dash.Values.value(QStringLiteral("version")).trimmed();
                            if (vendor.isEmpty() || library.isEmpty() || name.isEmpty() || version.isEmpty())
                            {
                                return {
                                    TCL_ERROR,
                                    QStringLiteral(
                                        "[ ERROR ] | Project - Remove | Argument error.\n"
                                        "    : -vendor/-library/-name/-version are required.\n"
                                        "    : Type \"help project remove\" or \"? project remove\" to get command information.")
                                };
                            }

                            Q_UNUSED(vendor);
                            Q_UNUSED(library);
                            Q_UNUSED(name);
                            Q_UNUSED(version);

                            // NOTE : Run Project Remove function here
                            resultValue = TCL_OK;
                            if (subCommandType == "io")
                            {
                                resultText = QString("[ SYSTEM ] | Project - Remove | Done (I/O).");
                            }
                            else if (subCommandType == "ip")
                            {
                                resultText = QString("[ SYSTEM ] | Project - Remove | Done (IP).");
                            }
                            else
                            {
                                resultText = QString("[ SYSTEM ] | Project - Remove | Done (Design).");
                            }
                        }
                        else if (subCommandType == "project")
                        {
                            static QSet<QString> const allowedKeys = {
                                QStringLiteral("prjname"),
                                QStringLiteral("name"),
                            };
                            DashParseResult const dash =
                                ArgParse::ParseDashKeyValues(argc, argv, 3, allowedKeys);
                            if (!dash.Ok)
                            {
                                return { TCL_ERROR, QStringLiteral("Project - Remove: %1").arg(dash.Error) };
                            }

                            QString prjName = dash.Values.value(QStringLiteral("prjname")).trimmed();
                            if (prjName.isEmpty())
                            {
                                prjName = dash.Values.value(QStringLiteral("name")).trimmed();
                            }
                            if (prjName.isEmpty())
                            {
                                return {
                                    TCL_ERROR,
                                    QStringLiteral(
                                        "[ ERROR ] | Project - Remove | Argument error.\n"
                                        "    : -prjname= (or -name=) is required.\n"
                                        "    : Type \"help project remove\" or \"? project remove\" to get command information.")
                                };
                            }

                            Q_UNUSED(prjName);

                            // NOTE : Run Project Remove function here
                            resultValue = TCL_OK;
                            resultText = QString("[ SYSTEM ] | Project - Remove | Done (Project).");
                        }
                        else
                        {
                            resultValue = TCL_ERROR;
                            resultText = QString("[ ERROR ] | Project - Remove | Command error.\n"
                                "    : Unknown command : %1\n"
                                "    : Type \"help project remove\" or \"? project remove\" to get command information.").arg(subCommandType);
                        }
                    }
                    else
                    {
                        resultValue = TCL_ERROR;
                        resultText = QString("[ ERROR ] | Project - Remove | Argument error.\n"
                            "    : Too few or many argument.\n"
                            "    : Type \"help project remove\" or \"? project remove\" to get command information.");
                    }

                    return { resultValue, resultText };
                }
            }
        }
    }
}
