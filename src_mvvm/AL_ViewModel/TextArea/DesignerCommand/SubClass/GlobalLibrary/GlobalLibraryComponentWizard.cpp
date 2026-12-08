#include <AL_ViewModel/BuildOptions.h>

#include <AL_Signal2/AwmSignal2.h>

#include <AL_ViewModel/TextArea/DesignerCommand/ArgParse.h>
#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/GlobalLibrary/GlobalLibraryComponentWizard.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace LibraryCommand
            {
                GlobalLibraryComponentWizard::GlobalLibraryComponentWizard()
                {
                }

                //-----
                // Function: GlobalLibraryComponentWizard::GlobalLibraryComponentWizard()
                // Date: 02.10.2026
                // Stores ModelMain for Global Library VLNV lookup before opening the wizard.
                //-----
                GlobalLibraryComponentWizard::GlobalLibraryComponentWizard(
                    Tcl_Interp* tcl_Interp,
                    QSharedPointer<AL_Interface::ModelMain> modelMain) :
                    _ModelMain(modelMain)
                {
                    Q_UNUSED(tcl_Interp)
                }

                QString GlobalLibraryComponentWizard::Help()
                {
                    // Added: 02.10.2026 — Linux-style Usage help.
                    QString helpText = QStringLiteral(
                        "Usage:\n"
                        "  glib component wizard -vendor=V -library=L -name=N -version=Ver\n"
                        "\n"
                        "Open Component Wizard for an existing Global Library component.\n"
                        "VLNV must exist in the Global Library.\n");

                    return helpText;
                }

                //-----
                // Function: GlobalLibraryComponentWizard::Execute()
                // Date: 02.10.2026
                // Gate on Global Library contains(VLNV); then emit wizard request (SSOT).
                //-----
                QPair<int, QString> GlobalLibraryComponentWizard::Execute(int argc, const char* argv[])
                {
                    int resultValue = TCL_ERROR;
                    QString resultText = QString("[ ERROR ] | glib - Component Wizard | Not intended error.\n"
                        "    : Something not intended action has been occurred.\n"
                        "    : Please contact support center.");

                    if (argc < 3)
                    {
                        resultText = QString("[ ERROR ] | glib - Component Wizard | Argument error.\n"
                            "    : Too few or many argument.\n"
                            "    : Type \"help glib component\" or \"? glib component\" to get command information.");
                        return { resultValue, resultText };
                    }

                    QString targetType = QString::fromUtf8(argv[1]).trimmed();
                    QString actionType = QString::fromUtf8(argv[2]).trimmed();

                    if (targetType != "component" || actionType != "wizard")
                    {
                        resultText = QString("[ ERROR ] | glib - Component Wizard | Command error.\n"
                            "    : Usage is \"glib component wizard -vendor=V -library=L -name=N -version=Ver\".\n"
                            "    : Type \"help glib component\" or \"? glib component\" to get command information.");
                        return { resultValue, resultText };
                    }

                    static QSet<QString> const allowedKeys = {
                        QStringLiteral("vendor"),
                        QStringLiteral("library"),
                        QStringLiteral("name"),
                        QStringLiteral("version"),
                    };
                    DashParseResult const dash =
                        ArgParse::ParseDashKeyValues(argc, argv, 3, allowedKeys);
                    if (!dash.Ok)
                    {
                        return { TCL_ERROR, QStringLiteral("glib - Component Wizard: %1").arg(dash.Error) };
                    }

                    QString vendor = dash.Values.value(QStringLiteral("vendor")).trimmed();
                    QString library = dash.Values.value(QStringLiteral("library")).trimmed();
                    QString name = dash.Values.value(QStringLiteral("name")).trimmed();
                    QString version = dash.Values.value(QStringLiteral("version")).trimmed();

                    if (vendor.isEmpty() || library.isEmpty() || name.isEmpty() || version.isEmpty())
                    {
                        resultText = QString("[ ERROR ] | glib - Component Wizard | Argument error.\n"
                            "    : -vendor/-library/-name/-version are required.\n"
                            "    : Type \"help glib component\" or \"? glib component\" to get command information.");
                        return { resultValue, resultText };
                    }

                    if (_ModelMain.isNull() || _ModelMain->ModelGlobalLibrary().isNull())
                    {
                        resultText = QString("[ ERROR ] | glib - Component Wizard | Global Library model is not available.");
                        return { resultValue, resultText };
                    }

                    auto globalLibraryHandler = _ModelMain->ModelGlobalLibrary()->GetGlobalLibraryHandler();
                    if (globalLibraryHandler.isNull())
                    {
                        resultText = QString("[ ERROR ] | glib - Component Wizard | Global Library handler is not available.");
                        return { resultValue, resultText };
                    }

                    VLNV compVlnv(VLNV::COMPONENT, vendor, library, name, version);

                    // Changed: 02.10.2026 — Reject VLNV missing from Global Library before emitting wizard signal.
                    if (!globalLibraryHandler->contains(compVlnv))
                    {
                        resultText = QString("[ ERROR ] | glib - Component Wizard | Component not found in Global Library.\n"
                            "    : %1").arg(compVlnv.toString());
                        return { resultValue, resultText };
                    }

                    emit AwmSignal2::GetInst()->signalGlobalLibraryComponentWizardRequest(compVlnv);

                    resultValue = TCL_OK;
                    resultText = QString("[ SYSTEM ] | glib - Component Wizard | Done.");
                    return { resultValue, resultText };
                }
            }
        }
    }
}
