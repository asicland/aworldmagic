#pragma once

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace SystemCommand
            {
                class SystemInfo
                {
                public:
                    SystemInfo();
                    SystemInfo(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain);

                    QString Help();
                    QPair<int, QString> Execute(int argc, const char* argv[]);
                };
            }
        }
    }
}
