#pragma once

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace Sim
            {
                class Regression
                {
                private:
                    QSharedPointer<AL_Interface::ModelMain> _ModelMain;

                public:
                    /*!
                     * Default constructor. The model is attached by the other constructor.
                     * Added: 19.11.2026
                     */
                    Regression();

                    /*!
                     * Store the project model used before regression starts.
                     * Added: 19.11.2026
                     *
                     * @param [in] tcl_Interp Designer Shell interpreter. Unused.
                     * @param [in] modelMain Application model that owns the open project.
                     */
                    Regression(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain);

                    /*!
                     * Usage text for sim regression.
                     * Added: 19.11.2026
                     *
                     * @return Help text printed by help sim regression.
                     */
                    QString Help();

                    /*!
                     * Run sim regression -tb=<TestBench> -tc=<TestCase>.
                     * Added: 19.11.2026
                     *
                     * Emits signalProjectDesignSimulationTestCaseRegression. The select card is not opened.
                     *
                     * @param [in] argc Argument count. argv[0] is sim and argv[1] is regression.
                     * @param [in] argv Command arguments, including -tb= and -tc=.
                     * @return Tcl status and the selected names, or an error message.
                     */
                    QPair<int, QString> Execute(int argc, const char* argv[]);
                };
            }
        }
    }
}
