#include <AL_ViewModel/BuildOptions.h>
#include <AL_Signal2/AwmSignal2.h>

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Project/ProjectImport.h>



namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace ProjectCommand
            {
                ProjectImport::ProjectImport()
                {

                }

                ProjectImport::ProjectImport(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain)
                {
                    //_TCL_Interp = tcl_Interp;
                    //_ModelMain = modelMain;

                    //_GlobalLibraryHandler = modelMain->GetModelGlobalLibrary()->GetGlobalLibraryHandler();
                    //_ProjectDesignHandler = modelMain->GetModelProject()->GetProjectDesignHandler();
                    //_ProjectLibraryHandler = modelMain->GetModelProject()->GetProjectLibraryHandler();
                }

                QString ProjectImport::Help()
                {
                // Changed: 17.09.2026 — Linux-style Usage help.

                    QString helpText = QStringLiteral(
                        "Usage:\n"
                        "  project import {Project File Path}\n"
                        "\n"
                        "Import selected Project file.\n");

                    return helpText;
                }

                QPair<int, QString> ProjectImport::Execute(int argc, const char* argv[])
                {
                    int resultValue = TCL_ERROR;
                    QString resultText = QString("[ ERROR ] | Project - Import | Not intended error.\n"
                        "    : Something not intended action has been occurred.\n"
                        "    : Please contact support center.");

                    if (argc == 2)
                    {
                        emit AwmSignal2::GetInst()->signalWindowDialogProjectImport();
                        resultValue = TCL_OK;
                        resultText = QString("[ SYSTEM ] | Project - Import | Done.");
                    }
                    else
                    {
                        resultValue = TCL_ERROR;
                        resultText = QString("[ ERROR ] | Project - Import | Argument error.\n"
                            "    : Too few or many argument.\n"
                            "    : Type \"help project import\" or \"? project import\" to get command information.");
                    }

                    return { resultValue, resultText };
                }
            }
        }
    }
}
