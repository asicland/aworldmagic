#pragma once

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace CurDesign
            {
                class AdHocConnection
                {
                private:
                    QSharedPointer<AL_Interface::ModelMain> _ModelMain;

                public:
                    /*!
                     * Default constructor. The model is attached by the other constructor.
                     * Added: 17.12.2026
                     */
                    AdHocConnection();

                    /*!
                     * Store the model used to read the focused design.
                     * Added: 17.12.2026
                     *
                     * @param [in] tcl_Interp Designer Shell interpreter. Unused.
                     * @param [in] modelMain Application model that owns the open project.
                     */
                    AdHocConnection(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain);

                    /*!
                     * Usage text for curdesign adhoc_connection.
                     * Added: 17.12.2026
                     *
                     * @return Help text printed by help curdesign adhoc_connection.
                     */
                    QString Help();

                    /*!
                     * Run curdesign adhoc_connection.
                     * Added: 17.12.2026
                     *
                     * argv[0] is curdesign, argv[1] is adhoc_connection, and argv[2] is
                     * show, delete, route, help, or ?. Dash arguments start after that verb.
                     *
                     * @param [in] argc Argument count.
                     * @param [in] argv Command arguments.
                     * @return Tcl status and the printed text, or an error message.
                     */
                    QPair<int, QString> Execute(int argc, const char* argv[]);
                };
            }
        }
    }
}
