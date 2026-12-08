#pragma once

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            class Manager;

            class Settings : public Base
            {
                friend class Manager;

            public:
                QString Help();

            private:
                Settings(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain);

                //! Tcl interpreter that registered this command. Added: 05.10.2026
                Tcl_Interp* _TCL_Interp;
                //! Application model passed to subcommands. Added: 05.10.2026
                QSharedPointer<AL_Interface::ModelMain> _ModelMain;
                //! Last subcommand status and message. Added: 05.10.2026
                QPair<int, QString> _Result;

            protected:
                virtual QSharedPointer<ResponseR> CmdProc(int argc, const char* argv[]) override;
                virtual void CmdDeleteProc() override;
            };
        }
    }
}
