#pragma once

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace Sdc
            {
                class FileList
                {
                private:
                    QSharedPointer<AL_Interface::ModelMain> _ModelMain;

                public:
                    /*!
                     * Default constructor. The model is attached by the other constructor.
                     * Added: 12.12.2026
                     */
                    FileList();

                    /*!
                     * Store the project model used to read the project library.
                     * Added: 12.12.2026
                     *
                     * @param [in] tcl_Interp Designer Shell interpreter. Unused.
                     * @param [in] modelMain Application model that owns the open project.
                     */
                    FileList(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain);

                    /*!
                     * Usage text for sdc filelist.
                     * Added: 12.12.2026
                     *
                     * @return Help text printed by help sdc filelist.
                     */
                    QString Help();

                    /*!
                     * Run sdc filelist.
                     * Changed: 12.12.2026 — The first printed line is the file count.
                     * Added: 12.12.2026
                     *
                     * The first line is the file count. Each following line is one component
                     * file whose fileType is sdc. The file list comes from
                     * AL_Behavior::IPXActModels::Sdc.
                     *
                     * @param [in] argc Argument count. argv[0] is sdc and argv[1] is filelist.
                     * @param [in] argv Command arguments.
                     * @return Tcl status and the printed text, or an error message.
                     */
                    QPair<int, QString> Execute(int argc, const char* argv[]);
                };
            }
        }
    }
}
