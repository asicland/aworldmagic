#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerCommand/ArgParse.h>
#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/AutoTop.h>



namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            AutoTop::AutoTop(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain) :
                Base("autotop", "Add Top I/O on design schematic view, automatically.", tcl_Interp, Help())
            {
                _ProjectDesignHandler = modelMain->ModelProject()->GetProjectDesignHandler();
            }

            QString AutoTop::Help()
            {
                // Changed: 17.09.2026 — Linux-style Usage help.

                QString helpText = QStringLiteral(
                        "Usage:\n"
                        "  autotop {Design Vendor} {Design Library} {Design Name} {Design Version}\n"
                        "\n"
                        "Add Top I/O on design schematic view, automatically.\n"
                        "Only specific I/O will be generated, for example : top_if, clock_if, ...etc.\n"
                        "Be aware, if there is no essential I/O files in project, it can cause missing file error on design schematic.\n");

                return helpText;
            }

            //-----
            // Function: AutoTop::CmdProc()
            // Changed: 17.09.2026 — Design VLNV via ArgParse -vendor/-library/-name/-version.
            //-----
            QSharedPointer<ResponseR> AutoTop::CmdProc(int argc, const char* argv[])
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
                        };
                        DashParseResult const dash =
                            ArgParse::ParseDashKeyValues(argc, argv, 1, allowedKeys);
                        if (!dash.Ok)
                        {
                            resultValue = TCL_ERROR;
                            resultText = QStringLiteral("Auto Top: %1").arg(dash.Error);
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

                            if (vendor.isEmpty() || library.isEmpty()
                                || name.isEmpty() || version.isEmpty())
                            {
                                resultValue = TCL_ERROR;
                                resultText = QStringLiteral(
                                    "[ ERROR ] | Auto Top | Argument error.\n"
                                    "    : -vendor/-library/-name/-version are required.");
                            }
                            else
                            {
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
                                    resultText = QString("[ ERROR ] | Auto Top | Target is not available.\n"
                                        "    : Design (.xml) file is not exist.");
                                }
                                else if (!(_ProjectDesignHandler->contains(designDesVLNV)))
                                {
                                    resultValue = TCL_ERROR;
                                    resultText = QString("[ ERROR ] | Auto Top | Target is not available.\n"
                                        "    : Design (.design.xml) file is not exist.");
                                }
                                else if (!(_ProjectDesignHandler->contains(designDesCfgVLNV)))
                                {
                                    resultValue = TCL_ERROR;
                                    resultText = QString("[ ERROR ] | Auto Top | Target is not available.\n"
                                        "    : Design (.designcfg.xml) file is not exist.");
                                }
                                else
                                {
                                    // NOTE : Run AutoTop function here
                                    // NOTE : Run AutoTop function here
                                    // NOTE : Run AutoTop function here

                                    resultValue = TCL_OK;
                                    resultText = QString("[ INFO ] | Auto Top | There could be some I/Os missing file error. Please check if essential I/O file is missing.");
                                    resultText = QString("[ SYSTEM ] | Auto Top | Done.");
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

            void AutoTop::CmdDeleteProc()
            {

            }
        }
    }
}
