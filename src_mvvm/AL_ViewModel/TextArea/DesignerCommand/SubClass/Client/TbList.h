#pragma once

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace Client
            {
                class TbList
                {
                private:
                    QSharedPointer<AL_Interface::ModelMain> _ModelMain;

                public:
                    /*!
                     * Default constructor. The model is attached by the other constructor.
                     * Added: 19.11.2026
                     */
                    TbList();

                    /*!
                     * Store the project model used to read the test-bench config.
                     * Added: 19.11.2026
                     *
                     * @param [in] tcl_Interp Designer Shell interpreter. Unused.
                     * @param [in] modelMain Application model that owns the open project.
                     */
                    TbList(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain);

                    /*!
                     * Usage text for client tb list.
                     * Added: 19.11.2026
                     *
                     * @return Help text printed by help client tb.
                     */
                    QString Help();

                    // Changed: 19.11.2026 — Names come from AL_Behavior::Client::Utils::TestBench::List.
                    // An empty list is printed as the no-match info line.
                    /*!
                     * List remote test-bench directories whose names match test_bench.tb_name.
                     * Added: 19.11.2026
                     *
                     * Requires an open project. Asks the remote server for child directories of
                     * the resolved test_bench.tb_path and keeps names that match the raw tb_name.
                     *
                     * @param [in] argc Argument count. argv[0] is client, argv[1] is tb, argv[2] is list.
                     * @param [in] argv Command arguments.
                     * @return Tcl status and the printed name list, or an error message.
                     */
                    QPair<int, QString> Execute(int argc, const char* argv[]);
                };
            }
        }
    }
}
