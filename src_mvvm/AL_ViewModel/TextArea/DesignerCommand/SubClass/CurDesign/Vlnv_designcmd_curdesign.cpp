#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/CurDesign/Vlnv.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/CurDesign/Context.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace CurDesign
            {
                //-----
                // Function: Vlnv::Vlnv()
                // Date: 17.12.2026
                // Leaves the model empty. The other constructor attaches it.
                //-----
                Vlnv::Vlnv()
                {
                }

                //-----
                // Function: Vlnv::Vlnv()
                // Date: 17.12.2026
                // Stores the application model. The interpreter is unused.
                //-----
                Vlnv::Vlnv(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain) :
                    _ModelMain(modelMain)
                {
                    Q_UNUSED(tcl_Interp)
                }

                //-----
                // Function: Vlnv::Help()
                // Date: 17.12.2026
                // Usage for curdesign vlnv.
                //-----
                QString Vlnv::Help()
                {
                    return QStringLiteral(
                        "Print design VLNV and component VLNV for the focused tab.\n"
                        "\n"
                        "Usage:\n"
                        "  curdesign vlnv\n"
                        "\n"
                        "Supported tabs: DesignWidget (design diagram) or ComponentEditor\n"
                        "with a design configuration.\n");
                }

                //-----
                // Function: Vlnv::Execute()
                // Date: 17.12.2026
                // Prints the focused design VLNV and its component VLNV.
                //-----
                QPair<int, QString> Vlnv::Execute(int argc, const char* argv[])
                {
                    Q_UNUSED(argv)

                    QString resolveError;
                    CurDesignVlnvPair vlnvPair;
                    if (!ResolveCurDesignVlnvs(_ModelMain, vlnvPair, resolveError)) {
                        return { TCL_ERROR, resolveError };
                    }

                    if (argc != 2) {
                        return {
                            TCL_ERROR,
                            QString("[ ERROR ] | CurDesign | vlnv | Argument error.\n"
                                "    : Too few or many argument.\n"
                                "    : Type \"help curdesign vlnv\" to get command information.")
                        };
                    }

                    const VLNV designVlnv = vlnvPair.DesignVlnv;
                    const VLNV componentVlnv = vlnvPair.ComponentVlnv;

                    if (!designVlnv.isValid() || !componentVlnv.isValid()) {
                        return {
                            TCL_ERROR,
                            QString("[ ERROR ] | CurDesign | vlnv | VLNV error.\n"
                                "    : Could not resolve VLNV from the focused design tab.\n"
                                "    : design valid: %1, component valid: %2")
                                .arg(designVlnv.isValid() ? QStringLiteral("yes") : QStringLiteral("no"))
                                .arg(componentVlnv.isValid() ? QStringLiteral("yes") : QStringLiteral("no"))
                        };
                    }

                    const QString resultText = QString("[ INFO ] | CurDesign | vlnv\n"
                        "    design: %1\n"
                        "    component: %2")
                        .arg(designVlnv.toDisplayString(), componentVlnv.toDisplayString());

                    return { TCL_OK, resultText };
                }
            }
        }
    }
}
