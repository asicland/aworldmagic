#pragma once

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace SettingsCommand
            {
                /*!
                 * settings all -gui opens the full Settings dialog.
                 * Added: 05.10.2026
                 */
                class SettingsAll
                {
                public:
                    SettingsAll();
                    SettingsAll(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain);

                    QString Help();
                    QPair<int, QString> Execute(int argc, const char* argv[]);
                };
            }
        }
    }
}
