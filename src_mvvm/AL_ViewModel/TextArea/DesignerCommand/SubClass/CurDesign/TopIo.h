#pragma once

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace CurDesign
            {
                class TopIo
                {
                private:
                    QSharedPointer<AL_Interface::ModelMain> _ModelMain;

                public:
                    /*!
                     * Default constructor. The model is attached by the other constructor.
                     * Added: 17.12.2026
                     */
                    TopIo();

                    /*!
                     * Store the model used to read the focused design.
                     * Added: 17.12.2026
                     *
                     * @param [in] tcl_Interp Designer Shell interpreter. Unused.
                     * @param [in] modelMain Application model that owns the open project.
                     */
                    TopIo(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain);

                    /*!
                     * Usage text for curdesign topio.
                     * Added: 17.12.2026
                     *
                     * @return Help text printed by help curdesign topio.
                     */
                    QString Help();

                    // Changed: 17.12.2026 — A boundary bus is a bus interface on the focused design's component.
                    /*!
                     * Run curdesign topio.
                     * Added: 17.12.2026
                     *
                     * Requires -bus_name. -action is show, get, or set. An omitted
                     * -action is show. show prints port maps of that bus interface on
                     * the focused design's component. get and set only log the request.
                     *
                     * @param [in] argc Argument count. argv[0] is curdesign and argv[1] is topio.
                     * @param [in] argv Command arguments.
                     * @return Tcl status and the printed text, or an error message.
                     */
                    QPair<int, QString> Execute(int argc, const char* argv[]);
                };
            }
        }
    }
}
