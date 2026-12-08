#include <AL_ViewModel/BuildOptions.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_Comm/Validation/Library/Rename.h>
#include <AL_ViewModel/TextArea/DesignerCommand/ArgParse.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/PrjLib/PrjLibRename.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace PrjLibCommand
            {
                PrjLibRename::PrjLibRename()
                {
                }

                //-----
                // Function: PrjLibRename::PrjLibRename()
                // Date: 05.11.2026
                // Keep the model so this subcommand matches the other shell commands.
                //-----
                PrjLibRename::PrjLibRename(Tcl_Interp* tclInterp, QSharedPointer<AL_Interface::ModelMain> modelMain)
                    : _ModelMain(modelMain)
                {
                    Q_UNUSED(tclInterp);
                }

                //-----
                // Function: PrjLibRename::Help()
                // Date: 05.11.2026
                // Both VLNV options are vendor:library:name:version. Design flags are always on.
                //-----
                QString PrjLibRename::Help()
                {
                    return QStringLiteral(
                        "Usage:\n"
                        "  prjlib rename -cur-vlnv=vendor:library:name:version -new-vlnv=vendor:library:name:version\n"
                        "\n"
                        "Rename a Project Library Component, Bus Definition, or Abstraction Definition.\n"
                        "The IP-XACT type is taken from the current VLNV in the Project Library.\n"
                        "Design references are updated. The command returns when the rename has started.\n");
                }

                //-----
                // Function: PrjLibRename::Execute()
                // Date: 05.11.2026
                // Parse -cur-vlnv and -new-vlnv, validate, then emit the typed rename signal.
                //-----
                QPair<int, QString> PrjLibRename::Execute(int argc, const char* argv[])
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
                            QStringLiteral("[ ERROR ] | prjlib rename | %1").arg(dash.Error)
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
                    AL_Comm::Validation::Library::PreparedRename const prepared =
                        AL_Comm::Validation::Library::Rename::PrepareFromDisplay(
                            hasCurrent,
                            dash.Values.value(QStringLiteral("cur-vlnv")),
                            hasNew,
                            dash.Values.value(QStringLiteral("new-vlnv")),
                            libraryVlnvs,
                            hasHandler);
                    if (prepared.Error != AL_Comm::Validation::Library::RenameError::None)
                    {
                        return {
                            TCL_ERROR,
                            QStringLiteral("[ ERROR ] | prjlib rename | %1")
                                .arg(AL_Comm::Validation::Library::Rename::Message(prepared.Error))
                        };
                    }

                    if (prepared.Current.getType() == VLNV::COMPONENT)
                    {
                        emit AwmSignal2::GetInst()->signalProjectLibraryRequestRenameComponentVLNV(
                            prepared.Current, prepared.Dest, true);
                    }
                    else if (prepared.Current.getType() == VLNV::BUSDEFINITION)
                    {
                        emit AwmSignal2::GetInst()->signalProjectLibraryRequestRenameBusDefinitionVLNV(
                            prepared.Current, prepared.Dest, true, true);
                    }
                    else if (prepared.Current.getType() == VLNV::ABSTRACTIONDEFINITION)
                    {
                        emit AwmSignal2::GetInst()->signalProjectLibraryRequestRenameAbstractionDefinitionVLNV(
                            prepared.Current, prepared.Dest, true, true);
                    }
                    else
                    {
                        return {
                            TCL_ERROR,
                            QStringLiteral("[ ERROR ] | prjlib rename | %1")
                                .arg(AL_Comm::Validation::Library::Rename::Message(
                                    AL_Comm::Validation::Library::RenameError::UnsupportedType))
                        };
                    }

                    return {
                        TCL_OK,
                        QStringLiteral("[ SYSTEM ] | prjlib rename | Rename started.")
                    };
                }
            }
        }
    }
}
