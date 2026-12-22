#pragma once

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace CurDesign
            {
                class BusConnection
                {
                private:
                    QSharedPointer<AL_Interface::ModelMain> _ModelMain;

                public:
                    /*!
                     * Default constructor. The model is attached by the other constructor.
                     * Added: 17.12.2026
                     */
                    BusConnection();

                    /*!
                     * Store the model used to read the focused design.
                     * Added: 17.12.2026
                     *
                     * @param [in] tcl_Interp Designer Shell interpreter. Unused.
                     * @param [in] modelMain Application model that owns the open project.
                     */
                    BusConnection(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain);

                    /*!
                     * Usage text for curdesign bus_connection.
                     * Added: 17.12.2026
                     *
                     * @return Help text printed by help curdesign bus_connection.
                     */
                    QString Help();

                    /*!
                     * Run curdesign bus_connection.
                     * Added: 17.12.2026
                     *
                     * argv[0] is curdesign and argv[1] is bus_connection.
                     * show all is argv[2] and argv[3].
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
