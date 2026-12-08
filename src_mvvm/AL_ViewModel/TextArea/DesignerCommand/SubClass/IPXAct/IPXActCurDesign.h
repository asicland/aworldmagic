#pragma once

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace IPXActCommand
            {
                class IPXActCurDesign
                {
                private:
                    QSharedPointer<AL_Interface::ModelMain> _ModelMain;

                public:
                    IPXActCurDesign();
                    IPXActCurDesign(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain);

                    QString Help();
                    QPair<int, QString> Execute(int argc, const char* argv[]);
                };
            }
        }
    }
}
