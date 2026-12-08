#include <AL_ViewModel/BuildOptions.h>
#include <AL_Signal2/AwmSignal2.h>

#include <AL_ViewModel/TextArea/DesignerCommand/ArgParse.h>
#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/TextEditor/TextEditorGoto.h>



namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace TextEditorCommand
            {
                TextEditorGoto::TextEditorGoto()
                {

                }

                TextEditorGoto::TextEditorGoto(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain)
                {
                    //_TCL_Interp = tcl_Interp;
                    //_ModelMain = modelMain;

                    //_GlobalLibraryHandler = modelMain->GetModelGlobalLibrary()->GetGlobalLibraryHandler();
                    //_ProjectDesignHandler = modelMain->GetModelProject()->GetProjectDesignHandler();
                    //_ProjectLibraryHandler = modelMain->GetModelProject()->GetProjectLibraryHandler();
                }

                QString TextEditorGoto::Help()
                {
                // Changed: 17.09.2026 — Linux-style Usage help.

                    QString helpText = QStringLiteral(
                        "Usage:\n"
                        "  texteditor goto {Line Number}\n"
                        "\n"
                        "Go to line number on current opened Text Editor.\n");

                    return helpText;
                }

                //-----
                // Function: TextEditorGoto::Execute()
                // Changed: 17.09.2026 — Line number via ArgParse -line= (drop positional).
                //-----
                QPair<int, QString> TextEditorGoto::Execute(int argc, const char* argv[])
                {
                    int resultValue = TCL_ERROR;
                    QString resultText = QString("[ ERROR ] | Text Editor - Goto | Not intended error.\n"
                        "    : Something not intended action has been occurred.\n"
                        "    : Please contact support center.");

                    if (argc < 3)
                    {
                        resultValue = TCL_ERROR;
                        resultText = QString("[ ERROR ] | Text Editor - Goto | Argument error.\n"
                            "    : Too few or many argument.\n"
                            "    : Type \"help texteditor goto\" or \"? texteditor goto\" to get command information.");
                        return { resultValue, resultText };
                    }

                    static QSet<QString> const allowedKeys = {
                        QStringLiteral("line"),
                    };
                    DashParseResult const dash =
                        ArgParse::ParseDashKeyValues(argc, argv, 2, allowedKeys);
                    if (!dash.Ok)
                    {
                        return { TCL_ERROR, QStringLiteral("Text Editor - Goto: %1").arg(dash.Error) };
                    }

                    QString const lineToken = dash.Values.value(QStringLiteral("line")).trimmed();
                    if (lineToken.isEmpty())
                    {
                        return {
                            TCL_ERROR,
                            QStringLiteral(
                                "[ ERROR ] | Text Editor - Goto | Argument error.\n"
                                "    : -line= is required.\n"
                                "    : Type \"help texteditor goto\" or \"? texteditor goto\" to get command information.")
                        };
                    }

                    bool isInt = false;
                    int lineNum = lineToken.toInt(&isInt);

                    if (isInt && lineNum > 0)
                    {
                        emit AwmSignal2::GetInst()->signalWindowTextEditorGotoLine(lineNum);

                        resultValue = TCL_OK;
                        resultText = QString("[ SYSTEM ] | Text Editor - Goto | Go to line : " + lineToken);
                    }
                    else if (isInt && lineNum <= 0)
                    {
                        resultValue = TCL_ERROR;
                        resultText = QString("[ ERROR ] | Text Editor - Goto | Value error.\n"
                            "    : Value is out of range : %1\n"
                            "    : Line number should be over 0.\n"
                            "    : Type \"help texteditor goto\" or \"? texteditor goto\" to get command information.").arg(lineToken);
                    }
                    else
                    {
                        resultValue = TCL_ERROR;
                        resultText = QString("[ ERROR ] | Text Editor - Goto | Command error.\n"
                            "    : Unknown command : %1\n"
                            "    : Type \"help texteditor goto\" or \"? texteditor goto\" to get command information.").arg(lineToken);
                    }

                    return { resultValue, resultText };
                }
            }
        }
    }
}
