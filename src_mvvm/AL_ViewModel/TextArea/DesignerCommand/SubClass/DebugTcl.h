#pragma once

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            class DebugTcl : public Base
            {
                friend class Manager;

            public:
                QString Help();

            private:
                DebugTcl(Tcl_Interp* tcl_Interp);

            protected:
                virtual QSharedPointer<ResponseR> CmdProc(int argc, const char* argv[]) override;
                virtual void CmdDeleteProc() override;

            private:
                QSharedPointer<ResponseR> CmdProc_Menu(const QString& arg0, const QString& arg1);
            };

        }
    }
}

