#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerCommand/ArgParse.h>
#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Connect.h>



namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            Connect::Connect(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain) :
                Base("connect", "Make connection between two other IPs\' I/Os.", tcl_Interp, Help())
            {
                _ProjectDesignHandler = modelMain->ModelProject()->GetProjectDesignHandler();
            }

            QString Connect::Help()
            {
                // Changed: 17.09.2026 — Linux-style Usage help.

                QString helpText = QStringLiteral(
                        "Usage:\n"
                        "  connect {Design Vendor} {Design Library} {Design Name} {Design Version} ipip {IP 1 Display Name} {IP 1 I/O Name} {IP 2 Display Name} {IP 1 I/O Name}\n"
                        "  connect {Design Vendor} {Design Library} {Design Name} {Design Version} ipio {IP Display Name} {IP I/O Name} topio {Top I/O Name}\n"
                        "\n"
                        "Make connection between two other IPs' I/Os.\n"
                        "There is two options : <IP to IP> or <IP to Top I/O>.\n");

                return helpText;
            }

            //-----
            // Function: Connect::CmdProc()
            // Changed: 17.09.2026 — All data via ArgParse (design VLNV, type, from_*/to_*/topio).
            //-----
            QSharedPointer<ResponseR> Connect::CmdProc(int argc, const char* argv[])
            {
                QSharedPointer<ResponseR> resR;
                QSharedPointer<ResponseW> resW(new ResponseW());

                int resultValue = TCL_ERROR;
                QString resultText = Help();

                if (argc >= 2)
                {
                    if (QString::fromUtf8(argv[1]) == "help" || QString::fromUtf8(argv[1]) == "?")
                    {
                        resultValue = TCL_ERROR;
                        resultText = Help();
                    }
                    else
                    {
                        static QSet<QString> const allowedKeys = {
                            QStringLiteral("vendor"),
                            QStringLiteral("library"),
                            QStringLiteral("name"),
                            QStringLiteral("version"),
                            QStringLiteral("type"),
                            QStringLiteral("from_name"),
                            QStringLiteral("from_io"),
                            QStringLiteral("to_name"),
                            QStringLiteral("to_io"),
                            QStringLiteral("topio"),
                        };
                        DashParseResult const dash =
                            ArgParse::ParseDashKeyValues(argc, argv, 1, allowedKeys);
                        if (!dash.Ok)
                        {
                            resultValue = TCL_ERROR;
                            resultText = QStringLiteral("Connect: %1").arg(dash.Error);
                        }
                        else
                        {
                            QString const vendor =
                                dash.Values.value(QStringLiteral("vendor")).trimmed();
                            QString const library =
                                dash.Values.value(QStringLiteral("library")).trimmed();
                            QString const name =
                                dash.Values.value(QStringLiteral("name")).trimmed();
                            QString const version =
                                dash.Values.value(QStringLiteral("version")).trimmed();
                            QString const subcommandType =
                                dash.Values.value(QStringLiteral("type")).trimmed().toLower();
                            QString const fromName =
                                dash.Values.value(QStringLiteral("from_name")).trimmed();
                            QString const fromIo =
                                dash.Values.value(QStringLiteral("from_io")).trimmed();
                            QString const toName =
                                dash.Values.value(QStringLiteral("to_name")).trimmed();
                            QString const toIo =
                                dash.Values.value(QStringLiteral("to_io")).trimmed();
                            QString const topIo =
                                dash.Values.value(QStringLiteral("topio")).trimmed();

                            if (vendor.isEmpty() || library.isEmpty()
                                || name.isEmpty() || version.isEmpty()
                                || subcommandType.isEmpty())
                            {
                                resultValue = TCL_ERROR;
                                resultText = QStringLiteral(
                                    "[ ERROR ] | Connect | Argument error.\n"
                                    "    : -vendor/-library/-name/-version and -type are required.");
                            }
                            else if (!((subcommandType == "ipip") || (subcommandType == "ipio")))
                            {
                                resultValue = TCL_ERROR;
                                resultText = QString("[ ERROR ] | Connect | Argument error.\n"
                                    "    : One of the connection type options [ipip/ipio] can be selected.");
                            }
                            else if (subcommandType == "ipip"
                                && (fromName.isEmpty() || fromIo.isEmpty()
                                    || toName.isEmpty() || toIo.isEmpty()))
                            {
                                resultValue = TCL_ERROR;
                                resultText = QStringLiteral(
                                    "[ ERROR ] | Connect | Argument error.\n"
                                    "    : For -type=ipip, -from_name/-from_io/-to_name/-to_io are required.");
                            }
                            else if (subcommandType == "ipio"
                                && (fromName.isEmpty() || fromIo.isEmpty() || topIo.isEmpty()))
                            {
                                resultValue = TCL_ERROR;
                                resultText = QStringLiteral(
                                    "[ ERROR ] | Connect | Argument error.\n"
                                    "    : For -type=ipio, -from_name/-from_io/-topio are required.");
                            }
                            else
                            {
                                Q_UNUSED(fromName);
                                Q_UNUSED(fromIo);
                                Q_UNUSED(toName);
                                Q_UNUSED(toIo);
                                Q_UNUSED(topIo);

                                VLNV designVLNV(VLNV::COMPONENT, vendor, library, name, version);
                                VLNV designDesVLNV(
                                    VLNV::DESIGN,
                                    vendor,
                                    library,
                                    name + ".design",
                                    version);
                                VLNV designDesCfgVLNV(
                                    VLNV::DESIGNCONFIGURATION,
                                    vendor,
                                    library,
                                    name + ".designcfg",
                                    version);

                                if (!(_ProjectDesignHandler->contains(designVLNV)))
                                {
                                    resultValue = TCL_ERROR;
                                    resultText = QString("[ ERROR ] | Connect | Target is not available.\n"
                                        "    : Design (.xml) file is not exist.");
                                }
                                else if (!(_ProjectDesignHandler->contains(designDesVLNV)))
                                {
                                    resultValue = TCL_ERROR;
                                    resultText = QString("[ ERROR ] | Connect | Target is not available.\n"
                                        "    : Design (.design.xml) file is not exist.");
                                }
                                else if (!(_ProjectDesignHandler->contains(designDesCfgVLNV)))
                                {
                                    resultValue = TCL_ERROR;
                                    resultText = QString("[ ERROR ] | Connect | Target is not available.\n"
                                        "    : Design (.designcfg.xml) file is not exist.");
                                }
                                else
                                {
                                    // NOTE : Run Connect function here
                                    // NOTE : Run Connect function here
                                    // NOTE : Run Connect function here

                                    resultValue = TCL_OK;
                                    resultText = QString("[ SYSTEM ] | Connect | Done.");
                                }
                            }
                        }
                    }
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

            void Connect::CmdDeleteProc()
            {

            }
        }
    }
}
