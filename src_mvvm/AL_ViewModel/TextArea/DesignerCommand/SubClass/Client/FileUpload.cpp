#include <AL_ViewModel/BuildOptions.h>
#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Client/FileUpload.h>

#include <AL_Behavior/Factory.h>


namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace Client
            {
                FileUpload::FileUpload()
                {
                }

                FileUpload::FileUpload(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain) :
                    _ModelMain(modelMain)
                {
                    Q_UNUSED(tcl_Interp)
                }

                QString FileUpload::Help()
                {
                // Changed: 19.11.2026 — Usage names client flist. The previous text was a copy of ipxact flist.
                // Changed: 17.09.2026 — Linux-style Usage help.

                    QString helpText = QStringLiteral(
                        "Usage:\n"
                        "  client flist\n"
                        "\n"
                        "File List (flist).\n");

                    return helpText;
                }

                QPair<int, QString> FileUpload::Execute(int argc, const char* argv[])
                {
                    Q_UNUSED(argc)
                    Q_UNUSED(argv)

                    int resultValue = TCL_OK;
                    QString resultText;

                    auto projectDesignHandler = _ModelMain->ModelProject()->GetProjectDesignHandler();
                    auto projectLibraryHandler = _ModelMain->ModelProject()->GetProjectLibraryHandler();
                    if (!projectDesignHandler || !projectLibraryHandler)
                    {
                        // Changed: 19.11.2026 — Tag this client flist message as Client. It was copied from the ipxact command.
                        resultText = "[ INFO ] | Client | flist - Project design/library handler not available.";
                        return { resultValue, resultText };
                    }

                    QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignComponent> systemComponent =
                        AL_Behavior::IPXact::Factory::SystemComponent(projectDesignHandler, projectLibraryHandler);
                    if (!systemComponent)
                    {
                        // Changed: 19.11.2026 — Tag this client flist message as Client. It was copied from the ipxact command.
                        resultText = "[ INFO ] | Client | flist - System component not available.";
                        return { resultValue, resultText };
                    }

                    auto fileList = systemComponent->GetAllVerilogPathFileList(/*isRemote:*/ true);
                    for (auto file : fileList)
                    {
                        resultText += file + "\n";
                        ALOGD("flist | " << file);
                    }

                    return { resultValue, resultText };
                }
            }
        }
    }
}

