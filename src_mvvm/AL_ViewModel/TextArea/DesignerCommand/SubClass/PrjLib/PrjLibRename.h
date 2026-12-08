#pragma once

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace PrjLibCommand
            {
                /*!
                 * Designer Shell: prjlib rename -cur-vlnv= -new-vlnv=.
                 * Added: 05.11.2026
                 *
                 * Design-update flags are all true. TCL_OK means the rename signal
                 * was sent, not that the worker finished.
                 */
                class PrjLibRename
                {
                public:
                    PrjLibRename();

                    /*!
                     * Bind the shell interpreter and project model.
                     * Added: 05.11.2026
                     */
                    PrjLibRename(Tcl_Interp* tclInterp, QSharedPointer<AL_Interface::ModelMain> modelMain);

                    /*!
                     * Usage text for help prjlib rename.
                     * Added: 05.11.2026
                     */
                    QString Help();

                    /*!
                     * Parse, validate, and emit the typed rename signal.
                     * Added: 05.11.2026
                     *
                     * @param [in] argc Tcl argument count. argv[1] is rename.
                     * @param [in] argv Tcl argument vector.
                     * @return TCL_OK and a started message, or TCL_ERROR and Message().
                     */
                    QPair<int, QString> Execute(int argc, const char* argv[]);

                private:
                    //! Present so the command matches other shell subcommands. Added: 05.11.2026
                    QSharedPointer<AL_Interface::ModelMain> _ModelMain;
                };
            }
        }
    }
}
