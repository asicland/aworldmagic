#pragma once

#include <UI/BuildOptionsH.h>

#include <IPXACTModels/Component/Component.h>

#include <KactusAPI/PortMapInterface.h>

namespace AL_UI
{
    class ComponentEditorTreeProxyModel;
    class ComponentTreeView;

    struct BusInterfacePortMapViewContext
    {
        QSharedPointer<AL_IPXACTModels::Component> Component;
        QString BusInterfaceName;
        QString AbstractionReference;
        AL_KactusAPI::PortMapInterface* PortMapInterface = nullptr;
    };

#ifdef __AL_AWM_MODIFY__
    AL_UI_EXPORT bool TryResolveBusInterfacePortMapView(
        QWidget* focusedTab,
        BusInterfacePortMapViewContext& out,
        QString& errorText);

    bool TryResolveBusInterfacePortMapViewFromNav(
        const ComponentTreeView& navigationView,
        const ComponentEditorTreeProxyModel& proxy,
        const QSharedPointer<AL_IPXACTModels::Component>& component,
        BusInterfacePortMapViewContext& out,
        QString& errorText);

    AL_UI_EXPORT bool NavigateToBusInterfacePortMap(
        QWidget* editorTab,
        QString const& busInterfaceName,
        QString const& abstractionVlnv,
        QString const& logicalPortName);
#endif

} // namespace AL_UI
