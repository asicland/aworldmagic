#pragma once

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace Sdc
            {
                class SearchRstSyncFfObj
                {
                private:
                    QSharedPointer<AL_Interface::ModelMain> _ModelMain;

                public:
                    /*!
                     * Default constructor. The model is attached by the other constructor.
                     * Added: 16.12.2026
                     */
                    SearchRstSyncFfObj();

                    /*!
                     * Store the project model used to open the design root.
                     * Added: 16.12.2026
                     *
                     * @param [in] tcl_Interp Designer Shell interpreter. Unused.
                     * @param [in] modelMain Application model that owns the open project.
                     */
                    SearchRstSyncFfObj(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain);

                    /*!
                     * Usage text for sdc search rst_sync_ff_obj.
                     * Added: 16.12.2026
                     *
                     * @return Help text printed by help sdc search rst_sync_ff_obj.
                     */
                    QString Help();

                    /*!
                     * Run sdc search rst_sync_ff_obj.
                     * Added: 16.12.2026
                     *
                     * Requires -design_root_vlnv and -comp_vlnv. The first line is the
                     * instance count. Each following line is one hierarchical instance path.
                     * The list comes from DesignCommon, which uses DesignBase.
                     *
                     * @param [in] argc Argument count. argv[0] is sdc, argv[1] is search, argv[2] is rst_sync_ff_obj.
                     * @param [in] argv Command arguments.
                     * @return Tcl status and the printed text, or an error message.
                     */
                    QPair<int, QString> Execute(int argc, const char* argv[]);
                };
            }
        }
    }
}
