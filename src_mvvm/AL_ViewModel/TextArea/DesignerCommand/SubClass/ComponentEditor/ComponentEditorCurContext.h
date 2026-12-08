#pragma once

#include <AL_Interface/Model.h>

#include <UI/Editor/ComponentEditorEx/ComponentEditorShellContext.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace ComponentEditorCommand
            {
                bool ResolveFocusedComponentEditorTab(
                    const QSharedPointer<AL_Interface::ModelMain>& modelMain,
                    QWidget*& outFocusedTab,
                    QString& errorText);

                bool TryResolveBusInterfacePortMapView(
                    const QSharedPointer<AL_Interface::ModelMain>& modelMain,
                    AL_UI::BusInterfacePortMapViewContext& out,
                    QString& errorText);
            }
        }
    }
}
