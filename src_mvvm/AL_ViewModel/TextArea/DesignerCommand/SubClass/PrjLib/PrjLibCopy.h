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
                 * Designer Shell: prjlib copy -cur-vlnv= -new-vlnv=.
                 * Added: 05.11.2026
                 *
                 * TCL_OK means the copy signal was sent, not that the worker finished.
                 */
                class PrjLibCopy
                {
                public:
                    PrjLibCopy();

                    /*!
                     * Bind the shell interpreter and project model.
                     * Added: 05.11.2026
                     */
                    PrjLibCopy(Tcl_Interp* tclInterp, QSharedPointer<AL_Interface::ModelMain> modelMain);

                    /*!
                     * Usage text for help prjlib copy.
                     * Added: 05.11.2026
                     */
                    QString Help();

                    /*!
                     * Parse, validate, and emit the typed copy signal.
                     * Added: 05.11.2026
                     *
                     * @param [in] argc Tcl argument count. argv[1] is copy.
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
