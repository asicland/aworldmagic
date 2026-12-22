#pragma once

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace Sdc
            {
                class SearchCmuOutInfo
                {
                private:
                    QSharedPointer<AL_Interface::ModelMain> _ModelMain;

                public:
                    /*!
                     * Default constructor. The model is attached by the other constructor.
                     * Added: 16.12.2026
                     */
                    SearchCmuOutInfo();

                    /*!
                     * Store the project model used to open the chip design.
                     * Added: 16.12.2026
                     *
                     * @param [in] tcl_Interp Designer Shell interpreter. Unused.
                     * @param [in] modelMain Application model that owns the open project.
                     */
                    SearchCmuOutInfo(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain);

                    // Changed: 16.12.2026 — Document optional -mode and -dir.
                    /*!
                     * Usage text for sdc search cmu_out_info.
                     * Added: 16.12.2026
                     *
                     * @return Help text printed by help sdc search cmu_out_info.
                     */
                    QString Help();

                    // Changed: 16.12.2026 — Optional -mode and -dir. Omitted values are all.
                    /*!
                     * Run sdc search cmu_out_info.
                     * Added: 16.12.2026
                     *
                     * Requires -chip_vlnv, -view, and -cmu_unit. -mode is master, slave,
                     * system, or all. -dir is in, out, inout, or all. Omitted filters are all.
                     * The bus type is asicland:if_clock:clock:1.0. The first line is the port count.
                     * Each following line is the bus name and one physical port.
                     * The list comes from DesignCommon, which uses DesignBase.
                     *
                     * @param [in] argc Argument count. argv[0] is sdc, argv[1] is search, argv[2] is cmu_out_info.
                     * @param [in] argv Command arguments.
                     * @return Tcl status and the printed text, or an error message.
                     */
                    QPair<int, QString> Execute(int argc, const char* argv[]);
                };
            }
        }
    }
}
