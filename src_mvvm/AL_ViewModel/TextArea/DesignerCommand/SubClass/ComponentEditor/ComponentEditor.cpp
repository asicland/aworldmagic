#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/ComponentEditor/ComponentEditor.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/ComponentEditor/ComponentEditorCur.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/ComponentEditor/BusInterface/ComponentEditor_businterface.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/ComponentEditor/BusInterface/PortMaps/ComponentEditor_portmap.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            ComponentEditor::ComponentEditor(
                Tcl_Interp* tcl_Interp,
                QSharedPointer<AL_Interface::ModelMain> modelMain) :
                Base("componenteditor", "Component Editor related command set.", tcl_Interp, Help())
            {
                _TCL_Interp = tcl_Interp;
                _ModelMain = modelMain;
            }

            QString ComponentEditor::Help()
            {
                // Changed: 05.10.2026 — Usage points at "help componenteditor" instead of "componenteditor [help/?]".
                // Changed: 17.09.2026 — Linux-style Usage help.

                return QStringLiteral(
                        "Component Editor related command set.\n"
                        "\n"
                        "Commands:\n"
                        "  - help componenteditor [SUBCOMMAND] : Get information about a subcommand.\n"
                        "  - componenteditor cur : Commands for the focused Component Editor tab.\n");
            }

            QSharedPointer<ResponseR> ComponentEditor::CmdProc(int argc, const char* argv[])
            {
                QSharedPointer<ResponseR> resR;
                QSharedPointer<ResponseW> resW(new ResponseW());

                int resultValue = TCL_ERROR;
                QString resultText = QString("[ ERROR ] | ComponentEditor | Not intended error.\n"
                    "    : Something not intended action has been occurred.\n"
                    "    : Please contact support center.");

                if (argc >= 2) {
                    const QString commandType = QString::fromUtf8(argv[1]);

                    if (commandType == QStringLiteral("help") || commandType == QStringLiteral("?")) {
                        if (argc >= 3) {
                            const QString subCommandType = QString::fromUtf8(argv[2]);

                            if (subCommandType == QStringLiteral("cur")) {
                                ComponentEditorCommand::ComponentEditorCur cmd(nullptr, _ModelMain);
                                // Changed: 05.10.2026 — "help componenteditor cur <nested>" reaches the nested help branch.
                                // Nested topic after cur, empty when help stops at cur. Added: 05.10.2026
                                const QString nestedName = (argc >= 4) ? QString::fromUtf8(argv[3]) : QString();
                                if (nestedName == QStringLiteral("businterface")) {
                                    // argv storage for cur Execute; pointers stay valid for the call. Added: 05.10.2026
                                    const QByteArray commandName = QByteArrayLiteral("componenteditor");
                                    const QByteArray curName = QByteArrayLiteral("cur");
                                    const QByteArray helpVerb = QByteArrayLiteral("help");
                                    QVector<const char*> nestedArgv;
                                    nestedArgv.reserve(argc);
                                    nestedArgv.append(commandName.constData());
                                    nestedArgv.append(curName.constData());
                                    for (int index = 3; index < argc; ++index)
                                        nestedArgv.append(argv[index]);
                                    nestedArgv.append(helpVerb.constData());
                                    // Changed: 05.10.2026 — data() is const char**; constData() is const char* const* and does not match Execute.
                                    const QPair<int, QString> nested = cmd.Execute(static_cast<int>(nestedArgv.size()), nestedArgv.data());
                                    resultValue = nested.first;
                                    resultText = nested.second;
                                }
                                else {
                                    resultValue = TCL_OK;
                                    resultText = cmd.Help();
                                }
                            }
                            else if (subCommandType == QStringLiteral("businterface")) {
                                ComponentEditorCommand::ComponentEditor_businterface cmd(nullptr, _ModelMain);
                                resultValue = TCL_OK;
                                resultText = cmd.Help();
                            }
                            else if (subCommandType == QStringLiteral("portmap")) {
                                ComponentEditorCommand::ComponentEditor_portmap cmd(nullptr, _ModelMain);
                                resultValue = TCL_OK;
                                resultText = cmd.Help();
                            }
                            else {
                                resultValue = TCL_ERROR;
                                resultText = QString("[ ERROR ] | ComponentEditor | Command error.\n"
                                    "    : No help for unknown command : %1\n"
                                    "    : Type \"help componenteditor\" or \"? componenteditor\" to get command information.")
                                    .arg(subCommandType);
                            }
                        }
                        else {
                            resultValue = TCL_OK;
                            resultText = Help();
                        }
                    }
                    else if (commandType == QStringLiteral("cur")) {
                        ComponentEditorCommand::ComponentEditorCur cmd(nullptr, _ModelMain);
                        _Result = cmd.Execute(argc, argv);
                        resultValue = _Result.first;
                        resultText = _Result.second;
                    }
                    else {
                        resultValue = TCL_ERROR;
                        resultText = QString("[ ERROR ] | ComponentEditor | Command error.\n"
                            "    : Unknown command : %1\n"
                            "    : Type \"help componenteditor\" or \"? componenteditor\" to get command information.")
                            .arg(commandType);
                    }
                }
                else {
                    resultValue = TCL_ERROR;
                    resultText = QString("[ ERROR ] | ComponentEditor | Argument error.\n"
                        "    : Too few or many argument.\n"
                        "    : Type \"help componenteditor\" or \"? componenteditor\" to get command information.");
                }

                resW->SetValue(resultValue);
                resW->SetMsg(resultText);
                resR = QSharedPointer<ResponseR>(new ResponseR(resW));

                return resR;
            }

            void ComponentEditor::CmdDeleteProc()
            {
            }
        }
    }
}
