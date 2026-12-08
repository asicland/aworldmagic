#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerCommand/ArgParse.h>
#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/GlobalLibrary/GlobalLibraryRemove.h>



namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace LibraryCommand
            {
                //-----
                // Function: GlobalLibraryRemove::GlobalLibraryRemove()
                // Changed: 02.10.2026 — Class renamed from LibraryRemove to GlobalLibraryRemove.
                //-----
                GlobalLibraryRemove::GlobalLibraryRemove()
                {

                }

                //-----
                // Function: GlobalLibraryRemove::GlobalLibraryRemove()
                // Changed: 02.10.2026 — Class renamed from LibraryRemove to GlobalLibraryRemove.
                //-----
                GlobalLibraryRemove::GlobalLibraryRemove(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain)
                {
                    //_TCL_Interp = tcl_Interp;
                    //_ModelMain = modelMain;

                    //_GlobalLibraryHandler = modelMain->GetModelGlobalLibrary()->GetGlobalLibraryHandler();
                    //_ProjectDesignHandler = modelMain->GetModelProject()->GetProjectDesignHandler();
                    //_ProjectLibraryHandler = modelMain->GetModelProject()->GetProjectLibraryHandler();
                }

                //-----
                // Function: GlobalLibraryRemove::Help()
                // Changed: 02.10.2026 — Usage text uses the glib command name.
                // Changed: 02.10.2026 — Class renamed from LibraryRemove to GlobalLibraryRemove.
                // Changed: 17.09.2026 — Linux-style Usage help.
                //-----
                QString GlobalLibraryRemove::Help()
                {
                    QString helpText = QStringLiteral(
                        "Usage:\n"
                        "  glib remove [io/ip] {Vendor} {Library} {Name} {Verison}\n"
                        "\n"
                        "Remove selected file from Global Library.\n");

                    return helpText;
                }

                //-----
                // Function: GlobalLibraryRemove::Execute()
                // Changed: 02.10.2026 — Error text refers to the glib command name.
                // Changed: 02.10.2026 — Class renamed from LibraryRemove to GlobalLibraryRemove.
                // Changed: 17.09.2026 — VLNV data via ArgParse -vendor/-library/-name/-version.
                //-----
                QPair<int, QString> GlobalLibraryRemove::Execute(int argc, const char* argv[])
                {
                    int resultValue = TCL_ERROR;
                    QString resultText = QString("[ ERROR ] | glib - Remove | Not intended error.\n"
                        "    : Something not intended action has been occurred.\n"
                        "    : Please contact support center.");

                    if (argc < 3)
                    {
                        resultValue = TCL_ERROR;
                        resultText = QString("[ ERROR ] | glib - Remove | Argument error.\n"
                            "    : Too few or many argument.\n"
                            "    : Type \"help glib remove\" or \"? glib remove\" to get command information.");
                        return { resultValue, resultText };
                    }

                    QString subCommandType = QString::fromUtf8(argv[2]);
                    if (subCommandType != "io" && subCommandType != "ip")
                    {
                        resultValue = TCL_ERROR;
                        resultText = QString("[ ERROR ] | glib - Remove | Command error.\n"
                            "    : Unknown command : %1\n"
                            "    : Type \"help glib remove\" or \"? glib remove\" to get command information.").arg(subCommandType);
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
                        return { TCL_ERROR, QStringLiteral("glib - Remove: %1").arg(dash.Error) };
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
                                "[ ERROR ] | glib - Remove | Argument error.\n"
                                "    : -vendor/-library/-name/-version are required.\n"
                                "    : Type \"help glib remove\" or \"? glib remove\" to get command information.")
                        };
                    }

                    Q_UNUSED(vendor);
                    Q_UNUSED(library);
                    Q_UNUSED(name);
                    Q_UNUSED(version);

                    // NOTE : Run Library Remove function here
                    // NOTE : Run Library Remove function here
                    // NOTE : Run Library Remove function here

                    resultValue = TCL_OK;
                    resultText = (subCommandType == "io")
                        ? QString("[ SYSTEM ] | glib - Remove | Done (I/O).")
                        : QString("[ SYSTEM ] | glib - Remove | Done (IP).");

                    return { resultValue, resultText };
                }
            }
        }
    }
}
