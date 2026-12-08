#pragma once



#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>



namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace TextEditorCommand
            {
                class TextEditorGoto
                {
                public:
                    TextEditorGoto();

                    TextEditorGoto(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain);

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

