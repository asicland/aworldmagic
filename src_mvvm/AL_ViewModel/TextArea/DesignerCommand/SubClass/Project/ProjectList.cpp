#include <AL_ViewModel/BuildOptions.h>
#include <AL_ViewModel/TextArea/DesignerCommand/ArgParse.h>
#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Project/ProjectList.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace ProjectCommand
            {
                ProjectList::ProjectList()
                {

                }

                ProjectList::ProjectList(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain)
                {
                    //_TCL_Interp = tcl_Interp;
                    //_ModelMain = modelMain;

                    //_GlobalLibraryHandler = modelMain->GetModelGlobalLibrary()->GetGlobalLibraryHandler();
                    _ProjectListModel = modelMain->ModelProject()->GetPrjectListModel();
                    //_ProjectLibraryHandler = modelMain->GetModelProject()->GetProjectLibraryHandler();
                }

                QString ProjectList::Help()
                {
                // Changed: 17.09.2026 — Linux-style Usage help.

                    QString helpText = QStringLiteral(
                        "Usage:\n"
                        "  project list\n"
                        "\n"
                        "Show all available Projects list.\n");

                    return helpText;
                }

                //-----
                // Function: ProjectList::Execute()
                // Changed: 17.09.2026 — Optional filter via ArgParse -filter= (drop positional wildcard).
                //-----
                QPair<int, QString> ProjectList::Execute(int argc, const char* argv[])
                {
                    int resultValue = TCL_ERROR;
                    QString resultText = QString("[ ERROR ] | Project - List | Not intended error.\n"
                        "    : Something not intended action has been occurred.\n"
                        "    : Please contact support center.");

                    resultValue = TCL_OK;
                    resultText = QString("[ SYSTEM ] | Project - List | Done.\n");

                    QRegularExpression wildcardRegex;
                    if (argc > 2)
                    {
                        static QSet<QString> const allowedKeys = {
                            QStringLiteral("filter"),
                        };
                        DashParseResult const dash =
                            ArgParse::ParseDashKeyValues(argc, argv, 2, allowedKeys);
                        if (!dash.Ok)
                        {
                            return { TCL_ERROR, QStringLiteral("Project - List: %1").arg(dash.Error) };
                        }
                        QString const pattern = dash.Values.value(QStringLiteral("filter")).trimmed();
                        if (!pattern.isEmpty())
                        {
                            wildcardRegex.setPattern(QRegularExpression::wildcardToRegularExpression(pattern));
                            wildcardRegex.setPatternOptions(QRegularExpression::CaseInsensitiveOption);
                        }
                    }

                    if (_ProjectListModel)
                    {
                        int rows = _ProjectListModel->rowCount();
                        int shown = 0;
                        for (int r = 0; r < rows; ++r)
                        {
                            QModelIndex nameIdx = _ProjectListModel->index(r, 0);
                            QString name = _ProjectListModel->data(nameIdx, Qt::DisplayRole).toString();
                            if (wildcardRegex.isValid() && !wildcardRegex.pattern().isEmpty())
                            {
                                if (!wildcardRegex.match(name).hasMatch())
                                    continue;
                            }
                            ++shown;
                            if (shown == 1)
                                resultText += QString("    %1 project(s):\n").arg(wildcardRegex.isValid() && !wildcardRegex.pattern().isEmpty() ? "filtered" : QString::number(rows));
                            QModelIndex timeIdx = _ProjectListModel->index(r, 1);
                            QString createTime = _ProjectListModel->data(timeIdx, Qt::DisplayRole).toString();
                            resultText += QString("      - %1  (%2)\n").arg(name, createTime);
                        }
                        if (shown == 0)
                            resultText += QString("    (no IPXact design projects)\n");
                    }
                    else
                        resultText += QString("    (project list model not available)\n");

                    return { resultValue, resultText };
                }
            
            } // end of 'namespace ProjectCommand'
        }
    }
}
