#pragma once



#include <tcl.h>

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>



namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            class Manager
            {
            private:
                Tcl_Interp* _TCL_Interp;
                QSharedPointer<AL_Interface::ModelMain> _ModelMain;
                QList<QSharedPointer<Base>> _List;

                Tcl_Obj* _TCL_Obj; //TEST

            public:
                Manager(QSharedPointer<AL_Interface::ModelMain> modelMain);

                /*!
                 * Delete the Tcl interpreter while command objects and this Manager still exist.
                 * Added: 07.11.2026
                 *
                 * Command delete callbacks and the puts clientData pointer refer to these
                 * C++ objects, so the interpreter is released before _List is cleared and
                 * before the Manager object finishes destruction.
                 */
                ~Manager();

            private:
                void InitCommand(QSharedPointer<Base> cmd);

                static int Tcl_Replace_Original_Puts(void* clientData, Tcl_Interp* interp, int argc, const char* argv[]); // NOTE : Add replacement for TCL "puts" function.

                int Tcl_Replacement_Puts(Tcl_Interp* interp, int argc, const char* argv[]); // NOTE : Add replacement for TCL "puts" function.

            public:
                QSharedPointer<ResponseR> Execute(const QString& command);
            };
        }
    }
}

