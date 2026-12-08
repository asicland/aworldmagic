#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Close.h>



namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            Close::Close(Tcl_Interp* tcl_Interp) :
                Base("close", "Close current main tab.", tcl_Interp, Help())
            {

            }

            QString Close::Help()
            {
                // Changed: 17.09.2026 — Linux-style Usage help.

                QString helpText = QStringLiteral(
                        "Usage:\n"
                        "  close\n"
                        "\n"
                        "Close the selected Main Window tab.\n");

                return helpText;
            }

            QSharedPointer<ResponseR> Close::CmdProc(int argc, const char* argv[])
            {
                QSharedPointer<ResponseR> resR;
                QSharedPointer<ResponseW> resW(new ResponseW());

                int resultValue = TCL_ERROR;
                QString resultText = Help();

                if (argc >= 2)
                {
                    if (QString::fromUtf8(argv[1]) == "help" || QString::fromUtf8(argv[1]) == "?")
                    {
                        resultValue = TCL_ERROR;
                        resultText = Help();
                    }
                    else if (argc == 3)
                    {
                        // NOTE : Run Close function here
                        // NOTE : Run Close function here
                        // NOTE : Run Close function here

                        resultValue = TCL_OK;
                        resultText = QString("[ SYSTEM ] | Close | Done.");
                    }
                    else
                    {
                        resultValue = TCL_ERROR;
                        resultText = QString("[ ERROR ] | Close | Argument error.\n"
                            "    : Too few or many argument.");
                    }
                }
                else
                {
                    resultValue = TCL_ERROR;
                    resultText = Help();
                }

                resW->SetValue(resultValue);
                resW->SetMsg(resultText);
                resR = QSharedPointer<ResponseR>(new ResponseR(resW));

                return resR;
            }

            void Close::CmdDeleteProc()
            {

            }
        }
    }
}
