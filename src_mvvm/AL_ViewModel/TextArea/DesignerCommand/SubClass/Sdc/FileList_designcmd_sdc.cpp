#include <AL_ViewModel/BuildOptions.h>

#include <AL_Behavior/IPXActModels/Sdc.h>
#include <AL_Interface/Model.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Sdc/FileList.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace Sdc
            {
                //-----
                // Function: FileList::FileList()
                // Date: 12.12.2026
                // Leaves the model empty. The other constructor attaches it.
                //-----
                FileList::FileList()
                {
                }

                //-----
                // Function: FileList::FileList()
                // Date: 12.12.2026
                // Stores the application model. The interpreter is unused.
                //-----
                FileList::FileList(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain)
                {
                    Q_UNUSED(tcl_Interp);
                    _ModelMain = modelMain;
                }

                //-----
                // Function: FileList::Help()
                // Changed: 12.12.2026 — The first output line is the file count.
                // Date: 12.12.2026
                // Usage for sdc filelist.
                //-----
                QString FileList::Help()
                {
                    return QStringLiteral(
                        "List component files whose fileType is sdc.\n"
                        "\n"
                        "Usage:\n"
                        "  sdc filelist\n"
                        "\n"
                        "The first line is the file count. Each following line is\n"
                        "vendor:library:name:version and the stored file name.\n"
                        "The list is read from the open project library.\n");
                }

                //-----
                // Function: FileList::Execute()
                // Changed: 12.12.2026 — Print the file count before the file lines.
                // Date: 12.12.2026
                // Prints the SDC file list from AL_Behavior::IPXActModels::Sdc.
                //-----
                QPair<int, QString> FileList::Execute(int argc, const char* argv[])
                {
                    Q_UNUSED(argv);
                    if (argc != 2)
                    {
                        return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sdc | Argument error.\n"
                            "    : Too few or many argument.\n"
                            "    : Type \"help sdc\" or \"? sdc\" to get command information."));
                    }

                    if (_ModelMain.isNull() || _ModelMain->ModelProject().isNull())
                    {
                        return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sdc | Project is not open.\n"
                            "    : Open a project before listing sdc files."));
                    }

                    AL_Behavior::IPXActModels::Sdc const behaviorSdc(
                        _ModelMain->ModelProject()->GetProjectDesignHandler());
                    QVector<AL_Behavior::IPXActModels::Sdc::ComponentSdcFile> const files =
                        behaviorSdc.ListComponentSdcFiles(
                            _ModelMain->ModelProject()->GetProjectLibraryHandler());
                    // Changed: 12.12.2026 — First line is the number of sdc files.
                    QStringList lines;
                    lines.append(QStringLiteral("[ INFO ] | Sdc | filelist - %1").arg(files.size()));
                    if (files.isEmpty())
                    {
                        return qMakePair(TCL_OK, lines.join(QStringLiteral("\n")));
                    }

                    for (AL_Behavior::IPXActModels::Sdc::ComponentSdcFile const& file : files)
                    {
                        lines.append(file._ComponentVlnv.toString()
                            + QLatin1Char(' ')
                            + file._FileName);
                    }

                    return qMakePair(TCL_OK, lines.join(QStringLiteral("\n")));
                }
            }
        }
    }
}
