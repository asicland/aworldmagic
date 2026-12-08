#pragma once

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace Client
            {
                class RegressionSelect
                {
                private:
                    QSharedPointer<AL_Interface::ModelMain> _ModelMain;

                public:
                    /*!
                     * Default constructor. The model is attached by the other constructor.
                     * Added: 19.11.2026
                     */
                    RegressionSelect();

                    /*!
                     * Store the project model used to read the test bench and test cases.
                     * Added: 19.11.2026
                     *
                     * @param [in] tcl_Interp Designer Shell interpreter. Unused.
                     * @param [in] modelMain Application model that owns the open project.
                     */
                    RegressionSelect(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain);

                    /*!
                     * Usage text for client regression test_select_dialog.
                     * Added: 19.11.2026
                     *
                     * @return Help text printed by help client regression.
                     */
                    QString Help();

                    /*!
                     * Open the Simulation Regression select dialog and print the result.
                     * Added: 19.11.2026
                     *
                     * Requires an open project. Cancel prints a canceled line. OK prints the
                     * selected test bench and the selected test-case names.
                     *
                     * @param [in] argc Argument count. argv[0] is client, argv[1] is regression,
                     *                  argv[2] is test_select_dialog.
                     * @param [in] argv Command arguments.
                     * @return Tcl status and the printed selection, or an error message.
                     */
                    QPair<int, QString> Execute(int argc, const char* argv[]);
                };
            }
        }
    }
}
