#pragma once

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace ComponentEditorCommand
            {
                class ComponentEditor_portmap
                {
                private:
                    QSharedPointer<AL_Interface::ModelMain> _ModelMain;

                public:
                    ComponentEditor_portmap();
                    ComponentEditor_portmap(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain);

                    QString Help();
                    QPair<int, QString> Execute(int argc, const char* argv[]);
                };
            }
        }
    }
}
