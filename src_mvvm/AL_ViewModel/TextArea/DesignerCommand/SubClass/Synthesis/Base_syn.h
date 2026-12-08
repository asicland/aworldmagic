#pragma once

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

#ifdef _DEBUG

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            class Manager;

            namespace Synthesis
            {
                class Base : public DesignerCommand::Base
                {
                    friend class AL_ViewModel::TextArea::DesignerCommand::Manager;

                public:
                    QString Help();

                private:
                    Base(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain);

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
}

#endif // end of '#ifdef _DEBUG'

