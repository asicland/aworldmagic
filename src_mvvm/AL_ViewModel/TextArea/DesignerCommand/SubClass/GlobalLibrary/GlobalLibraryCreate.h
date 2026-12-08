#pragma once



namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace LibraryCommand
            {
                // Changed: 02.10.2026 — Renamed from LibraryCreate so the class name matches GlobalLibraryCreate.h.
                class GlobalLibraryCreate
                {
                public:
                    GlobalLibraryCreate();

                    GlobalLibraryCreate(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain);

                    QString Help();

                    QPair<int, QString> Execute(int argc, const char* argv[]);

                private:
                    //Tcl_Interp* _TCL_Interp;
                    //QSharedPointer<AL_Interface::ModelMain> _ModelMain;

                    //QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> _GlobalLibraryHandler;
                    //QSharedPointer<AL_KactusAPI::ProjectDesignHandler> _ProjectDesignHandler;
                    //QSharedPointer<AL_AwmApi::ProjectLibraryHandler> _ProjectLibraryHandler;
                };
            }
        }
    }
}
