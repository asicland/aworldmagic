#pragma once

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            class Manager;

            class IPXAct : public Base
            {
                friend class Manager;

            public:
                QString Help();

            private:
                IPXAct(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain);

                Tcl_Interp* _TCL_Interp;
                QSharedPointer<AL_Interface::ModelMain> _ModelMain;

                QPair<int, QString> _Result;

            protected:
                virtual QSharedPointer<ResponseR> CmdProc(int argc, const char* argv[]) override;
                virtual void CmdDeleteProc() override;
            };
        }
    }
}
