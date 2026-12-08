#include <AL_ViewModel/BuildOptions.h>
#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/IPXAct/IPXActFList.h>

#include <AL_Behavior/Factory.h>


namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace IPXActCommand
            {
                IPXActFList::IPXActFList()
                {
                }

                IPXActFList::IPXActFList(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain) :
                    _ModelMain(modelMain)
                {
                    Q_UNUSED(tcl_Interp)
                }

                QString IPXActFList::Help()
                {
                // Changed: 17.09.2026 — Linux-style Usage help.

                    QString helpText = QStringLiteral(
                        "Usage:\n"
                        "  ipxact flist\n"
                        "\n"
                        "File List (flist).\n");

                    return helpText;
                }

                QPair<int, QString> IPXActFList::Execute(int argc, const char* argv[])
                {
                    Q_UNUSED(argc)
                    Q_UNUSED(argv)

                    int resultValue = TCL_OK;
                    QString resultText;

                    auto projectDesignHandler = _ModelMain->ModelProject()->GetProjectDesignHandler();
                    auto projectLibraryHandler = _ModelMain->ModelProject()->GetProjectLibraryHandler();
                    if (!projectDesignHandler || !projectLibraryHandler)
                    {
                        resultText = "[ INFO ] | IPXAct | flist - Project design/library handler not available.";
                        return { resultValue, resultText };
                    }

                    QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignComponent> systemComponent =
                        AL_Behavior::IPXact::Factory::SystemComponent(projectDesignHandler, projectLibraryHandler);
                    if (!systemComponent)
                    {
                        resultText = "[ INFO ] | IPXAct | flist - System component not available.";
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

