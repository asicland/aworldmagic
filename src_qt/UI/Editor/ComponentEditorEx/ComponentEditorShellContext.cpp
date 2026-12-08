#include <UI/BuildOptions.h>

#include <UI/Editor/ComponentEditorEx/ComponentEditorShellContext.h>

#include <UI/Editor/ComponentEditorEx/ComponentEditorByProjectDesign.h>
#include <UI/Editor/ComponentEditorEx/ComponentEditorEx.h>

#include <UI/Editor/ComponentEditor/treeStructure/ComponentEditorBusInterfaceItem.h>
#include <UI/Editor/ComponentEditor/ItemEditor.h>
#include <UI/Editor/ComponentEditor/treeStructure/ComponentEditorItem.h>
#include <UI/Editor/ComponentEditor/treeStructure/ComponentEditorTreeSortProxyModel.h> // ComponentEditorTreeProxyModel
#include <UI/Editor/ComponentEditor/treeStructure/ComponentTreeView.h>
#include <UI/Editor/ComponentEditor/busInterfaces/BusInterfaceEditor.h>
#include <UI/Editor/ComponentEditor/ComponentEditor.h>

namespace AL_UI
{
#ifdef __AL_AWM_MODIFY__
    bool TryResolveBusInterfacePortMapViewFromNav(
        const ComponentTreeView& navigationView,
        const ComponentEditorTreeProxyModel& proxy,
        const QSharedPointer<AL_IPXACTModels::Component>& component,
        BusInterfacePortMapViewContext& out,
        QString& errorText)
    {
        if (!component) {
            errorText = QString("[ ERROR ] | ComponentEditor | cur | Model error.\n"
                "    : Component is not available.");
            return false;
        }

        const QModelIndex proxyIndex = navigationView.currentIndex();
        if (!proxyIndex.isValid()) {
            errorText = QString("[ ERROR ] | ComponentEditor | cur | View error.\n"
                "    : Select a bus interface in the navigation tree.");
            return false;
        }

        const QModelIndex sourceIndex = proxy.mapToSource(proxyIndex);
        if (!sourceIndex.isValid()) {
            errorText = QString("[ ERROR ] | ComponentEditor | cur | View error.\n"
                "    : Select a bus interface in the navigation tree.");
            return false;
        }

        auto* item = static_cast<ComponentEditorItem*>(sourceIndex.internalPointer());
        auto* busInterfaceItem = dynamic_cast<ComponentEditorBusInterfaceItem*>(item);
        if (!busInterfaceItem) {
            errorText = QString("[ ERROR ] | ComponentEditor | cur | View error.\n"
                "    : Select a bus interface in the navigation tree.");
            return false;
        }

        ItemEditor* itemEditor = busInterfaceItem->editor();
        auto* busInterfaceEditor = dynamic_cast<BusInterfaceEditor*>(itemEditor);
        if (!busInterfaceEditor) {
            errorText = QString("[ ERROR ] | ComponentEditor | cur | View error.\n"
                "    : Bus interface editor is not available.");
            return false;
        }

        if (!busInterfaceEditor->IsPortMapsTabActive()) {
            errorText = QString("[ ERROR ] | ComponentEditor | cur | View error.\n"
                "    : Switch to the \"Port maps\" tab.");
            return false;
        }

        BusInterfacePortMapTab* portMapsTab = busInterfaceEditor->PortMapsEditor();
        if (!portMapsTab) {
            errorText = QString("[ ERROR ] | ComponentEditor | cur | View error.\n"
                "    : Port maps editor is not available.");
            return false;
        }

        AL_KactusAPI::PortMapInterface* portMapInterface = portMapsTab->ActivePortMapInterface();
        if (!portMapInterface) {
            errorText = QString("[ ERROR ] | ComponentEditor | cur | View error.\n"
                "    : Port map interface is not available.");
            return false;
        }

        out.Component = component;
        out.BusInterfaceName = busInterfaceItem->text();
        out.AbstractionReference = portMapsTab->CurrentAbstractionReference();
        out.PortMapInterface = portMapInterface;
        return true;
    }

    AL_UI_EXPORT bool TryResolveBusInterfacePortMapView(
        QWidget* focusedTab,
        BusInterfacePortMapViewContext& out,
        QString& errorText)
    {
        if (!focusedTab) {
            errorText = QString("[ ERROR ] | ComponentEditor | cur | Tab error.\n"
                "    : No focused tab in DesignTab.");
            return false;
        }

        if (auto* editorByProject = dynamic_cast<ComponentEditorByProjectDesign*>(focusedTab)) {
            return TryResolveBusInterfacePortMapViewFromNav(
                editorByProject->NavigationView(),
                editorByProject->NavigationProxy(),
                editorByProject->getComponent(),
                out,
                errorText);
        }

        if (auto* editorEx = dynamic_cast<ComponentEditorEx*>(focusedTab)) {
            return TryResolveBusInterfacePortMapViewFromNav(
                editorEx->NavigationView(),
                editorEx->NavigationProxy(),
                editorEx->getComponent(),
                out,
                errorText);
        }

        if (auto* globalEditor = dynamic_cast<ComponentEditor*>(focusedTab)) {
            errorText = QString("[ ERROR ] | ComponentEditor | cur | View error.\n"
                "    : Use NavigateToBusInterfacePortMap for global ComponentEditor.");
            Q_UNUSED(globalEditor);
            return false;
        }

        errorText = QString("[ ERROR ] | ComponentEditor | cur | Tab type error.\n"
            "    : Focused tab is not a Component Editor.\n"
            "    : Supported tabs: ComponentEditorByProject, ComponentEditorEx.");
        return false;
    }

    AL_UI_EXPORT bool NavigateToBusInterfacePortMap(
        QWidget* editorTab,
        QString const& busInterfaceName,
        QString const& abstractionVlnv,
        QString const& logicalPortName)
    {
        if (!editorTab) {
            return false;
        }

        if (auto* globalEditor = dynamic_cast<ComponentEditor*>(editorTab)) {
            return globalEditor->NavigateToBusInterfacePortMap(
                busInterfaceName, abstractionVlnv, logicalPortName);
        }

        // Added: 24.08.2026 — PrjLib ComponentEditorEx PortMap log navigation.
        if (auto* editorEx = dynamic_cast<ComponentEditorEx*>(editorTab)) {
            return editorEx->NavigateToBusInterfacePortMap(
                busInterfaceName, abstractionVlnv, logicalPortName);
        }

        // Changed: 04.11.2026 — Project Design tabs use the same port-map log jump.
        if (auto* editorByProject = dynamic_cast<ComponentEditorByProjectDesign*>(editorTab)) {
            return editorByProject->NavigateToBusInterfacePortMap(
                busInterfaceName, abstractionVlnv, logicalPortName);
        }

        return false;
    }
#endif

} // namespace AL_UI
