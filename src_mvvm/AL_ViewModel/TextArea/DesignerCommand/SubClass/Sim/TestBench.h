#pragma once

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace Sim
            {
                class TestBench
                {
                private:
                    QSharedPointer<AL_Interface::ModelMain> _ModelMain;

                public:
                    /*!
                     * Default constructor. The model is attached by the other constructor.
                     * Added: 19.11.2026
                     */
                    TestBench();

                    /*!
                     * Store the project model used to read the test-bench config.
                     * Added: 19.11.2026
                     *
                     * @param [in] tcl_Interp Designer Shell interpreter. Unused.
                     * @param [in] modelMain Application model that owns the open project.
                     */
                    TestBench(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain);

                    // Changed: 20.11.2026 — Usage includes sim tb delete -name=.
                    // Changed: 20.11.2026 — Usage includes bare sim tb option, which prints every file-sync flag.
                    // Changed: 20.11.2026 — Usage includes sim tb option -name= -action= and sim tb option -gui.
                    // Changed: 19.11.2026 — Usage includes sim tb build -vlnv= -view=.
                    /*!
                     * Usage text for sim tb filename, sim tb sh, sim tb list, sim tb delete, sim tb build, and sim tb option.
                     * Added: 19.11.2026
                     *
                     * @return Help text printed by help sim tb.
                     */
                    QString Help();

                    // Changed: 20.11.2026 — Also runs sim tb delete -name=.
                    // Changed: 20.11.2026 — sim tb option with no arguments prints every file-sync flag.
                    // Changed: 20.11.2026 — Also runs sim tb option -name= -action= and sim tb option -gui.
                    // Changed: 19.11.2026 — Also runs sim tb build -vlnv= -view=. Legacy stays unchecked.
                    // Changed: 19.11.2026 — Also runs sim tb list, the same remote directory list as client tb list.
                    /*!
                     * Run sim tb filename, sim tb sh, sim tb list, sim tb delete, sim tb build, or sim tb option.
                     * Added: 19.11.2026
                     *
                     * sim tb list prints remote test-bench directory names that match test_bench.tb_name.
                     * sim tb delete removes one remote test-bench directory by exact name.
                     * sim tb build starts Make TestBench for that system component and view.
                     * The select card is not opened.
                     * sim tb option with no arguments prints every file-sync flag.
                     * -name shows or sets one Windows flag. -gui opens the option dialog.
                     *
                     * @param [in] argc Argument count. argv[0] is sim, argv[1] is tb, argv[2] is the subcommand.
                     * @param [in] argv Command arguments.
                     * @return Tcl status and the printed text, or an error message.
                     */
                    QPair<int, QString> Execute(int argc, const char* argv[]);
                };
            }
        }
    }
}
