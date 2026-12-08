#pragma once

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace Sim
            {
                class TestCase
                {
                private:
                    QSharedPointer<AL_Interface::ModelMain> _ModelMain;

                public:
                    /*!
                     * Default constructor. The model is attached by the other constructor.
                     * Added: 19.11.2026
                     */
                    TestCase();

                    /*!
                     * Store the project model used to read the test-case config.
                     * Added: 19.11.2026
                     *
                     * @param [in] tcl_Interp Designer Shell interpreter. Unused.
                     * @param [in] modelMain Application model that owns the open project.
                     */
                    TestCase(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain);

                    /*!
                     * Usage text for sim tc.
                     * Added: 19.11.2026
                     *
                     * @return Help text printed by help sim tc.
                     */
                    QString Help();

                    // Changed: 19.11.2026 — Also runs sim tc list with an optional -filter wildcard.
                    /*!
                     * Run sim tc filename, sim tc path, sim tc all, or sim tc list.
                     * Added: 19.11.2026
                     *
                     * sim tc list prints one test-case name per line. -filter uses the same
                     * wildcard as the regression select card. An empty filter and "*" show every name.
                     *
                     * @param [in] argc Argument count. argv[0] is sim, argv[1] is tc, argv[2] is the subcommand.
                     * @param [in] argv Command arguments. sim tc list may include -filter=.
                     * @return Tcl status and the printed text, or an error message.
                     */
                    QPair<int, QString> Execute(int argc, const char* argv[]);
                };
            }
        }
    }
}
