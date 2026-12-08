#pragma once

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace LibraryCommand
            {
                /*!
                 * Designer Shell: open Component Wizard for a Global Library component.
                 * Added: 02.10.2026
                 */
                class GlobalLibraryComponentWizard
                {
                public:
                    GlobalLibraryComponentWizard();

                    GlobalLibraryComponentWizard(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain);

                    QString Help();

                    QPair<int, QString> Execute(int argc, const char* argv[]);

                private:
                    //! Model facade for Global Library handler. Added: 02.10.2026
                    QSharedPointer<AL_Interface::ModelMain> _ModelMain;
                };
            }
        }
    }
}
