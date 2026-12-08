#pragma once
#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            class Manager;

            // Changed: 02.10.2026 — Renamed from Library so the class name matches GlobalLibrary.h.
            class GlobalLibrary : public Base
            {
                friend class Manager;

            public:
                QString Help();

            private:
                GlobalLibrary(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain);

                Tcl_Interp* _TCL_Interp;
                QSharedPointer<AL_Interface::ModelMain> _ModelMain;

                QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> _GlobalLibraryHandler;
                QSharedPointer<AL_KactusAPI::ProjectDesignHandler> _ProjectDesignHandler;
                QSharedPointer<AL_AwmApi::ProjectLibraryHandler> _ProjectLibraryHandler;

                QPair<int, QString> _Result;

            protected:
                virtual QSharedPointer<ResponseR> CmdProc(int argc, const char* argv[]) override;
                virtual void CmdDeleteProc() override;
            };
        }
    }
}
