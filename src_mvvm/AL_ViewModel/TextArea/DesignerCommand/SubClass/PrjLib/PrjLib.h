#pragma once

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            class Manager;

            /*!
             * Designer Shell command prjlib.
             * Added: 05.11.2026
             *
             * prjlib rename validates with AL_Comm and emits the same signals as
             * MetroRenameVLNVDialog. It does not wait for the worker.
             * Changed: 05.11.2026 — prjlib copy emits the same signals as MetroCopyLibraryDialog.
             */
            class PrjLib : public Base
            {
                friend class Manager;

            public:
                /*!
                 * Usage text for help prjlib.
                 * Added: 05.11.2026
                 */
                QString Help();

            private:
                PrjLib(Tcl_Interp* tclInterp, QSharedPointer<AL_Interface::ModelMain> modelMain);

                //! Tcl interpreter passed to nested commands. Added: 05.11.2026
                Tcl_Interp* _TCL_Interp;
                //! Project model. Validation uses the Project Library singleton. Added: 05.11.2026
                QSharedPointer<AL_Interface::ModelMain> _ModelMain;

            protected:
                virtual QSharedPointer<ResponseR> CmdProc(int argc, const char* argv[]) override;
                virtual void CmdDeleteProc() override;
            };
        }
    }
}
