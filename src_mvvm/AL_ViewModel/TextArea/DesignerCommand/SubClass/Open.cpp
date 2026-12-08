#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Open.h>



namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            Open::Open(Tcl_Interp* tcl_Interp) :
                Base("open", "description open", tcl_Interp, Help())
            {

            }

            QString Open::Help()
            {
                // Changed: 17.09.2026 — Linux-style Usage help.

                QString helpText = QStringLiteral(
                        "Usage:\n"
                        "  (Work in Progress)\n"
                        "\n"
                        "Open new tab on Main Window.\n");

                return helpText;
            }

            QSharedPointer<ResponseR> Open::CmdProc(int argc, const char* argv[])
            {
                QSharedPointer<ResponseR> resR;
                QSharedPointer<ResponseW> resW(new ResponseW());

                int resultValue = TCL_ERROR;
                QString resultText = Help();

                resultValue = TCL_OK;
                resultText = QString("[ SYSTEM ] | Open | Open function is online.");

                resW->SetValue(resultValue);
                resW->SetMsg(resultText);
                resR = QSharedPointer<ResponseR>(new ResponseR(resW));

                return resR;
            }

            void Open::CmdDeleteProc()
            {

            }
        }
    }
}

