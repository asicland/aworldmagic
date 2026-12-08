#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/GlobalLibrary/GlobalLibraryList.h>



namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace LibraryCommand
            {
                //-----
                // Function: GlobalLibraryList::GlobalLibraryList()
                // Changed: 02.10.2026 — Class renamed from LibraryList to GlobalLibraryList.
                //-----
                GlobalLibraryList::GlobalLibraryList()
                {

                }

                //-----
                // Function: GlobalLibraryList::GlobalLibraryList()
                // Changed: 02.10.2026 — Class renamed from LibraryList to GlobalLibraryList.
                //-----
                GlobalLibraryList::GlobalLibraryList(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain)
                {
                    //_TCL_Interp = tcl_Interp;
                    //_ModelMain = modelMain;

                    //_GlobalLibraryHandler = modelMain->GetModelGlobalLibrary()->GetGlobalLibraryHandler();
                    //_ProjectDesignHandler = modelMain->GetModelProject()->GetProjectDesignHandler();
                    //_ProjectLibraryHandler = modelMain->GetModelProject()->GetProjectLibraryHandler();
                }

                //-----
                // Function: GlobalLibraryList::Help()
                // Changed: 02.10.2026 — Usage text uses the glib command name.
                // Changed: 02.10.2026 — Class renamed from LibraryList to GlobalLibraryList.
                // Changed: 17.09.2026 — Linux-style Usage help.
                //-----
                QString GlobalLibraryList::Help()
                {
                    QString helpText = QStringLiteral(
                        "Usage:\n"
                        "  glib list\n"
                        "\n"
                        "Show all available Global Library list.\n");

                    return helpText;
                }

                //-----
                // Function: GlobalLibraryList::Execute()
                // Changed: 02.10.2026 — Result text refers to the glib command name.
                // Changed: 02.10.2026 — Class renamed from LibraryList to GlobalLibraryList.
                //-----
                QPair<int, QString> GlobalLibraryList::Execute(int argc, const char* argv[])
                {
                    int resultValue = TCL_ERROR;
                    QString resultText = QString("[ ERROR ] | glib - List | Not intended error.\n"
                        "    : Something not intended action has been occurred.\n"
                        "    : Please contact support center.");

                    // NOTE : Run Library List function here
                    // NOTE : Run Library List function here
                    // NOTE : Run Library List function here

                    resultValue = TCL_OK;
                    resultText = QString("[ SYSTEM ] | glib - List | Done.");

                    return { resultValue, resultText };
                }
            }
        }
    }
}
