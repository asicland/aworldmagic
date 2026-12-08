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
                 * settings file_types -gui opens the File Types settings dialog.
                 * Added: 05.10.2026
                 */
                class SettingsFileTypes
                {
                public:
                    SettingsFileTypes();
                    SettingsFileTypes(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain);

                    QString Help();
                    QPair<int, QString> Execute(int argc, const char* argv[]);
                };
            }
        }
    }
}
