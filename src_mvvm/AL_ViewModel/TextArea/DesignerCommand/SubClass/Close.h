#pragma once



#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>



namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            class Close : public Base
            {
                friend class Manager;

            public:
                QString Help();

            private:
                Close(Tcl_Interp* tcl_Interp);

            protected:
                virtual QSharedPointer<ResponseR> CmdProc(int argc, const char* argv[]) override;
                virtual void CmdDeleteProc() override;
            };
        }
    }
}

