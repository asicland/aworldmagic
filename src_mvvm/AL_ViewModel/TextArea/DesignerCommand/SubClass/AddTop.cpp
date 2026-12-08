#include <AL_ViewModel/BuildOptions.h>
#include <AL_ViewModel/TextArea/DesignerCommand/ArgParse.h>
#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/AddTop.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            AddTop::AddTop(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain) :
                Base("addtop", "Add Top I/O on design schematic view.", tcl_Interp, Help())
            {
                _ProjectDesignHandler = modelMain->ModelProject()->GetProjectDesignHandler();
                _ProjectLibraryHandler = modelMain->ModelProject()->GetProjectLibraryHandler();
            }

            QString AddTop::Help()
            {
                // Changed: 17.09.2026 — Linux-style Usage help.

                QString helpText = QStringLiteral(
                        "Usage:\n"
                        "  addtop {Design Vendor} {Design Library} {Design Name} {Design Version} {I/O Vendor} {I/O Library} {I/O Name} {I/O Version} [master/slave/system] {Display Name}\n"
                        "\n"
                        "Add Top I/O on design schematic view.\n"
                        "Design's VLNV, I/O's VLNV, I/O Mode and Display Name are required.\n");

                return helpText;
            }

            //-----
            // Function: AddTop::CmdProc()
            // Changed: 17.09.2026 — Data args via ArgParse (design_*/io_*/mode/displayname).
            //-----
            QSharedPointer<ResponseR> AddTop::CmdProc(int argc, const char* argv[])
            {
                QSharedPointer<ResponseR> resR;
                QSharedPointer<ResponseW> resW(new ResponseW());

                int resultValue = TCL_ERROR;
                QString resultText = QString("[ ERROR ] | Add Top | Not intended error.\n"
                    "    : If you see this message, something not intended action has been occurred.\n"
                    "    : Please contact support center.");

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
                            QStringLiteral("design_vendor"),
                            QStringLiteral("design_library"),
                            QStringLiteral("design_name"),
                            QStringLiteral("design_version"),
                            QStringLiteral("io_vendor"),
                            QStringLiteral("io_library"),
                            QStringLiteral("io_name"),
                            QStringLiteral("io_version"),
                            QStringLiteral("mode"),
                            QStringLiteral("displayname"),
                        };
                        DashParseResult const dash =
                            ArgParse::ParseDashKeyValues(argc, argv, 1, allowedKeys);
                        if (!dash.Ok)
                        {
                            resultValue = TCL_ERROR;
                            resultText = QStringLiteral("Add Top: %1").arg(dash.Error);
                        }
                        else
                        {
                            QString const designVendor =
                                dash.Values.value(QStringLiteral("design_vendor")).trimmed();
                            QString const designLibrary =
                                dash.Values.value(QStringLiteral("design_library")).trimmed();
                            QString const designName =
                                dash.Values.value(QStringLiteral("design_name")).trimmed();
                            QString const designVersion =
                                dash.Values.value(QStringLiteral("design_version")).trimmed();
                            QString const ioVendor =
                                dash.Values.value(QStringLiteral("io_vendor")).trimmed();
                            QString const ioLibrary =
                                dash.Values.value(QStringLiteral("io_library")).trimmed();
                            QString const ioName =
                                dash.Values.value(QStringLiteral("io_name")).trimmed();
                            QString const ioVersion =
                                dash.Values.value(QStringLiteral("io_version")).trimmed();
                            QString const subcommandMode =
                                dash.Values.value(QStringLiteral("mode")).trimmed().toLower();
                            QString const subcommandDisplayName =
                                dash.Values.value(QStringLiteral("displayname")).trimmed();

                            if (designVendor.isEmpty() || designLibrary.isEmpty()
                                || designName.isEmpty() || designVersion.isEmpty()
                                || ioVendor.isEmpty() || ioLibrary.isEmpty()
                                || ioName.isEmpty() || ioVersion.isEmpty()
                                || subcommandMode.isEmpty() || subcommandDisplayName.isEmpty())
                            {
                                resultValue = TCL_ERROR;
                                resultText = QStringLiteral(
                                    "[ ERROR ] | Add Top | Argument error.\n"
                                    "    : -design_vendor/-design_library/-design_name/-design_version,\n"
                                    "      -io_vendor/-io_library/-io_name/-io_version,\n"
                                    "      -mode and -displayname are required.");
                            }
                            else
                            {
                                const QRegularExpression regExpDisplayName("^(?=.*[A-Za-z0-9])[A-Za-z0-9_-]+$");

                                VLNV designVLNV(
                                    VLNV::COMPONENT,
                                    designVendor,
                                    designLibrary,
                                    designName,
                                    designVersion);
                                VLNV designDesVLNV(
                                    VLNV::DESIGN,
                                    designVendor,
                                    designLibrary,
                                    designName + ".design",
                                    designVersion);
                                VLNV designDesCfgVLNV(
                                    VLNV::DESIGNCONFIGURATION,
                                    designVendor,
                                    designLibrary,
                                    designName + ".designcfg",
                                    designVersion);
                                VLNV ioVLNV(
                                    VLNV::BUSDEFINITION,
                                    ioVendor,
                                    ioLibrary,
                                    ioName,
                                    ioVersion);
                                VLNV ioAbsDefVLNV(
                                    VLNV::ABSTRACTIONDEFINITION,
                                    ioVendor,
                                    ioLibrary,
                                    ioName + ".absDef",
                                    ioVersion);

                                Q_UNUSED(designDesCfgVLNV);

                                if (!(_ProjectDesignHandler->contains(designVLNV)))
                                {
                                    resultValue = TCL_ERROR;
                                    resultText = QString("[ ERROR ] | Add Top | Target is not available.\n"
                                        "    : Design (.xml) file is not exist.");
                                }
                                else if (!(_ProjectDesignHandler->contains(designDesVLNV)))
                                {
                                    resultValue = TCL_ERROR;
                                    resultText = QString("[ ERROR ] | Add Top | Target is not available.\n"
                                        "    : Design (.design.xml) file is not exist.");
                                }
                                else if (!(_ProjectDesignHandler->contains(designDesVLNV)))
                                {
                                    resultValue = TCL_ERROR;
                                    resultText = QString("[ ERROR ] | Add Top | Target is not available.\n"
                                        "    : Design (.designcfg.xml) file is not exist.");
                                }
                                else if (!(_ProjectLibraryHandler->contains(ioVLNV)))
                                {
                                    resultValue = TCL_ERROR;
                                    resultText = QString("[ ERROR ] | Add Top | Target is not available.\n"
                                        "    : I/O (.xml) file is not exist.");
                                }
                                else if (!(_ProjectLibraryHandler->contains(ioAbsDefVLNV)))
                                {
                                    resultValue = TCL_ERROR;
                                    resultText = QString("[ ERROR ] | Add Top | Target is not available.\n"
                                        "    : I/O (.absDef.xml) file is not exist.");
                                }
                                else if (!((subcommandMode == "master") || (subcommandMode == "slave") || (subcommandMode == "system")))
                                {
                                    resultValue = TCL_ERROR;
                                    resultText = QString("[ ERROR ] | Add Top | Argument error.\n"
                                        "    : One of the I/O mode options [master/slave/system] can be selected.");
                                }
                                else if (!regExpDisplayName.match(subcommandDisplayName).hasMatch())
                                {
                                    resultValue = TCL_ERROR;
                                    resultText = QString("[ ERROR ] | Add Top | Argument error.\n"
                                        "    : Only alphabets, numbers, _ and - can be typed for Display Name.");
                                }
                                else
                                {
                                    // NOTE : Run AddTop function here
                                    // NOTE : Run AddTop function here
                                    // NOTE : Run AddTop function here

                                    resultValue = TCL_OK;
                                    resultText = QString("[ SYSTEM ] | Add Top | Done.");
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

            void AddTop::CmdDeleteProc()
            {

            }
        }
    }
}
