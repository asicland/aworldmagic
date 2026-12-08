#include <AL_ViewModel/BuildOptions.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/SaveAll.h>



namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            SaveAll::SaveAll(Tcl_Interp* tcl_Interp) :
                Base("saveall", "description saveall", tcl_Interp, Help())
            {

            }

            QString SaveAll::Help()
            {
                // Changed: 17.09.2026 — Linux-style Usage help.

                QString helpText = QStringLiteral(
                        "Usage:\n"
                        "  save\n"
                        "\n"
                        "Save currently all opened tab on Main Window.\n");

                return helpText;
            }

            QSharedPointer<ResponseR> SaveAll::CmdProc(int argc, const char* argv[])
            {
                QSharedPointer<ResponseR> resR;
                QSharedPointer<ResponseW> resW(new ResponseW());

                int resultValue = TCL_ERROR;
                QString resultText = Help();

                // NOTE : Need to add GlobalLibrary's Save All signal.
                emit AwmSignal2::GetInst()->signalWindowFileSaveAll();

                resultValue = TCL_OK;
                resultText = QString("[ SYSTEM ] | Save All | Done.");

                resW->SetValue(resultValue);
                resW->SetMsg(resultText);
                resR = QSharedPointer<ResponseR>(new ResponseR(resW));

                return resR;
            }

            void SaveAll::CmdDeleteProc()
            {

            }
        }
    }
}

