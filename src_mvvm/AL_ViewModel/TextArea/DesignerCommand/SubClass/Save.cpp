#include <AL_ViewModel/BuildOptions.h>

#include <AL_Comm/AwmSignal.h>

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Save.h>



namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            Save::Save(Tcl_Interp* tcl_Interp) :
                Base("save", "description save", tcl_Interp, Help())
            {

            }

            QString Save::Help()
            {
                // Changed: 17.09.2026 — Linux-style Usage help.

                QString helpText = QStringLiteral(
                        "Usage:\n"
                        "  save\n"
                        "\n"
                        "Save currently focused tab on Main Window.\n");

                return helpText;
            }

            QSharedPointer<ResponseR> Save::CmdProc(int argc, const char* argv[])
            {
                QSharedPointer<ResponseR> resR;
                QSharedPointer<ResponseW> resW(new ResponseW());

                int resultValue = TCL_ERROR;
                QString resultText = Help();

                // NOTE : Need to add GlobalLibrary's Save Current signal.
                // NOTE : Need to check which file gonna save.

                resultValue = TCL_OK;
                resultText = QString("[ SYSTEM ] | Save | Done.");

                resW->SetValue(resultValue);
                resW->SetMsg(resultText);
                resR = QSharedPointer<ResponseR>(new ResponseR(resW));

                return resR;
            }

            void Save::CmdDeleteProc()
            {

            }
        }
    }
}

