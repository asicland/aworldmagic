#include <AL_ViewModel/BuildOptions.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_Comm/Validation/Library/Copy.h>
#include <AL_ViewModel/TextArea/DesignerCommand/ArgParse.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/PrjLib/PrjLibCopy.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace PrjLibCommand
            {
                PrjLibCopy::PrjLibCopy()
                {
                }

                //-----
                // Function: PrjLibCopy::PrjLibCopy()
                // Date: 05.11.2026
                // Keep the model so this subcommand matches the other shell commands.
                //-----
                PrjLibCopy::PrjLibCopy(Tcl_Interp* tclInterp, QSharedPointer<AL_Interface::ModelMain> modelMain)
                    : _ModelMain(modelMain)
                {
                    Q_UNUSED(tclInterp);
                }

                //-----
                // Function: PrjLibCopy::Help()
                // Date: 05.11.2026
                // Both VLNV options are vendor:library:name:version. The source document stays.
                //-----
                QString PrjLibCopy::Help()
                {
                    return QStringLiteral(
                        "Usage:\n"
                        "  prjlib copy -cur-vlnv=vendor:library:name:version -new-vlnv=vendor:library:name:version\n"
                        "\n"
                        "Copy a Project Library Component, Bus Definition, or Abstraction Definition.\n"
                        "The IP-XACT type is taken from the current VLNV in the Project Library.\n"
                        "The source stays. Existing Design and library references are not changed.\n"
                        "A Bus Definition copy also copies its Abstraction Definitions.\n"
                        "The command returns when the copy has started.\n");
                }

                //-----
                // Function: PrjLibCopy::Execute()
                // Date: 05.11.2026
                // Parse -cur-vlnv and -new-vlnv, validate, then emit the typed copy signal.
                //-----
                QPair<int, QString> PrjLibCopy::Execute(int argc, const char* argv[])
                {
                    static QSet<QString> const allowedKeys = {
                        QStringLiteral("cur-vlnv"),
                        QStringLiteral("new-vlnv"),
                    };
                    DashParseResult const dash = ArgParse::ParseDashKeyValues(argc, argv, 2, allowedKeys);
                    if (!dash.Ok)
                    {
                        return {
                            TCL_ERROR,
                            QStringLiteral("[ ERROR ] | prjlib copy | %1").arg(dash.Error)
                        };
                    }

                    bool const hasCurrent = dash.Values.contains(QStringLiteral("cur-vlnv"));
                    bool const hasNew = dash.Values.contains(QStringLiteral("new-vlnv"));
                    QList<VLNV> libraryVlnvs;
                    bool hasHandler = false;
                    AL_AwmApi::ProjectLibraryHandler* handler = AL_AwmApi::ProjectLibraryHandler::getInstance();
                    if (handler != nullptr)
                    {
                        hasHandler = true;
                        libraryVlnvs = handler->getAllVLNVs();
                    }
                    AL_Comm::Validation::Library::PreparedCopy const prepared =
                        AL_Comm::Validation::Library::Copy::PrepareFromDisplay(
                            hasCurrent,
                            dash.Values.value(QStringLiteral("cur-vlnv")),
                            hasNew,
                            dash.Values.value(QStringLiteral("new-vlnv")),
                            libraryVlnvs,
                            hasHandler);
                    if (prepared.Error != AL_Comm::Validation::Library::CopyError::None)
                    {
                        return {
                            TCL_ERROR,
                            QStringLiteral("[ ERROR ] | prjlib copy | %1")
                                .arg(AL_Comm::Validation::Library::Copy::Message(prepared.Error))
                        };
                    }

                    if (prepared.Current.getType() == VLNV::BUSDEFINITION)
                    {
                        QList<VLNV> children;
                        if (handler != nullptr)
                        {
                            handler->getChildren(children, prepared.Current);
                        }
                        AL_Comm::Validation::Library::CopyBusAbsCheck const absCheck =
                            AL_Comm::Validation::Library::Copy::ValidateBusAbs(
                                prepared.Dest, children, libraryVlnvs);
                        if (absCheck.Error != AL_Comm::Validation::Library::CopyError::None)
                        {
                            return {
                                TCL_ERROR,
                                QStringLiteral("[ ERROR ] | prjlib copy | %1")
                                    .arg(AL_Comm::Validation::Library::Copy::Message(absCheck.Error, absCheck.Detail))
                            };
                        }
                        emit AwmSignal2::GetInst()->signalProjectLibraryRequestCopyBusDefinitionVLNV(
                            prepared.Current, prepared.Dest);
                    }
                    else if (prepared.Current.getType() == VLNV::ABSTRACTIONDEFINITION)
                    {
                        emit AwmSignal2::GetInst()->signalProjectLibraryRequestCopyAbstractionDefinitionVLNV(
                            prepared.Current, prepared.Dest);
                    }
                    else if (prepared.Current.getType() == VLNV::COMPONENT)
                    {
                        emit AwmSignal2::GetInst()->signalProjectLibraryRequestCopyComponentVLNV(
                            prepared.Current, prepared.Dest);
                    }
                    else
                    {
                        return {
                            TCL_ERROR,
                            QStringLiteral("[ ERROR ] | prjlib copy | %1")
                                .arg(AL_Comm::Validation::Library::Copy::Message(
                                    AL_Comm::Validation::Library::CopyError::UnsupportedType))
                        };
                    }

                    return {
                        TCL_OK,
                        QStringLiteral("[ SYSTEM ] | prjlib copy | Copy started.")
                    };
                }
            }
        }
    }
}
