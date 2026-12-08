#include <AL_ViewModel/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_ViewModel/TextArea/DesignerCommand/ArgParse.h>
#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/DebugTcl.h>


namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            /*
            menu enable command :
                #debugtcl menu enable [menu number]
            */

            DebugTcl::DebugTcl(Tcl_Interp* tcl_Interp) :
                Base("debugtcl", "description debugtcl", tcl_Interp, Help())
            {

            }

            QString DebugTcl::Help()
            {
                // Changed: 17.09.2026 — Linux-style Usage help.

                QString helpText = QStringLiteral(
                        "Call design shell\\'s debugging functions.\n"
                        "Some menus, buttons or functions can be checked by using this command.\n"
                        "\n"
                        "Commands:\n"
                        "  debugtcl\n"
                        "  debugtcl menu {action} {target ID}\n");

                return helpText;
            }

            QSharedPointer<ResponseR> DebugTcl::CmdProc(int argc, const char* argv[])
            {
                QSharedPointer<ResponseR> resR;
                QSharedPointer<ResponseW> resW(new ResponseW());

                int resultValue = TCL_ERROR;
                QString resultText = Help();

                if (argc >= 2)
                {
                    QString subcommand = QString::fromUtf8(argv[1]).toLower();

                    if (QString::fromUtf8(argv[1]) == "help" || QString::fromUtf8(argv[1]) == "?")
                    {
                        resultValue = TCL_ERROR;
                        resultText = Help();
                    }
                    else if (subcommand == "menu")
                    {
                        // Changed: 17.09.2026 — menu action stays positional; target id via -id=.
                        if (argc < 3)
                        {
                            resultValue = TCL_ERROR;
                            resultText = QString("[ ERROR ] | Debug Tcl | Argument error.\n"
                                "    : Unknown argument.");
                        }
                        else
                        {
                            QString arg0 = QString::fromUtf8(argv[2]).toLower();
                            static QSet<QString> const allowedKeys = {
                                QStringLiteral("id"),
                            };
                            DashParseResult const dash =
                                ArgParse::ParseDashKeyValues(argc, argv, 3, allowedKeys);
                            if (!dash.Ok)
                            {
                                resultValue = TCL_ERROR;
                                resultText = QStringLiteral("Debug Tcl: %1").arg(dash.Error);
                            }
                            else
                            {
                                QString const idToken = dash.Values.value(QStringLiteral("id")).trimmed();
                                if (idToken.isEmpty())
                                {
                                    resultValue = TCL_ERROR;
                                    resultText = QString("[ ERROR ] | Debug Tcl | Argument error.\n"
                                        "    : -id= is required.");
                                }
                                else
                                {
                                    resR = this->CmdProc_Menu(arg0, idToken);
                                    resW->SetValue(resR->GetValue());
                                    resW->SetMsg(resR->GetMsg());
                                    return resR;
                                }
                            }
                        }
                    }
                    else
                    {
                        resultValue = TCL_ERROR;
                        resultText = QString("[ ERROR ] | Debug Tcl | Argument error.\n"
                            "    : Unknown argument.");
                    }
                }
                else if (argc == 1)
                {
                    resultValue = TCL_OK;
                    resultText = QString("[ SYSTEM ] | Debug Tcl | Tcl Interpreter is Online.");
                }
                else
                {
                    resultValue = TCL_ERROR;
                    resultText = Help();
                }

                resW->SetValue(resultValue);
                resW->SetMsg(resultText);
                resR = QSharedPointer<ResponseR>(new ResponseR(resW));
                
                return resR;
            }

            void DebugTcl::CmdDeleteProc()
            {

            }
            
            QSharedPointer<ResponseR> DebugTcl::CmdProc_Menu(const QString& action, const QString& menuNumberString)
            {
                QSharedPointer<ResponseR> resR;
                QSharedPointer<ResponseW> resW(new ResponseW());

                int resultValue = TCL_ERROR;
                QString resultText = Help();

                int menuNumber = -1;  // -1 indicates not specified
                bool ok;

                menuNumber = menuNumberString.toInt(&ok);

                if (!ok)
                {
                    resultValue = TCL_ERROR;
                    resultText = QString("[ ERROR ] | Debug Tcl | Argument error.\n"
                        "    : Invalid debug action : '%1'").arg(menuNumberString);
                }
                else
                {
                    if (action == "enable")
                    {
                        resultValue = TCL_OK;
                        resultText = QString("[ SYSTEM ] | Debug Tcl | Cmd=[debugtcl menu enable %1]  emit AwmSignal::GetInst()->signalMenuRequestEnabled(%1, true)").arg(menuNumber);

                        emit AwmSignal::GetInst()->signalMenuRequestEnabled((EMainMenu)menuNumber, true, 0);
                    }
                    else if (action == "disable")
                    {
                        resultValue = TCL_OK;
                        resultText = QString("[ SYSTEM ] | Debug Tcl | Cmd=[debugtcl menu disable %1]  emit AwmSignal::GetInst()->signalMenuRequestEnabled(%1, false)").arg(menuNumber);

                        emit AwmSignal::GetInst()->signalMenuRequestEnabled((EMainMenu)menuNumber, false, 0);
                    }
                    else if (action == "check")
                    {
                        resultValue = TCL_OK;
                        resultText = QString("[ SYSTEM ] | Debug Tcl | Cmd=[debugtcl menu check %1]  emit AwmSignal::GetInst()->signalMenuRequestChecked(%1, true)").arg(menuNumber);

                        emit AwmSignal::GetInst()->signalMenuRequestChecked((EMainMenu)menuNumber, true, 0);
                    }
                    else if (action == "uncheck")
                    {
                        resultValue = TCL_OK;
                        resultText = QString("[ SYSTEM ] | Debug Tcl | Cmd=[debugtcl menu uncheck %1]  emit AwmSignal::GetInst()->signalMenuRequestChecked(%1, false)").arg(menuNumber);
                        
                        emit AwmSignal::GetInst()->signalMenuRequestChecked((EMainMenu)menuNumber, false, 0);
                    }
                    else
                    {
                        resultValue = TCL_ERROR;
                        resultText = QStringLiteral(
                            "Unknown action: '%1'\n"
                            "\n"
                            "Usage:\n"
                            "  debugtcl\n"
                            "  debugtcl menu ACTION TARGET_ID")
                            .arg(action);
                    }
                }

                resW->SetValue(resultValue);
                resW->SetMsg(resultText);
                resR = QSharedPointer<ResponseR>(new ResponseR(resW));

                return resR;
            }
        } // end of 'namespace DesignerCommand'
    }
}
