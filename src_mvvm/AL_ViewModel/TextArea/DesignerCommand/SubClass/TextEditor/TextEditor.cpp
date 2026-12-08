#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/TextEditor/TextEditor.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/TextEditor/TextEditorGoto.h>



namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            TextEditor::TextEditor(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain) :
                Base("texteditor", "Text Editor related command set.", tcl_Interp, Help())
            {
                _TCL_Interp = tcl_Interp;
                _ModelMain = modelMain;

                _GlobalLibraryHandler = modelMain->ModelGlobalLibrary()->GetGlobalLibraryHandler();
                _ProjectDesignHandler = modelMain->ModelProject()->GetProjectDesignHandler();
                _ProjectLibraryHandler = modelMain->ModelProject()->GetProjectLibraryHandler();
            }

            QString TextEditor::Help()
            {
                // Changed: 05.10.2026 — Usage points at "help texteditor" instead of "texteditor [help/?]".
                // Changed: 17.09.2026 — Linux-style Usage help.

                QString helpText = QStringLiteral(
                        "Text Editor related command set.\n"
                        "\n"
                        "Commands:\n"
                        "  - help texteditor [SUBCOMMAND] : Get information about a subcommand.\n");

                return helpText;
            }

            QSharedPointer<ResponseR> TextEditor::CmdProc(int argc, const char* argv[])
            {
                QSharedPointer<ResponseR> resR;
                QSharedPointer<ResponseW> resW(new ResponseW());

                int resultValue = TCL_ERROR;
                QString resultText = QString("[ ERROR ] | Text Editor | Not intended error.\n"
                    "    : Something not intended action has been occurred.\n"
                    "    : Please contact support center.");

                if (argc >= 2)
                {
                    QSharedPointer<ResponseR> resR;
                    QSharedPointer<ResponseW> resW(new ResponseW());

                    QString commandType = QString::fromUtf8(argv[1]);

                    if (commandType == "help" || commandType == "?")
                    {
                        if (argc >= 3)
                        {
                            QString subCommandType = QString::fromUtf8(argv[2]);

                            if (subCommandType == "goto")
                            {
                                QSharedPointer<TextEditorCommand::TextEditorGoto> _TextEditorGoto = QSharedPointer<TextEditorCommand::TextEditorGoto>::create(_TCL_Interp, _ModelMain);

                                resultValue = TCL_OK;
                                resultText = _TextEditorGoto->Help();
                            }
                            else
                            {
                                resultValue = TCL_ERROR;
                                resultText = QString("[ ERROR ] | Text Editor | Command error.\n"
                                    "    : No help for unknown command : %1\n"
                                    "    : Type \"help texteditor\" or \"? texteditor\" to get command information.").arg(commandType);
                            }
                        }
                        else
                        {
                            resultValue = TCL_OK;
                            resultText = Help();
                        }
                    }
                    else if (commandType == "goto")
                    {
                        QSharedPointer<TextEditorCommand::TextEditorGoto> _TextEditorGoto = QSharedPointer<TextEditorCommand::TextEditorGoto>::create(_TCL_Interp, _ModelMain);

                        _Result = _TextEditorGoto->Execute(argc, argv);

                        resultValue = _Result.first;
                        resultText = _Result.second;
                    }
                    else
                    {
                        resultValue = TCL_ERROR;
                        resultText = QString("[ ERROR ] | Text Editor | Command error.\n"
                            "    : Unknown command : %1\n"
                            "    : Type \"help texteditor\" or \"? texteditor\" to get command information.").arg(commandType);
                    }
                }
                else
                {
                    resultValue = TCL_ERROR;
                    resultText = QString("[ ERROR ] | Text Editor | Argument error.\n"
                        "    : Too few or many argument.\n"
                        "    : Type \"help texteditor\" or \"? texteditor\" to get command information.");
                }

                resW->SetValue(resultValue);
                resW->SetMsg(resultText);
                resR = QSharedPointer<ResponseR>(new ResponseR(resW));

                return resR;
            }

            void TextEditor::CmdDeleteProc()
            {

            }
        }
    }
}
