#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerCommand/ArgParse.h>
#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Project/ProjectGet.h>



namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace ProjectCommand
            {
                ProjectGet::ProjectGet()
                {

                }

                ProjectGet::ProjectGet(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain)
                {
                    //_TCL_Interp = tcl_Interp;
                    //_ModelMain = modelMain;

                    //_GlobalLibraryHandler = modelMain->GetModelGlobalLibrary()->GetGlobalLibraryHandler();
                    //_ProjectDesignHandler = modelMain->GetModelProject()->GetProjectDesignHandler();
                    //_ProjectLibraryHandler = modelMain->GetModelProject()->GetProjectLibraryHandler();
                }

                QString ProjectGet::Help()
                {
                // Changed: 17.09.2026 — Linux-style Usage help.

                    QString helpText = QStringLiteral(
                        "Usage:\n"
                        "  project get [io/ip] {Vendor} {Library} {Name} {Verison}\n"
                        "\n"
                        "Get Global Library file to Project Library.\n");

                    return helpText;
                }

                //-----
                // Function: ProjectGet::Execute()
                // Changed: 17.09.2026 — VLNV data via ArgParse -vendor/-library/-name/-version.
                //-----
                QPair<int, QString> ProjectGet::Execute(int argc, const char* argv[])
                {
                    int resultValue = TCL_ERROR;
                    QString resultText = QString("[ ERROR ] | Project - Get | Not intended error.\n"
                        "    : Something not intended action has been occurred.\n"
                        "    : Please contact support center.");

                    if (argc < 3)
                    {
                        resultValue = TCL_ERROR;
                        resultText = QString("[ ERROR ] | Project - Get | Argument error.\n"
                            "    : Too few or many argument.\n"
                            "    : Type \"help project get\" or \"? project get\" to get command information.");
                        return { resultValue, resultText };
                    }

                    QString subCommandType = QString::fromUtf8(argv[2]);
                    if (subCommandType != "io" && subCommandType != "ip")
                    {
                        resultValue = TCL_ERROR;
                        resultText = QString("[ ERROR ] | Project - Get | Command error.\n"
                            "    : Unknown command : %1\n"
                            "    : Type \"help project get\" or \"? project get\" to get command information.").arg(subCommandType);
                        return { resultValue, resultText };
                    }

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
                        return { TCL_ERROR, QStringLiteral("Project - Get: %1").arg(dash.Error) };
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
                                "[ ERROR ] | Project - Get | Argument error.\n"
                                "    : -vendor/-library/-name/-version are required.\n"
                                "    : Type \"help project get\" or \"? project get\" to get command information.")
                        };
                    }

                    Q_UNUSED(vendor);
                    Q_UNUSED(library);
                    Q_UNUSED(name);
                    Q_UNUSED(version);

                    // NOTE : Run Project Get function here
                    resultValue = TCL_OK;
                    resultText = (subCommandType == "io")
                        ? QString("[ SYSTEM ] | Project - Get | Done (I/O).")
                        : QString("[ SYSTEM ] | Project - Get | Done (IP).");

                    return { resultValue, resultText };
                }
            }
        }
    }
}
