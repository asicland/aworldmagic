#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerCommand/ArgParse.h>
#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/PutLib.h>



namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            PutLib::PutLib(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain) :
                Base("putlib", "description putlib", tcl_Interp, Help())
            {
                _GlobalLibraryHandler = modelMain->ModelGlobalLibrary()->GetGlobalLibraryHandler();
                _ProjectDesignHandler = modelMain->ModelProject()->GetProjectDesignHandler();
            }

            QString PutLib::Help()
            {
                // Changed: 17.09.2026 — Linux-style Usage help.

                QString helpText = QStringLiteral(
                        "Usage:\n"
                        "  (Work in Progress)\n"
                        "\n"
                        "Put new Component Block on selected Design\\'s Schematic Editor.\n");

                return helpText;
            }

            //-----
            // Function: PutLib::CmdProc()
            // Changed: 17.09.2026 — Optional design_*/component VLNV via ArgParse when argc>1.
            //-----
            QSharedPointer<ResponseR> PutLib::CmdProc(int argc, const char* argv[])
            {
                QSharedPointer<ResponseR> resR;
                QSharedPointer<ResponseW> resW(new ResponseW());

                int resultValue = TCL_ERROR;
                QString resultText = Help();

                if (argc == 1)
                {
                    resultValue = TCL_OK;
                    resultText = QString("[ SYSTEM ] | Put Lib | Put Lib function is online.");
                }
                else
                {
                    static QSet<QString> const allowedKeys = {
                        QStringLiteral("design_vendor"),
                        QStringLiteral("design_library"),
                        QStringLiteral("design_name"),
                        QStringLiteral("design_version"),
                        QStringLiteral("vendor"),
                        QStringLiteral("library"),
                        QStringLiteral("name"),
                        QStringLiteral("version"),
                    };
                    DashParseResult const dash =
                        ArgParse::ParseDashKeyValues(argc, argv, 1, allowedKeys);
                    if (!dash.Ok)
                    {
                        resultValue = TCL_ERROR;
                        resultText = QStringLiteral("Put Lib: %1").arg(dash.Error);
                    }
                    else
                    {
                        Q_UNUSED(dash);
                        resultValue = TCL_OK;
                        resultText = QString("[ SYSTEM ] | Put Lib | Put Lib function is online.");
                    }
                }

                resW->SetValue(resultValue);
                resW->SetMsg(resultText);
                resR = QSharedPointer<ResponseR>(new ResponseR(resW));

                return resR;
            }

            void PutLib::CmdDeleteProc()
            {

            }
        }
    }
}
