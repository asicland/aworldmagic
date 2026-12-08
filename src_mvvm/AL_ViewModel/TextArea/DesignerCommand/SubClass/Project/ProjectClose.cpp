#include <AL_ViewModel/BuildOptions.h>
#include <AL_Signal2/AwmSignal2.h>

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Project/ProjectClose.h>



namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace ProjectCommand
            {
                ProjectClose::ProjectClose()
                {

                }

                ProjectClose::ProjectClose(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain)
                {
                    //_TCL_Interp = tcl_Interp;
                    //_ModelMain = modelMain;
                    
                    //_GlobalLibraryHandler = modelMain->GetModelGlobalLibrary()->GetGlobalLibraryHandler();
                    //_ProjectDesignHandler = modelMain->GetModelProject()->GetProjectDesignHandler();
                    //_ProjectLibraryHandler = modelMain->GetModelProject()->GetProjectLibraryHandler();
                }

                QString ProjectClose::Help()
                {
                // Changed: 17.09.2026 — Linux-style Usage help.

                    QString helpText = QStringLiteral(
                        "Usage:\n"
                        "  project close\n"
                        "\n"
                        "Close current opened Project folder.\n"
                        "This action will not remove file from disk.\n");

                    return helpText;
                }

                QPair<int, QString> ProjectClose::Execute(int argc, const char* argv[])
                {
                    int resultValue = TCL_ERROR;
                    QString resultText = QString("[ ERROR ] | Project - Close | Not intended error.\n"
                        "    : Something not intended action has been occurred.\n"
                        "    : Please contact support center.");

                    emit AwmSignal2::GetInst()->signalWindowDialogProjectClose();
                    resultValue = TCL_OK;
                    resultText = QString("[ SYSTEM ] | Project - Close | Done.");

                    return { resultValue, resultText };
                }
            }
        }
    }
}
