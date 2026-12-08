#include <AL_ViewModel/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/System/SystemUserID.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace SystemCommand
            {
                SystemUserID::SystemUserID()
                {
                }

                SystemUserID::SystemUserID(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain)
                {
                    Q_UNUSED(tcl_Interp)
                    Q_UNUSED(modelMain)
                }

                QString SystemUserID::Help()
                {
                // Changed: 17.09.2026 — Linux-style Usage help.

                    QString helpText = QStringLiteral(
                        "Usage:\n"
                        "  system userid\n"
                        "\n"
                        "Get current user ID.\n");

                    return helpText;
                }

                QPair<int, QString> SystemUserID::Execute(int argc, const char* argv[])
                {
                    Q_UNUSED(argc)
                    Q_UNUSED(argv)

                    int resultValue = TCL_OK;
                    // Changed: 13.09.2026 — Removed test signalLogApp loop that flooded Log.
                    QString resultText = AwmConst::Inst()->GetUserID();

                    return { resultValue, resultText };
                }
            }
        }
    }
}
