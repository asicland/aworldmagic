#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerCommand/ArgParse.h>
#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Run/RunFPGA.h>



namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace RunCommand
            {
                RunFPGA::RunFPGA()
                {

                }

                RunFPGA::RunFPGA(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain)
                {
                    //_TCL_Interp = tcl_Interp;
                    //_ModelMain = modelMain;

                    //_GlobalLibraryHandler = modelMain->GetModelGlobalLibrary()->GetGlobalLibraryHandler();
                    //_ProjectDesignHandler = modelMain->GetModelProject()->GetProjectDesignHandler();
                    //_ProjectLibraryHandler = modelMain->GetModelProject()->GetProjectLibraryHandler();
                }

                QString RunFPGA::Help()
                {
                // Changed: 17.09.2026 — Linux-style Usage help.

                    QString helpText = QStringLiteral(
                        "Usage:\n"
                        "  run fpga {Vendor} {Library} {Name} {Version}\n"
                        "\n"
                        "Run FPGA sequence by using Design file.\n");

                    return helpText;
                }

                //-----
                // Function: RunFPGA::Execute()
                // Changed: 17.09.2026 — Design VLNV via ArgParse -vendor/-library/-name/-version.
                //-----
                QPair<int, QString> RunFPGA::Execute(int argc, const char* argv[])
                {
                    int resultValue = TCL_ERROR;
                    QString resultText = QString("[ ERROR ] | Run - FPGA | Not intended error.\n"
                        "    : Something not intended action has been occurred.\n"
                        "    : Please contact support center.");

                    if (argc < 3)
                    {
                        resultValue = TCL_ERROR;
                        resultText = QString("[ ERROR ] | Run - FPGA | Argument error.\n"
                            "    : Too few or many argument.\n"
                            "    : Type \"help run fpga\" or \"? run fpga\" to get command information.");
                        return { resultValue, resultText };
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
                        return { TCL_ERROR, QStringLiteral("Run - FPGA: %1").arg(dash.Error) };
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
                                "[ ERROR ] | Run - FPGA | Argument error.\n"
                                "    : -vendor/-library/-name/-version are required.\n"
                                "    : Type \"help run fpga\" or \"? run fpga\" to get command information.")
                        };
                    }

                    Q_UNUSED(vendor);
                    Q_UNUSED(library);
                    Q_UNUSED(name);
                    Q_UNUSED(version);

                    // NOTE : Run Run FPGA function here
                    // NOTE : Run Run FPGA function here
                    // NOTE : Run Run FPGA function here

                    resultValue = TCL_OK;
                    resultText = QString("[ SYSTEM ] | Run - FPGA | Done.");

                    return { resultValue, resultText };
                }
            }
        }
    }
}
