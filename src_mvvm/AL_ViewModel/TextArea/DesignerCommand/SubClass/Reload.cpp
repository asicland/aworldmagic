#include <AL_ViewModel/BuildOptions.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Reload.h>



namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            Reload::Reload(Tcl_Interp* tcl_Interp) :
                Base("reload", "description reload", tcl_Interp, Help())
            {

            }

            QString Reload::Help()
            {
                // Changed: 17.09.2026 — Linux-style Usage help.

                QString helpText = QStringLiteral(
                        "Usage:\n"
                        "  reload\n"
                        "\n"
                        "Reload Global Library and Project\\'s loaded information.\n");

                return helpText;
            }

            QSharedPointer<ResponseR> Reload::CmdProc(int argc, const char* argv[])
            {
                QSharedPointer<ResponseR> resR;
                QSharedPointer<ResponseW> resW(new ResponseW());

                int resultValue = TCL_ERROR;
                QString resultText = Help();

                emit AwmSignal2::GetInst()->signalGlobalLibraryManualReloadRun();
                emit AwmSignal2::GetInst()->signalProjectManualReloadRun();
                emit AwmSignal::GetInst()->signalFpgaManualReloadRun();

                resultValue = TCL_OK;
                resultText = QString("[ SYSTEM ] | Reload | Done.");

                resW->SetValue(resultValue);
                resW->SetMsg(resultText);
                resR = QSharedPointer<ResponseR>(new ResponseR(resW));

                return resR;
            }

            void Reload::CmdDeleteProc()
            {

            }
        }
    }
}

