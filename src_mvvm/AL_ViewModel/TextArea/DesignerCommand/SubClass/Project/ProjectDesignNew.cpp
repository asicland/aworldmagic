#include <AL_ViewModel/BuildOptions.h>

#include <AL_Comm/Props/AwmProperties.h>

#include <UI/Common/graphicsItems/GraphicsColumnConstants.h>

#include <AL_ViewModel/TextArea/DesignerCommand/ArgParse.h>
#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Project/ProjectDesignNew.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace ProjectCommand
            {
                ProjectDesignNew::ProjectDesignNew()
                {
                }

                ProjectDesignNew::ProjectDesignNew(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain) :
                    _ModelMain(modelMain)
                {
                    Q_UNUSED(tcl_Interp)
                }

                QString ProjectDesignNew::Help()
                {
                // Changed: 17.09.2026 — Linux-style Usage help.

                    QString helpText = QStringLiteral(
                        "Usage:\n"
                        "  project design new {Vendor} {Library} {Name} {Version}\n"
                        "\n"
                        "Create new design file on current project.\n");

                    return helpText;
                }

                //-----
                // Function: ProjectDesignNew::Execute()
                // Changed: 17.09.2026 — Data args via ArgParse -vendor/-library/-name/-version.
                //-----
                QPair<int, QString> ProjectDesignNew::Execute(int argc, const char* argv[])
                {
                    int resultValue = TCL_ERROR;
                    QString resultText = QString("[ ERROR ] | Project - Design New | Not intended error.\n"
                        "    : Something not intended action has been occurred.\n"
                        "    : Please contact support center.");

                    if (argc < 3)
                    {
                        resultText = QString("[ ERROR ] | Project - Design New | Argument error.\n"
                            "    : Too few or many argument.\n"
                            "    : Type \"help project design\" or \"? project design\" to get command information.");
                        return { resultValue, resultText };
                    }

                    QString targetType = QString::fromUtf8(argv[1]).trimmed();
                    QString actionType = QString::fromUtf8(argv[2]).trimmed();

                    if (targetType != "design" || actionType != "new")
                    {
                        resultText = QString("[ ERROR ] | Project - Design New | Command error.\n"
                            "    : Usage is \"project design new -vendor=V -library=L -name=N -version=Ver\".\n"
                            "    : Type \"help project design\" or \"? project design\" to get command information.");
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
                        return { TCL_ERROR, QStringLiteral("Project - Design New: %1").arg(dash.Error) };
                    }

                    QString vendor = dash.Values.value(QStringLiteral("vendor")).trimmed();
                    QString library = dash.Values.value(QStringLiteral("library")).trimmed();
                    QString name = dash.Values.value(QStringLiteral("name")).trimmed();
                    QString version = dash.Values.value(QStringLiteral("version")).trimmed();

                    if (vendor.isEmpty() || library.isEmpty() || name.isEmpty() || version.isEmpty())
                    {
                        resultText = QString("[ ERROR ] | Project - Design New | Argument error.\n"
                            "    : -vendor/-library/-name/-version are required.\n"
                            "    : Type \"help project design\" or \"? project design\" to get command information.");
                        return { resultValue, resultText };
                    }

                    if (_ModelMain.isNull() || _ModelMain->ModelProject().isNull())
                    {
                        resultText = QString("[ ERROR ] | Project - Design New | Project model is not available.");
                        return { resultValue, resultText };
                    }

                    auto projectDesignHandler = _ModelMain->ModelProject()->GetProjectDesignHandler();
                    if (projectDesignHandler.isNull())
                    {
                        resultText = QString("[ ERROR ] | Project - Design New | Project design handler is not available.");
                        return { resultValue, resultText };
                    }

                    VLNV designVLNV(VLNV::DESIGN, vendor, library, name, version);
                    if (projectDesignHandler->contains(designVLNV))
                    {
                        resultText = QString("[ ERROR ] | Project - Design New | Target already exists.\n"
                            "    : %1").arg(designVLNV.toString());
                        return { resultValue, resultText };
                    }

                    QString projectPath = AwmProperties::Inst()->Project_Default()->Dir();
                    if (projectPath.isEmpty())
                    {
                        resultText = QString("[ ERROR ] | Project - Design New | Current project path is empty.");
                        return { resultValue, resultText };
                    }

                    QSharedPointer<AL_IPXACTModels::Design> newDesign(new AL_IPXACTModels::Design(designVLNV));
                    newDesign->setDesignImplementation(AL_IPXACTModels::KactusAttribute::HW);
                    newDesign->setVersion(AL_KactusAPI::VersionHelper::versionFileStr());
                    newDesign->addColumn(QSharedPointer<AL_IPXACTModels::ColumnDesc>(new AL_IPXACTModels::ColumnDesc(
                        "IO", AL_IPXACTModels::ColumnTypes::IO, 0, AL_UI::GraphicsColumnConstants::IO_COLUMN_WIDTH)));
                    newDesign->addColumn(QSharedPointer<AL_IPXACTModels::ColumnDesc>(new AL_IPXACTModels::ColumnDesc(
                        "Components", AL_IPXACTModels::ColumnTypes::COMPONENTS, 0, AL_UI::GraphicsColumnConstants::COMPONENT_COLUMN_WIDTH)));

                    projectDesignHandler->beginSave();
                    bool success = projectDesignHandler->writeModelToFile(projectPath, newDesign);
                    projectDesignHandler->endSave();

                    if (!success)
                    {
                        resultText = QString("[ ERROR ] | Project - Design New | Error saving design to disk.");
                        return { resultValue, resultText };
                    }

                    resultValue = TCL_OK;
                    resultText = QString("[ SYSTEM ] | Project - Design New | Done.");
                    return { resultValue, resultText };
                }
            }
        }
    }
}
