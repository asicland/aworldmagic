#pragma once

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace ProjectCommand
            {
                /*!
                 * Designer Shell: open Component Wizard for a Project Library component.
                 * Added: 01.10.2026
                 */
                class ProjectComponentWizard
                {
                public:
                    ProjectComponentWizard();

                    ProjectComponentWizard(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain);

                    QString Help();

                    QPair<int, QString> Execute(int argc, const char* argv[]);

                private:
                    //! Model facade for Project Library / Design handlers. Added: 01.10.2026
                    QSharedPointer<AL_Interface::ModelMain> _ModelMain;
                };
            }
        }
    }
}
