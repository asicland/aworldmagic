#pragma once



#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>



namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            class Connect : public Base
            {
                friend class Manager;

            public:
                QString Help();

            private:
                Connect(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain);

                //QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> _GlobalLibraryHandler;
                QSharedPointer<AL_KactusAPI::ProjectDesignHandler> _ProjectDesignHandler;
                //QSharedPointer<AL_AwmApi::ProjectLibraryHandler> _ProjectLibraryHandler;

            protected:
                virtual QSharedPointer<ResponseR> CmdProc(int argc, const char* argv[]) override;
                virtual void CmdDeleteProc() override;
            };

        }
    }
}
