#include <AL_ViewModel/BuildOptions.h>
#include <AL_Signal2/AwmSignal2.h>

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Project/ProjectOpen.h>



namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace ProjectCommand
            {
                ProjectOpen::ProjectOpen()
                {

                }

                ProjectOpen::ProjectOpen(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain)
                {
                    //_TCL_Interp = tcl_Interp;
                    //_ModelMain = modelMain;

                    //_GlobalLibraryHandler = modelMain->GetModelGlobalLibrary()->GetGlobalLibraryHandler();
                    //_ProjectDesignHandler = modelMain->GetModelProject()->GetProjectDesignHandler();
                    //_ProjectLibraryHandler = modelMain->GetModelProject()->GetProjectLibraryHandler();
                }

                QString ProjectOpen::Help()
                {
                // Changed: 17.09.2026 — Linux-style Usage help.

                    QString helpText = QStringLiteral(
                        "Usage:\n"
                        "  project open {Project Name}\n"
                        "\n"
                        "Open Project folder from available Project list.\n");

                    return helpText;
                }

                QPair<int, QString> ProjectOpen::Execute(int argc, const char* argv[])
                {
                    int resultValue = TCL_ERROR;
                    QString resultText = QString("[ ERROR ] | Project - Open | Not intended error.\n"
                        "    : Something not intended action has been occurred.\n"
                        "    : Please contact support center.");

                    if (argc == 2)
                    {
                        emit AwmSignal2::GetInst()->signalWindowDialogProjectOpen();
                        resultValue = TCL_OK;
                        resultText = QString("[ SYSTEM ] | Project - Open | Done.");
                    }
                    //else if (argc == 3)
                    //{
                    //    //emit AwmSignal2::GetInst()->signalWindowDialogProjectOpen();
                    //    resultValue = TCL_OK;
                    //    resultText = QString("[ SYSTEM ] | Project - Open | Done.");
                    //}
                    else
                    {
                        resultValue = TCL_ERROR;
                        resultText = QString("[ ERROR ] | Project - Open | Argument error.\n"
                            "    : Too few or many argument.\n"
                            "    : Type \"help project open\" or \"? project open\" to get command information.");
                    }

                    return { resultValue, resultText };
                }
            }
        }
    }
}
