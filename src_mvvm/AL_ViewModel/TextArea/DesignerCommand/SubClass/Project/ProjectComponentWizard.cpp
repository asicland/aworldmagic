#include <AL_ViewModel/BuildOptions.h>

#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Signal2/AwmSignal2.h>

#include <AL_ViewModel/TextArea/DesignerCommand/ArgParse.h>
#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Project/ProjectComponentWizard.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace ProjectCommand
            {
                ProjectComponentWizard::ProjectComponentWizard()
                {
                }

                //-----
                // Function: ProjectComponentWizard::ProjectComponentWizard()
                // Date: 01.10.2026
                // Stores ModelMain for Project Library VLNV lookup before opening the wizard.
                //-----
                ProjectComponentWizard::ProjectComponentWizard(
                    Tcl_Interp* tcl_Interp,
                    QSharedPointer<AL_Interface::ModelMain> modelMain) :
                    _ModelMain(modelMain)
                {
                    Q_UNUSED(tcl_Interp)
                }

                QString ProjectComponentWizard::Help()
                {
                    // Added: 01.10.2026 — Linux-style Usage help.
                    QString helpText = QStringLiteral(
                        "Usage:\n"
                        "  project component wizard -vendor=V -library=L -name=N -version=Ver\n"
                        "\n"
                        "Open Component Wizard for an existing Project Library component.\n"
                        "Requires an open project. VLNV must exist in the Project Library.\n");

                    return helpText;
                }

                //-----
                // Function: ProjectComponentWizard::Execute()
                // Date: 01.10.2026
                // Gate on open project and Project Library contains(VLNV); then emit wizard request.
                //-----
                QPair<int, QString> ProjectComponentWizard::Execute(int argc, const char* argv[])
                {
                    int resultValue = TCL_ERROR;
                    QString resultText = QString("[ ERROR ] | Project - Component Wizard | Not intended error.\n"
                        "    : Something not intended action has been occurred.\n"
                        "    : Please contact support center.");

                    if (argc < 3)
                    {
                        resultText = QString("[ ERROR ] | Project - Component Wizard | Argument error.\n"
                            "    : Too few or many argument.\n"
                            "    : Type \"help project component\" or \"? project component\" to get command information.");
                        return { resultValue, resultText };
                    }

                    QString targetType = QString::fromUtf8(argv[1]).trimmed();
                    QString actionType = QString::fromUtf8(argv[2]).trimmed();

                    if (targetType != "component" || actionType != "wizard")
                    {
                        resultText = QString("[ ERROR ] | Project - Component Wizard | Command error.\n"
                            "    : Usage is \"project component wizard -vendor=V -library=L -name=N -version=Ver\".\n"
                            "    : Type \"help project component\" or \"? project component\" to get command information.");
                        return { resultValue, resultText };
                    }

                    // Changed: 01.10.2026 — Require open project before VLNV parse / wizard signal.
                    QString projectPath = AwmProperties::Inst()->Project_Default()->Dir();
                    if (projectPath.isEmpty())
                    {
                        resultText = QString("[ ERROR ] | Project - Component Wizard | No project is open.");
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
                        return { TCL_ERROR, QStringLiteral("Project - Component Wizard: %1").arg(dash.Error) };
                    }

                    QString vendor = dash.Values.value(QStringLiteral("vendor")).trimmed();
                    QString library = dash.Values.value(QStringLiteral("library")).trimmed();
                    QString name = dash.Values.value(QStringLiteral("name")).trimmed();
                    QString version = dash.Values.value(QStringLiteral("version")).trimmed();

                    if (vendor.isEmpty() || library.isEmpty() || name.isEmpty() || version.isEmpty())
                    {
                        resultText = QString("[ ERROR ] | Project - Component Wizard | Argument error.\n"
                            "    : -vendor/-library/-name/-version are required.\n"
                            "    : Type \"help project component\" or \"? project component\" to get command information.");
                        return { resultValue, resultText };
                    }

                    if (_ModelMain.isNull() || _ModelMain->ModelProject().isNull())
                    {
                        resultText = QString("[ ERROR ] | Project - Component Wizard | Project model is not available.");
                        return { resultValue, resultText };
                    }

                    auto projectLibraryHandler = _ModelMain->ModelProject()->GetProjectLibraryHandler();
                    if (projectLibraryHandler.isNull())
                    {
                        resultText = QString("[ ERROR ] | Project - Component Wizard | Project library handler is not available.");
                        return { resultValue, resultText };
                    }

                    VLNV compVlnv(VLNV::COMPONENT, vendor, library, name, version);

                    // Changed: 01.10.2026 — Reject VLNV missing from Project Library before emitting wizard signal.
                    if (!projectLibraryHandler->contains(compVlnv))
                    {
                        resultText = QString("[ ERROR ] | Project - Component Wizard | Component not found in Project Library.\n"
                            "    : %1").arg(compVlnv.toString());
                        return { resultValue, resultText };
                    }

                    emit AwmSignal2::GetInst()->signalProjectLibraryComponentWizardRequest(compVlnv);

                    resultValue = TCL_OK;
                    resultText = QString("[ SYSTEM ] | Project - Component Wizard | Done.");
                    return { resultValue, resultText };
                }
            }
        }
    }
}
