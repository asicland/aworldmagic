#pragma once

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace CurDesign
            {
                class Vlnv
                {
                private:
                    QSharedPointer<AL_Interface::ModelMain> _ModelMain;

                public:
                    /*!
                     * Default constructor. The model is attached by the other constructor.
                     * Added: 17.12.2026
                     */
                    Vlnv();

                    /*!
                     * Store the model used to read the focused design tab.
                     * Added: 17.12.2026
                     *
                     * @param [in] tcl_Interp Designer Shell interpreter. Unused.
                     * @param [in] modelMain Application model that owns the open windows.
                     */
                    Vlnv(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain);

                    /*!
                     * Usage text for curdesign vlnv.
                     * Added: 17.12.2026
                     *
                     * @return Help text printed by help curdesign vlnv.
                     */
                    QString Help();

                    /*!
                     * Run curdesign vlnv.
                     * Added: 17.12.2026
                     *
                     * Prints the design VLNV and the component VLNV of the focused
                     * DesignWidget or ComponentEditor tab.
                     *
                     * @param [in] argc Argument count. argv[0] is curdesign and argv[1] is vlnv.
                     * @param [in] argv Command arguments.
                     * @return Tcl status and the printed text, or an error message.
                     */
                    QPair<int, QString> Execute(int argc, const char* argv[]);
                };
            }
        }
    }
}
