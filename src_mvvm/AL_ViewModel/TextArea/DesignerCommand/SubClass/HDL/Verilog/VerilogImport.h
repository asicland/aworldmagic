#pragma once

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace HDLCommand
            {
                namespace VerilogCommand
                {
                    class Import
                    {
                    public:
                        Import();
                        Import(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain);

                        QString Help();
                        QPair<int, QString> Execute(int argc, const char* argv[]);

                    private:
                        Tcl_Interp* _TCL_Interp;
                        QSharedPointer<AL_Interface::ModelMain> _ModelMain;
                    };
                }
            }
        }
    }
}
