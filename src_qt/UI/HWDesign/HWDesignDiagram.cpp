//-----------------------------------------------------------------------------
// File: HWDesignDiagram.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: 
// Date: 
//
// Description:
// HWDesignDiagram is a graphical view to a design.
//-----------------------------------------------------------------------------

#include <UI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Comm/Validation/Design/Create.h>
#include <AL_Signal2/AwmSignal2.h>

#include "HWDesignDiagram.h"

#include "AdHocConnectionItem.h"
#include "BusInterfaceDialog.h"
#include "HWComponentItem.h"
#include "HWConnection.h"
#include "HWDesignWidget.h"
#include "HWAddCommands.h"
#include "HWMoveCommands.h"
#include "HWChangeCommands.h"
#include "OffPageConnectorItem.h"
#include "SelectItemTypeDialog.h"

#include "PortmapDialog.h"
























//





#include <UI/Common/GenericEditProvider.h>
#include <UI/Common/graphicsItems/GraphicsColumnUndoCommands.h>
#include <UI/Common/graphicsItems/GraphicsColumnLayout.h>
#include <UI/Common/graphicsItems/CommonGraphicsUndoCommands.h>
#include <UI/Common/graphicsItems/ConnectionUndoCommands.h>
#include <UI/Common/graphicsItems/GraphicsColumnConstants.h>

#include <UI/Dialogs/AddComponentToLibrary/MetroAddComponentToLibraryDialog.h>
#include <AL_Theme/Widgets/Dialogs/MetroMessageDialog.h>

#include <UI/Common/DiagramUtil.h>
#include <UI/Common/diagramgrid.h>
#include <UI/Common/DesignDiagramResolver.h>
#include <UI/Common/StickyNote/StickyNote.h>
#include <UI/Common/Association/Association.h>
#include <UI/Common/ComponentItemAutoConnector/ComponentItemAutoConnector.h>
#include <UI/Common/ComponentItemAutoConnector/AutoConnectorItem.h>
#include <UI/Common/ComponentItemAutoConnector/HierarchicalPortItemMatcher.h>
#include <UI/Common/ComponentItemAutoConnector/PortItemMatcher.h>
#include <UI/Common/ComponentItemAutoConnector/HierarchicalPortTableAutoConnector.h>
#include <UI/Common/ComponentItemAutoConnector/PortTableAutoConnector.h>
#include <UI/Common/ComponentItemAutoConnector/HierarchicalBusInterfaceItemMatcher.h>
#include <UI/Common/ComponentItemAutoConnector/BusInterfaceItemMatcher.h>
#include <UI/Common/ComponentItemAutoConnector/HierarchicalBusInterfaceTableAutoConnector.h>
#include <UI/Common/ComponentItemAutoConnector/BusInterfaceTableAutoConnector.h>
#include <UI/Common/ComponentItemAutoConnector/BusInterfaceListFiller.h>
#include <UI/Common/ComponentItemAutoConnector/PortListFiller.h>

#include <UI/HWDesign/HierarchicalBusInterfaceItem.h>
#include <UI/HWDesign/ActiveBusInterfaceItem.h>
#include <UI/HWDesign/HierarchicalPortItem.h>
#include <UI/HWDesign/ActivePortItem.h>
#include <UI/HWDesign/AdHocItem.h>
#include <UI/HWDesign/undoCommands/AdHocConnectionAddCommand.h>
#include <UI/HWDesign/undoCommands/ComponentDeleteCommand.h>
#include <UI/HWDesign/undoCommands/ComponentInstancePasteCommand.h>
#include <UI/HWDesign/undoCommands/PortPasteCommand.h>
#include <UI/HWDesign/undoCommands/ReplaceComponentCommand.h>
#include <UI/HWDesign/undoCommands/HWComponentAddCommand.h>
#include <UI/HWDesign/undoCommands/HWColumnAddCommand.h>
#include <UI/HWDesign/undoCommands/AdHocVisibilityChangeCommand.h>
#include <UI/HWDesign/undoCommands/TopAdHocVisibilityChangeCommand.h>

#include <UI/HWDesign/columnview/HWColumn.h>
#include <UI/HWDesign/columnview/ColumnEditDialog.h>


    Q_DECLARE_METATYPE(AL_UI::HWDesignDiagram::BusInterfaceCollectionCopyData)
    Q_DECLARE_METATYPE(AL_UI::HWDesignDiagram::ComponentCollectionCopyData)
    Q_DECLARE_METATYPE(AL_UI::HWDesignDiagram::ColumnCollectionCopyData)


namespace AL_UI
{

    namespace
    {
        namespace Local
        {
            //-----
            // Function: VlnvFromDragMime()
            // Date: 17.12.2026
            // Prefers the in-process image VLNV. Falls back to application/x-vlnv
            // (vendor|library|name|version|type) when another top-level window
            // no longer carries the custom QVariant. '|' is used because type
            // strings such as ipxact:abstractionDefinition contain ':'.
            //-----
            VLNV VlnvFromDragMime(QMimeData const* mime)
            {
                if (mime == nullptr)
                {
                    return VLNV();
                }

                if (mime->hasImage())
                {
                    QVariant const image = mime->imageData();
                    if (image.canConvert<VLNV>())
                    {
                        VLNV const fromImage = image.value<VLNV>();
                        if (fromImage.isValid())
                        {
                            return fromImage;
                        }
                    }
                }

                if (!mime->hasFormat(QStringLiteral("application/x-vlnv")))
                {
                    return VLNV();
                }

                QStringList const parts = QString::fromUtf8(mime->data(QStringLiteral("application/x-vlnv"))).split(QLatin1Char('|'));
                if (parts.size() != 5)
                {
                    return VLNV();
                }

                return VLNV(parts.at(4), parts.at(0), parts.at(1), parts.at(2), parts.at(3));
            }
        }

        // Component VLNV of the single selected instance, or an invalid VLNV. Added: 27.10.2026
        VLNV SingleSelectedComponentVlnv(QGraphicsScene* scene, bool singleSelection)
        {
            if (!singleSelection || scene == nullptr)
            {
                return VLNV();
            }

            QList<QGraphicsItem*> const selection = scene->selectedItems();
            if (selection.size() != 1)
            {
                return VLNV();
            }

            auto* compItem = dynamic_cast<ComponentItem*>(selection.first());
            if (compItem == nullptr || compItem->componentModel().isNull())
            {
                return VLNV();
            }

            VLNV const componentVlnv = compItem->componentModel()->getVlnv();
            if (!componentVlnv.isValid())
            {
                return VLNV();
            }

            return componentVlnv;
        }

        //-----
        // Function: AppendBusConnections()
        // Date: 04.11.2026
        // Copies bus HWConnection items from one endpoint into uniqueConnections.
        // The list is copied so a later toggleOffPage() cannot change this walk.
        //-----
        void AppendBusConnections(ConnectionEndpoint* endpoint, QSet<HWConnection*>* uniqueConnections)
        {
            if (endpoint == nullptr || uniqueConnections == nullptr)
            {
                return;
            }

            // Snapshot. toggleOffPage() moves the wire onto the other endpoint. Added: 04.11.2026
            QList<GraphicsConnection*> const connections = endpoint->getConnections();
            foreach (GraphicsConnection* connection, connections)
            {
                HWConnection* busConnection = dynamic_cast<HWConnection*>(connection);
                if (busConnection == nullptr || !busConnection->isBus())
                {
                    continue;
                }

                uniqueConnections->insert(busConnection);
            }
        }

        //-----
        // Function: CollectComponentBusConnections()
        // Date: 04.11.2026
        // Copies bus wires from one component instance, including Off-Page stubs.
        //-----
        void CollectComponentBusConnections(HWComponentItem* componentItem, QSet<HWConnection*>* uniqueConnections)
        {
            if (componentItem == nullptr || uniqueConnections == nullptr)
            {
                return;
            }

            // Bus pins only. Off-page wires live on the stub, not on the pin. Added: 04.11.2026
            foreach (QGraphicsItem* item, componentItem->childItems())
            {
                if (item->type() != ActiveBusInterfaceItem::Type)
                {
                    continue;
                }

                ActiveBusInterfaceItem* port = qgraphicsitem_cast<ActiveBusInterfaceItem*>(item);
                if (port == nullptr)
                {
                    continue;
                }

                AppendBusConnections(port, uniqueConnections);
                AppendBusConnections(port->getOffPageConnector(), uniqueConnections);
            }
        }

        //-----
        // Function: ApplyBusOffPage()
        // Date: 04.11.2026
        // Toggles bus wires whose Off-Page flag differs from offPage.
        // Returns one parent undo command, or null when nothing changes.
        // The caller must not redo the command: each child redo toggles again.
        //-----
        QUndoCommand* ApplyBusOffPage(QSet<HWConnection*> const& uniqueConnections, bool offPage,
            QString const& commandText)
        {
            QUndoCommand* offPageCommand = new QUndoCommand(commandText);
            foreach (HWConnection* connection, uniqueConnections)
            {
                if (connection == nullptr)
                {
                    continue;
                }

                QSharedPointer<AL_IPXACTModels::ConnectionRoute> route = connection->getRouteExtension();
                if (route.isNull() || route->isOffpage() == offPage)
                {
                    continue;
                }

                // Do not call toggleConnectionStyle(): it clears the instance selection. Added: 04.11.2026
                connection->toggleOffPage();
                new ConnectionToggleOffPageCommand(connection, offPageCommand);
            }

            if (offPageCommand->childCount() == 0)
            {
                delete offPageCommand;
                return nullptr;
            }

            return offPageCommand;
        }

        namespace Local
        {
            class AdHocRouteOffPageCommand : public QUndoCommand
            {
            public:
                AdHocRouteOffPageCommand(
                    QList<AdHocConnectionItem*> const& connections,
                    QSharedPointer<AL_IPXACTModels::ConnectionRoute> route,
                    bool offPage,
                    QUndoCommand* parent);

                void undo() override;

                void redo() override;

            private:
                void MoveConnections();

                //! Ad-hoc wires that share _Route. Added: 27.11.2026
                QList<AdHocConnectionItem*> _Connections;

                //! Shared route whose Off-Page flag is written once for the group. Added: 27.11.2026
                QSharedPointer<AL_IPXACTModels::ConnectionRoute> _Route;

                //! Requested Off-Page state for this route. Added: 27.11.2026
                bool _OffPage;
            };

            //-----
            // Function: CanToggleOffPage()
            // Date: 27.11.2026
            // True when both ends can move between the port and its Off-Page stub.
            //-----
            bool CanToggleOffPage(AdHocConnectionItem* connection)
            {
                if (connection == nullptr || connection->endpoint1() == nullptr || connection->endpoint2() == nullptr)
                {
                    return false;
                }

                ConnectionEndpoint* endpoint1 = connection->endpoint1();
                ConnectionEndpoint* endpoint2 = connection->endpoint2();
                if (endpoint1->type() == OffPageConnectorItem::Type)
                {
                    return endpoint1->parentItem() != nullptr && endpoint2->parentItem() != nullptr;
                }

                return endpoint1->getOffPageConnector() != nullptr && endpoint2->getOffPageConnector() != nullptr;
            }

            //-----
            // Function: AdHocRouteOffPageCommand::AdHocRouteOffPageCommand()
            // Date: 27.11.2026
            // Stores one shared-route group. The caller has already moved the wires and written
            // the route flag, so this constructor does not toggle. GenericEditProvider::addCommand
            // does not call redo().
            //-----
            AdHocRouteOffPageCommand::AdHocRouteOffPageCommand(
                QList<AdHocConnectionItem*> const& connections,
                QSharedPointer<AL_IPXACTModels::ConnectionRoute> route,
                bool offPage,
                QUndoCommand* parent):
                QUndoCommand(parent),
                _Connections(connections),
                _Route(route),
                _OffPage(offPage)
            {
            }

            //-----
            // Function: AdHocRouteOffPageCommand::MoveConnections()
            // Date: 27.11.2026
            // Moves each wire between the port and its Off-Page stub without flipping the route flag.
            // AdHocConnectionItem::toggleOffPage() would flip the shared flag once per wire.
            //-----
            void AdHocRouteOffPageCommand::MoveConnections()
            {
                foreach (AdHocConnectionItem* connection, _Connections)
                {
                    if (!CanToggleOffPage(connection))
                    {
                        continue;
                    }

                    connection->GraphicsConnection::toggleOffPage();
                }
            }

            //-----
            // Function: AdHocRouteOffPageCommand::undo()
            // Date: 27.11.2026
            // Moves the group back and restores the route flag to the opposite of the requested state.
            //-----
            void AdHocRouteOffPageCommand::undo()
            {
                MoveConnections();
                if (_Route.isNull())
                {
                    return;
                }

                _Route->setOffpage(!_OffPage);
            }

            //-----
            // Function: AdHocRouteOffPageCommand::redo()
            // Date: 27.11.2026
            // Moves the group again and writes the requested route flag once.
            //-----
            void AdHocRouteOffPageCommand::redo()
            {
                MoveConnections();
                if (_Route.isNull())
                {
                    return;
                }

                _Route->setOffpage(_OffPage);
            }

            //-----
            // Function: CollectDiagramAdHocConnections()
            // Date: 27.11.2026
            // Copies every ad-hoc wire in the scene, including hidden Off-Page wires.
            // The set is filled before any toggle so each wire is taken once.
            //-----
            void CollectDiagramAdHocConnections(QGraphicsScene* scene, QSet<AdHocConnectionItem*>* uniqueConnections)
            {
                if (scene == nullptr || uniqueConnections == nullptr)
                {
                    return;
                }

                foreach (QGraphicsItem* item, scene->items())
                {
                    if (item == nullptr || item->type() != AdHocConnectionItem::Type)
                    {
                        continue;
                    }

                    AdHocConnectionItem* connection = qgraphicsitem_cast<AdHocConnectionItem*>(item);
                    if (connection == nullptr)
                    {
                        continue;
                    }

                    uniqueConnections->insert(connection);
                }
            }

            //-----
            // Function: ApplyAdHocOffPage()
            // Date: 27.11.2026
            // Moves ad-hoc wires whose route flag differs from offPage.
            // Wires that share one ConnectionRoute are one group: each wire moves once and the
            // route flag is written once. Each group is a child of parentCommand.
            // A null route is skipped. This does not redo parentCommand.
            //-----
            void ApplyAdHocOffPage(QSet<AdHocConnectionItem*> const& uniqueConnections, bool offPage,
                QUndoCommand* parentCommand)
            {
                if (parentCommand == nullptr)
                {
                    return;
                }

                // Group before moving. One loaded ad-hoc connection can draw several wires on one route.
                // Added: 27.11.2026
                QMap<AL_IPXACTModels::ConnectionRoute*, QList<AdHocConnectionItem*>> groups;
                foreach (AdHocConnectionItem* connection, uniqueConnections)
                {
                    if (connection == nullptr)
                    {
                        continue;
                    }

                    QSharedPointer<AL_IPXACTModels::ConnectionRoute> route = connection->getRouteExtension();
                    if (route.isNull())
                    {
                        continue;
                    }

                    groups[route.data()].append(connection);
                }

                QList<AL_IPXACTModels::ConnectionRoute*> const routeKeys = groups.keys();
                foreach (AL_IPXACTModels::ConnectionRoute* routeKey, routeKeys)
                {
                    QList<AdHocConnectionItem*> const groupedConnections = groups.value(routeKey);
                    if (groupedConnections.isEmpty() || groupedConnections.first() == nullptr)
                    {
                        continue;
                    }

                    QSharedPointer<AL_IPXACTModels::ConnectionRoute> route =
                        groupedConnections.first()->getRouteExtension();
                    if (route.isNull() || route->isOffpage() == offPage)
                    {
                        continue;
                    }

                    // Wires in this group that have both a port and an Off-Page stub. Added: 27.11.2026
                    QList<AdHocConnectionItem*> movableConnections;
                    foreach (AdHocConnectionItem* connection, groupedConnections)
                    {
                        if (!CanToggleOffPage(connection))
                        {
                            continue;
                        }

                        movableConnections.append(connection);
                    }

                    if (movableConnections.isEmpty())
                    {
                        continue;
                    }

                    foreach (AdHocConnectionItem* connection, movableConnections)
                    {
                        connection->GraphicsConnection::toggleOffPage();
                    }

                    route->setOffpage(offPage);
                    new AdHocRouteOffPageCommand(movableConnections, route, offPage, parentCommand);
                }
            }
        }
    }

    //NOTE:여기서 스케메틱 도구 실행시 로그 기록
    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::HWDesignDiagram()
    // Changed: 17.12.2026 — Blank-canvas Drawing starts with Refresh, then a separator,
    // then Enable/Disable All Off-Page.
    // Changed: 04.11.2026 — Build the blank-canvas Drawing submenu for Enable/Disable All Off-Page.
    //-----------------------------------------------------------------------------
    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::HWDesignDiagram()
    // Changed: 04.11.2026 — Build the Drawing submenu and connect Enable/Disable All Bus Off-Page.
    //-----------------------------------------------------------------------------
    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::HWDesignDiagram()
    //-----------------------------------------------------------------------------
    HWDesignDiagram::HWDesignDiagram(AL_KactusAPI::LibraryInterface *designInterface,
                                     AL_KactusAPI::LibraryInterface *libraryInterface,
                                     QSharedPointer<IEditProvider> editProvider,
                                     QSharedPointer<AL_KactusAPI::MultipleParameterFinder> designandInstancesParameterFinder,
                                     QSharedPointer<AL_KactusAPI::ListParameterFinder> designParameterFinder, DesignWidget* parent):
        ComponentDesignDiagram(designInterface, libraryInterface, editProvider, parent),
        dragCompType_(AL_IPXACTModels::ColumnTypes::NONE),
        dragBus_(false),
        dragEndPoint_(0),
        diagramResolver_(new DesignDiagramResolver(designParameterFinder)),
        designAndInstancesParameterFinder_(designandInstancesParameterFinder),
        _NewDesignWrapperAction(tr("New Design Wrapper"), this),
        _RearrangeBusesAction(tr("Rearrange Buses"), this),
        _DrawingMenu(tr("Drawing")),
        _EnableAllBusOffPageAction(tr("Enable All Bus Off-Page"), this),
        _DisableAllBusOffPageAction(tr("Disable All Bus Off-Page"), this),
        _BlankDrawingMenu(tr("Drawing")),
        _RefreshAction(tr("Refresh"), this),
        _EnableAllOffPageAction(tr("Enable All Off-Page"), this),
        _DisableAllOffPageAction(tr("Disable All Off-Page"), this)
    {
        AwmSignal::GetInst()->RegisterQObject(this);
        connect(&_NewDesignWrapperAction, &QAction::triggered,
            this, &HWDesignDiagram::slotNewDesignWrapper, Qt::UniqueConnection);
        connect(&_RearrangeBusesAction, &QAction::triggered,
            this, &HWDesignDiagram::slotRearrangeBuses, Qt::UniqueConnection);

        // Drawing holds Rearrange Buses and the two Off-Page actions.
        // QMenu is not parented to the diagram: QGraphicsScene is not a QWidget. Added: 04.11.2026
        _DrawingMenu.addAction(&_RearrangeBusesAction);
        _DrawingMenu.addAction(&_EnableAllBusOffPageAction);
        _DrawingMenu.addAction(&_DisableAllBusOffPageAction);
        connect(&_EnableAllBusOffPageAction, &QAction::triggered,
            this, &HWDesignDiagram::slotEnableAllBusOffPage, Qt::UniqueConnection);
        connect(&_DisableAllBusOffPageAction, &QAction::triggered,
            this, &HWDesignDiagram::slotDisableAllBusOffPage, Qt::UniqueConnection);

        // Changed: 17.12.2026 — Refresh is the first item, then a separator, then the Off-Page actions.
        // Blank canvas Drawing holds only the diagram-wide Off-Page actions.
        // QMenu is not parented to the diagram: QGraphicsScene is not a QWidget. Added: 04.11.2026
        _BlankDrawingMenu.addAction(&_RefreshAction);
        _BlankDrawingMenu.addSeparator();
        _BlankDrawingMenu.addAction(&_EnableAllOffPageAction);
        _BlankDrawingMenu.addAction(&_DisableAllOffPageAction);
        connect(&_RefreshAction, &QAction::triggered,
            this, &HWDesignDiagram::slotRefreshSchematic, Qt::UniqueConnection);
        connect(&_EnableAllOffPageAction, &QAction::triggered,
            this, &HWDesignDiagram::slotEnableAllOffPage, Qt::UniqueConnection);
        connect(&_DisableAllOffPageAction, &QAction::triggered,
            this, &HWDesignDiagram::slotDisableAllOffPage, Qt::UniqueConnection);
    }

    //-----
    // Function: HWDesignDiagram::createContextMenu()
    // Changed: 04.11.2026 — On a blank click, append Drawing with Enable/Disable All Off-Page.
    //-----
    //-----
    // Function: HWDesignDiagram::createContextMenu()
    // Changed: 04.11.2026 — Show Drawing under New Design Wrapper instead of a flat Rearrange Buses item.
    //-----
    //-----
    // Function: HWDesignDiagram::createContextMenu()
    // Changed: 04.11.2026 — Append Rearrange Buses on the line under New Design Wrapper.
    //-----
    //-----
    // Function: HWDesignDiagram::createContextMenu()
    // Date: 27.10.2026
    // Adds New Design Wrapper under Delete for one selected component instance.
    //-----
    QMenu* HWDesignDiagram::createContextMenu(QPointF const& pos)
    {
        QMenu* menu = ComponentDesignDiagram::createContextMenu(pos);
        if (menu == nullptr)
        {
            return nullptr;
        }

        VLNV const componentVlnv = SingleSelectedComponentVlnv(this, singleSelection());
        if (!componentVlnv.isValid())
        {
            // Column headers, pins, and wires keep the base menu. Added: 04.11.2026
            QGraphicsItem* clickedItem = getBaseItemOf(itemAt(pos, QTransform()));
            if (clickedItem == nullptr)
            {
                menu->addSeparator();
                menu->addMenu(&_BlankDrawingMenu);
            }
            return menu;
        }

        menu->addSeparator();
        menu->addAction(&_NewDesignWrapperAction);
        // Changed: 04.11.2026 — Drawing submenu replaces the flat Rearrange Buses item.
        menu->addMenu(&_DrawingMenu);
        return menu;
    }

    //-----
    // Function: HWDesignDiagram::slotNewDesignWrapper()
    // Date: 27.10.2026
    // Emit the instance component VLNV on the Design Wrapper dialog signal.
    //-----
    void HWDesignDiagram::slotNewDesignWrapper()
    {
        VLNV const componentVlnv = SingleSelectedComponentVlnv(this, singleSelection());
        if (!componentVlnv.isValid())
        {
            return;
        }

        emit AwmSignal2::GetInst()->signalWindowDialogProjectNewDesignWrapper(componentVlnv);
    }

    //-----
    // Function: HWDesignDiagram::slotRearrangeBuses()
    // Date: 04.11.2026
    // Move the selected component's existing pins to BusPinOrderPositions().
    // Each changed pin is one PortMoveCommand under a single undo entry.
    //-----
    void HWDesignDiagram::slotRearrangeBuses()
    {
        if (!singleSelection())
        {
            return;
        }

        QList<QGraphicsItem*> const selection = selectedItems();
        if (selection.size() != 1)
        {
            return;
        }

        HWComponentItem* componentItem = qgraphicsitem_cast<HWComponentItem*>(selection.first());
        if (componentItem == nullptr)
        {
            return;
        }

        // Target points by interface mode. Pins are not moved inside this call. Added: 04.11.2026
        QMap<HWConnectionEndpoint*, QPointF> plannedPositions = componentItem->BusPinOrderPositions();

        // Apply from the top row downward so collision layout does not push a pin already placed. Added: 04.11.2026
        QList<HWConnectionEndpoint*> ports = plannedPositions.keys();
        std::stable_sort(ports.begin(), ports.end(),
            [&plannedPositions](HWConnectionEndpoint* leftPort, HWConnectionEndpoint* rightPort)
            {
                return plannedPositions.value(leftPort).y() < plannedPositions.value(rightPort).y();
            });

        QUndoCommand* rearrangeCommand = new QUndoCommand(tr("Rearrange Buses"));
        foreach (HWConnectionEndpoint* port, ports)
        {
            QPointF const newPosition = plannedPositions.value(port);
            if (port == nullptr || port->pos() == newPosition)
            {
                continue;
            }

            new PortMoveCommand(port, port->pos(), newPosition, this, rearrangeCommand);
        }

        if (rearrangeCommand->childCount() == 0)
        {
            delete rearrangeCommand;
            return;
        }

        rearrangeCommand->redo();
        getEditProvider()->addCommand(QSharedPointer<QUndoCommand>(rearrangeCommand));
        update();
    }

    //-----
    // Function: HWDesignDiagram::SetSelectedInstanceBusOffPage()
    // Changed: 04.11.2026 — Collect and toggle through the shared helpers used by the
    // diagram-wide Off-Page actions. Selection checks, undo text, and hide stay here.
    //-----
    //-----
    // Function: HWDesignDiagram::SetSelectedInstanceBusOffPage()
    // Date: 04.11.2026
    // Toggles only bus wires whose Off-Page flag differs from offPage.
    // One parent undo command covers the instance. Enable hides the wires afterward.
    //-----
    void HWDesignDiagram::SetSelectedInstanceBusOffPage(bool offPage)
    {
        if (!singleSelection())
        {
            return;
        }

        QList<QGraphicsItem*> const selection = selectedItems();
        if (selection.size() != 1)
        {
            return;
        }

        HWComponentItem* componentItem = qgraphicsitem_cast<HWComponentItem*>(selection.first());
        if (componentItem == nullptr)
        {
            return;
        }

        // Bus pins and Off-Page stubs, once per wire. Added: 04.11.2026
        QSet<HWConnection*> uniqueConnections;
        CollectComponentBusConnections(componentItem, &uniqueConnections);

        // Undo text matches the instance menu item. Added: 04.11.2026
        QString commandText;
        if (offPage)
        {
            commandText = tr("Enable All Bus Off-Page");
        }
        else
        {
            commandText = tr("Disable All Bus Off-Page");
        }
        QUndoCommand* offPageCommand = ApplyBusOffPage(uniqueConnections, offPage, commandText);
        if (offPageCommand == nullptr)
        {
            return;
        }

        // Hide wires after enabling so only the Off-Page stubs stay visible. Added: 04.11.2026
        if (offPage)
        {
            hideOffPageConnections();
        }

        getEditProvider()->addCommand(QSharedPointer<QUndoCommand>(offPageCommand));
        update();
    }

    //-----
    // Function: HWDesignDiagram::SetAllInstancesBusOffPage()
    // Changed: 27.11.2026 — Also reshape every ad-hoc port wire. Wires that share one
    // ConnectionRoute are moved together and the route flag is set once. Bus wires stay
    // on the same undo command. Enable still hides Off-Page wires afterward.
    //-----
    //-----
    // Function: HWDesignDiagram::SetAllInstancesBusOffPage()
    // Date: 04.11.2026
    // Toggles every component-instance bus wire once. A wire between two instances
    // is collected into one set before any toggle, so it is not flipped twice.
    //-----
    void HWDesignDiagram::SetAllInstancesBusOffPage(bool offPage)
    {
        // Gather first. toggleOffPage() moves a wire onto the other endpoint. Added: 04.11.2026
        QSet<HWConnection*> uniqueConnections;
        foreach (QGraphicsItem* item, items())
        {
            if (item == nullptr || item->type() != HWComponentItem::Type)
            {
                continue;
            }

            CollectComponentBusConnections(qgraphicsitem_cast<HWComponentItem*>(item), &uniqueConnections);
        }

        // Snapshot ad-hoc wires before any toggle, including hidden Off-Page wires. Added: 27.11.2026
        QSet<AdHocConnectionItem*> uniqueAdHocConnections;
        Local::CollectDiagramAdHocConnections(this, &uniqueAdHocConnections);

        // Undo text matches the blank-canvas menu item. Added: 04.11.2026
        QString commandText;
        if (offPage)
        {
            commandText = tr("Enable All Off-Page");
        }
        else
        {
            commandText = tr("Disable All Off-Page");
        }
        QUndoCommand* offPageCommand = ApplyBusOffPage(uniqueConnections, offPage, commandText);
        // Changed: 27.11.2026 — Keep one parent when only ad-hoc wires change. ApplyBusOffPage
        // deletes its command when no bus wire changes.
        if (offPageCommand == nullptr)
        {
            offPageCommand = new QUndoCommand(commandText);
        }

        Local::ApplyAdHocOffPage(uniqueAdHocConnections, offPage, offPageCommand);
        if (offPageCommand->childCount() == 0)
        {
            delete offPageCommand;
            return;
        }

        // Hide wires after enabling so only the Off-Page stubs stay visible. Added: 04.11.2026
        if (offPage)
        {
            hideOffPageConnections();
        }

        getEditProvider()->addCommand(QSharedPointer<QUndoCommand>(offPageCommand));
        update();
    }

    //-----
    // Function: HWDesignDiagram::slotEnableAllBusOffPage()
    // Date: 04.11.2026
    // Enables Off-Page on the selected instance bus interconnections (see header).
    //-----
    void HWDesignDiagram::slotEnableAllBusOffPage()
    {
        SetSelectedInstanceBusOffPage(true);
    }

    //-----
    // Function: HWDesignDiagram::slotDisableAllBusOffPage()
    // Date: 04.11.2026
    // Disables Off-Page on the selected instance bus interconnections (see header).
    //-----
    void HWDesignDiagram::slotDisableAllBusOffPage()
    {
        SetSelectedInstanceBusOffPage(false);
    }

    //-----
    // Function: HWDesignDiagram::slotEnableAllOffPage()
    // Changed: 27.11.2026 — Enables Off-Page on ad-hoc port wires as well as bus interconnections.
    //-----
    //-----
    // Function: HWDesignDiagram::slotEnableAllOffPage()
    // Date: 04.11.2026
    // Enables Off-Page on every component-instance bus interconnection (see header).
    //-----
    void HWDesignDiagram::slotEnableAllOffPage()
    {
        SetAllInstancesBusOffPage(true);
    }

    //-----
    // Function: HWDesignDiagram::slotDisableAllOffPage()
    // Changed: 27.11.2026 — Disables Off-Page on ad-hoc port wires as well as bus interconnections.
    //-----
    //-----
    // Function: HWDesignDiagram::slotDisableAllOffPage()
    // Date: 04.11.2026
    // Disables Off-Page on every component-instance bus interconnection (see header).
    //-----
    void HWDesignDiagram::slotDisableAllOffPage()
    {
        SetAllInstancesBusOffPage(false);
    }

    //-----
    // Function: HWDesignDiagram::slotRefreshSchematic()
    // Date: 17.12.2026
    // Confirms, then reloads the open HW Schematic through DesignWidget::refresh().
    //-----
    void HWDesignDiagram::slotRefreshSchematic()
    {
        DesignWidget* designWidget = getParent();
        if (designWidget == nullptr)
        {
            return;
        }

        if (MetroMessageDialog::ShowWarning(
            designWidget,
            tr("Warning : Refresh HW Schematic"),
            tr("The HW Schematic view will be reloaded and refreshed. Do you want to refresh?"),
            tr("Yes"),
            tr("No")) != EMessageDialogResult::Affirmative)
        {
            return;
        }

        designWidget->refresh();
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::~HWDesignDiagram()
    //-----------------------------------------------------------------------------
    HWDesignDiagram::~HWDesignDiagram()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::loadDesign()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::loadDesign(QSharedPointer<AL_IPXACTModels::Design> design)
    {
        designVLNV.setVendor(design->getVlnv().getVendor());
        designVLNV.setLibrary(design->getVlnv().getLibrary());
        designVLNV.setName(design->getVlnv().getName());
        designVLNV.setVersion(design->getVlnv().getVersion());

        QList<QSharedPointer<AL_IPXACTModels::ColumnDesc> > designColumns = design->getColumns();
        if (designColumns.isEmpty())
        {
            loadColumn(QSharedPointer<AL_IPXACTModels::ColumnDesc>(new AL_IPXACTModels::ColumnDesc(
                "IO", AL_IPXACTModels::ColumnTypes::IO, 0, GraphicsColumnConstants::IO_COLUMN_WIDTH)));
            loadColumn(QSharedPointer<AL_IPXACTModels::ColumnDesc>(new AL_IPXACTModels::ColumnDesc(
                "Components", AL_IPXACTModels::ColumnTypes::COMPONENTS, 0, GraphicsColumnConstants::COMPONENT_COLUMN_WIDTH)));
            loadColumn(QSharedPointer<AL_IPXACTModels::ColumnDesc>(new AL_IPXACTModels::ColumnDesc(
                "Components", AL_IPXACTModels::ColumnTypes::COMPONENTS, 0, GraphicsColumnConstants::COMPONENT_COLUMN_WIDTH)));
            loadColumn(QSharedPointer<AL_IPXACTModels::ColumnDesc>(new AL_IPXACTModels::ColumnDesc(
                "Components", AL_IPXACTModels::ColumnTypes::COMPONENTS, 0, GraphicsColumnConstants::COMPONENT_COLUMN_WIDTH)));
        }
        else
        {
            QMultiMap<unsigned int, QSharedPointer<AL_IPXACTModels::ColumnDesc> > orderedColumns;
            for (QSharedPointer<AL_IPXACTModels::ColumnDesc> desc : designColumns)
            {
                orderedColumns.insert(desc->getPosition(), desc);
            }

            for (QSharedPointer<AL_IPXACTModels::ColumnDesc> desc : orderedColumns)
            {
                loadColumn(desc);
            }
        }

        // Clear undo/redo stack to prevent undoing the column adds.
        getEditProvider()->clear();

        // Create diagram interfaces for the top-level bus interfaces.
        for (QSharedPointer<AL_IPXACTModels::BusInterface> busIf : *getEditedComponent()->getBusInterfaces())
        {

            QString viewName = getTopView();

            busIf->getAbstractionContainingView(viewName);

            QSharedPointer<AL_IPXACTModels::InterfaceGraphicsData> dataGroup =
                findOrCreateInterfaceExtensionGroup(design, busIf->name());

            // NOTE : bus interface 인 경우 라이브러리 인터페이스를 DesignInterface 를 사용해야 한다.
            //        VLNV 정보가 르로젝트 디렉토리 내의 designs 디렉토리가 아닌 library 디렉토리에 있기 때문에 getLibraryInterface() 함수를 이용해야 한다.

    //        HierarchicalBusInterfaceItem* topInterface =
    //            new HierarchicalBusInterfaceItem(getEditedComponent(), busIf, dataGroup, getDesignInterface());
            HierarchicalBusInterfaceItem* topInterface =
                new HierarchicalBusInterfaceItem(getEditedComponent(), busIf, dataGroup, getLibraryInterface());

            GraphicsColumn* targetColumn = getLayout()->findColumnAt(topInterface->scenePos());
            if (targetColumn && targetColumn->isItemAllowed(topInterface))
            {
                targetColumn->addItem(topInterface);
            }
            else
            {
                getLayout()->addItem(topInterface);
            }        
        }

        for (QSharedPointer<AL_IPXACTModels::ComponentInstance> instance : *design->getComponentInstances())
        {
            createComponentItem(instance, design);
        }

        for (QSharedPointer<AL_IPXACTModels::Interconnection> interconnection : *design->getInterconnections())
        {
            createInterconnection(interconnection, design);
        }

        // Set the ad-hoc data for the diagram.
        setAdHocData(getEditedComponent(), design->getPortAdHocVisibilities());

        // Create top-level ad-hoc interfaces and set their positions.
        createHierachicalAdHocPorts(design);

        // Create ad-hoc connections based on the design data.
        for (QSharedPointer<AL_IPXACTModels::AdHocConnection> adHocConn : *design->getAdHocConnections())
        {
            createAdHocConnection(adHocConn);
        }

        // Update the stacking of the columns.
        for (GraphicsColumn* column : getLayout()->getColumns())
        {
            column->updateItemPositions();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::getComponentItem()
    //-----------------------------------------------------------------------------
    HWComponentItem* HWDesignDiagram::getComponentItem(QString const& instanceName)
    {
	    // Search all items in the scene.
	    for (QGraphicsItem *item : items())
        {
		    // if the item is a component
            if (item->type() == HWComponentItem::Type)
            {
                HWComponentItem *comp = qgraphicsitem_cast<HWComponentItem *>(item);
                if (comp->name().compare(instanceName) == 0)
                {
                    return comp;
                }
            }
        }

	    // if no component was found
    //	emit errorMessage(tr("Component %1 was not found within design").arg(instanceName));
        return 0;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::updateHierComponent()
    // Changed: 24.10.2026 — Remove by name from a copied list. Do not modify the
    // component list while iterating it, and append only interfaces still on the scene.
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::updateHierComponent()
    {
        if (getEditedComponent().isNull() || getEditedComponent()->getBusInterfaces().isNull())
        {
            return;
        }

        QSet<QString> sceneNames;
        QList<QSharedPointer<AL_IPXACTModels::BusInterface>> sceneInterfaces;

        for (QGraphicsItem* item : items())
        {
            HierarchicalBusInterfaceItem* diagIf = dynamic_cast<HierarchicalBusInterfaceItem*>(item);
            if (diagIf != 0 && diagIf->getBusInterface() != 0 && !diagIf->isInvalid())
            {
                sceneInterfaces.append(diagIf->getBusInterface());
                sceneNames.insert(diagIf->getBusInterface()->name());
            }
        }

        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::BusInterface>>> componentInterfaces =
            getEditedComponent()->getBusInterfaces();

        // Changed: 24.10.2026 — Copy the list, then drop interfaces whose names
        // are no longer on the scene.
        QList<QSharedPointer<AL_IPXACTModels::BusInterface>> existingInterfaces = *componentInterfaces;
        for (QSharedPointer<AL_IPXACTModels::BusInterface> const& componentInterface : existingInterfaces)
        {
            if (componentInterface.isNull() || sceneNames.contains(componentInterface->name()))
            {
                continue;
            }

            componentInterfaces->removeAll(componentInterface);
        }

        for (QSharedPointer<AL_IPXACTModels::BusInterface> const& diagramInterface : sceneInterfaces)
        {
            if (diagramInterface.isNull() || componentInterfaces->contains(diagramInterface))
            {
                continue;
            }

            if (getEditedComponent()->hasInterface(diagramInterface->name()))
            {
                continue;
            }

            componentInterfaces->append(diagramInterface);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::loadColumn()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::loadColumn(QSharedPointer<AL_IPXACTModels::ColumnDesc> description)
    {
        HWColumn* column = new HWColumn(description, getLayout().data());

        getLayout()->appendColumn(column);
        getDesign()->addColumn(description);
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::addColumn()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::addColumn(QSharedPointer<AL_IPXACTModels::ColumnDesc> desc)
    {
        HWColumn* column = new HWColumn(desc, getLayout().data());

        QSharedPointer<QUndoCommand> cmd(new HWColumnAddCommand(getLayout().data(), column, this));
        getEditProvider()->addCommand(cmd);
        cmd->redo();
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::onAdHocVisibilityChanged()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::onAdHocVisibilityChanged(QString const& portName, bool visible)
    {
        QSharedPointer<AL_IPXACTModels::VendorExtension> adhocExtension = getDesign()->getAdHocPortPositions();
        QSharedPointer<AL_IPXACTModels::Kactus2Group> adhocGroup = adhocExtension.dynamicCast<AL_IPXACTModels::Kactus2Group>();

        if (!adhocGroup)
        {
            adhocGroup = QSharedPointer<AL_IPXACTModels::Kactus2Group>(new AL_IPXACTModels::Kactus2Group("kactus2:adHocVisibilities"));
            getDesign()->getVendorExtensions()->append(adhocGroup);
        }

        if (visible)
        {
            QSharedPointer<AL_IPXACTModels::Kactus2Placeholder> adhocData(new AL_IPXACTModels::Kactus2Placeholder("kactus2:adHocVisible"));
            adhocGroup->addToGroup(adhocData);

            HierarchicalPortItem* adHocIf;

            QSharedPointer<AL_IPXACTModels::Port> adhocPort = getEditedComponent()->getPort(portName);
            if (adhocPort)
            {
                adHocIf = new HierarchicalPortItem(getEditedComponent(), adhocPort, adhocData, 0);
            }
            else
            {
                adHocIf = createMissingHierarchicalAdHocPort(portName, adhocData, 0);
            }

            // Add the ad-hoc interface to the first column where it is allowed to be placed.
            getLayout()->addItem(adHocIf);
        }
        else
        {
            // Search for the ad-hoc interface and delete it.
            HWConnectionEndpoint* found = getDiagramAdHocPort(portName);
            Q_ASSERT(found != 0);

            static_cast<GraphicsColumn*>(found->parentItem())->removeItem(found);
            delete found;
            found = 0;

            for (QSharedPointer<AL_IPXACTModels::VendorExtension> extension : adhocGroup->getByType("kactus2:adHocVisible"))
            {
                QSharedPointer<AL_IPXACTModels::Kactus2Placeholder> portExtension = extension.dynamicCast<AL_IPXACTModels::Kactus2Placeholder>();
                if (portExtension->getAttributeValue("portName") == portName)
                {
                    adhocGroup->removeFromGroup(portExtension);
                }
            }

            if (adhocGroup->getByType("kactus2:adHocVisible").isEmpty())
            {
                getDesign()->getVendorExtensions()->removeAll(adhocExtension);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::getDiagramAdHocPort()
    //-----------------------------------------------------------------------------
    HWConnectionEndpoint* HWDesignDiagram::getDiagramAdHocPort(QString const& portName)
    {
        for (QGraphicsItem* item : items())
        {
            if (item->type() == HierarchicalPortItem::Type &&
                static_cast<HierarchicalPortItem*>(item)->name().compare(portName) == 0)
            {
                return static_cast<HWConnectionEndpoint*>(item);
            }
        }

        return 0;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::onCopyAction()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::onCopyAction()
    {
        if (!isProtected())
        {
            QList<QGraphicsItem*> items = selectedItems();
            int type = getCommonItemType(items);

            if (type == HierarchicalBusInterfaceItem::Type || type == ActiveBusInterfaceItem::Type)
            {
                BusInterfaceCollectionCopyData collection;
                copyInterfaces(items, collection);

                QMimeData* mimeData = new QMimeData();
                mimeData->setImageData(QVariant::fromValue(collection));
                QApplication::clipboard()->setMimeData(mimeData);
            }
            else if (type == HWComponentItem::Type)
            {
                ComponentCollectionCopyData collection;
                copyInstances(items, collection);

                QMimeData* mimeData = new QMimeData();
                mimeData->setImageData(QVariant::fromValue(collection));
                QApplication::clipboard()->setMimeData(mimeData);
            }
            else if (type == HWColumn::Type)
            {
                std::sort(items.begin(), items.end(), &sortByX);

                ColumnCollectionCopyData collection;

                for (QGraphicsItem* item : items)
                {
                    HWColumn* column = static_cast<HWColumn*>(item);

                    collection.columns.append(ColumnCopyData());
                    ColumnCopyData& columnData = collection.columns.back();
                    columnData.desc = column->getColumnDesc();

                    copyInstances(column->getItems(), columnData.components);
                    copyInterfaces(column->getItems(), columnData.interfaces);
                }

                QMimeData* mimeData = new QMimeData();
                mimeData->setImageData(QVariant::fromValue(collection));
                QApplication::clipboard()->setMimeData(mimeData);
            }
        }

        prepareContextMenuActions();
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::onPasteAction()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::onPasteAction()
    {
        if (isProtected())
        {
            return;
        }

        QList<QGraphicsItem*> selection = selectedItems();
        int selectionType = getCommonItemType(selection);

        QMimeData const* mimeData = QApplication::clipboard()->mimeData();

        if (selectionType == HWComponentItem::Type)
        {
            pasteInterfacesToDraftComponent(static_cast<HWComponentItem*>(selection.first()));
        }
        else if (mimeData->imageData().canConvert<ComponentCollectionCopyData>() && selection.empty())
        {
            pasteComponentsToColumn();
        }
        else if (mimeData->imageData().canConvert<ColumnCollectionCopyData>() &&
            (selection.empty() || selectionType == HWColumn::Type))
        {
            pasteColumns();
        }
        else if (mimeData->imageData().canConvert<BusInterfaceCollectionCopyData>() && selection.empty()) 
        {
            pasteHierarchicalInterfaces(mimeData);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::pasteInterfacesToDraftComponent()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::pasteInterfacesToDraftComponent(HWComponentItem* targetItem)
    {
        // Paste interfaces only to draft components.
        if (targetItem->isDraft())
        {
            QMimeData const* mimedata = QApplication::clipboard()->mimeData();
            if (mimedata->hasImage() && mimedata->imageData().canConvert<BusInterfaceCollectionCopyData>())
            {				
                BusInterfaceCollectionCopyData collection = mimedata->imageData().value<BusInterfaceCollectionCopyData>();

                QSharedPointer<QUndoCommand> pasteUndoCommand(new QUndoCommand());
                pasteInterfaces(collection, targetItem, pasteUndoCommand.data());
                getEditProvider()->addCommand(pasteUndoCommand);

                // Update sidebar view.
                //emit componentSelected(targetItem);
                emit AwmSignal::GetInst()->signalHelpUrlRequested("hwdesign/hwinstance.html");
                emit AwmSignal::GetInst()->signalDesignDiagramNotifyUserComponentSelected(this, targetItem);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::pasteComponentsToColumn()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::pasteComponentsToColumn()
    {
        GraphicsColumn* column = getLayout()->findColumnAt(contextMenuPosition());
        if (column != 0)
        {
            QMimeData const* mimeData = QApplication::clipboard()->mimeData();
            ComponentCollectionCopyData collection = mimeData->imageData().value<ComponentCollectionCopyData>();

            QSharedPointer<QUndoCommand> pasteUndoCommand(new QUndoCommand());
            createComponentPasteCommand(collection, column, pasteUndoCommand.data(), true);
        
            getEditProvider()->addCommand(pasteUndoCommand);
            pasteUndoCommand->redo();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::pasteColumns()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::pasteColumns()
    {
        QMimeData const* mimeData = QApplication::clipboard()->mimeData();
        ColumnCollectionCopyData collection = mimeData->imageData().value<ColumnCollectionCopyData>();

        QSharedPointer<QUndoCommand> parentCommand(new QUndoCommand());

        QPointF columnPosition = findCursorPositionMappedToScene();

        for (ColumnCopyData const& columnData : collection.columns)
        {
            QSharedPointer<AL_IPXACTModels::ColumnDesc> columnCopy(new AL_IPXACTModels::ColumnDesc(*columnData.desc));
            HWColumn* columnItem = new HWColumn(columnCopy, getLayout().data());
            columnItem->setPos(columnPosition);

            new HWColumnAddCommand(getLayout().data(), columnItem, this, parentCommand.data());

            createComponentPasteCommand(columnData.components, columnItem, parentCommand.data(), false);
        
            pasteTopLevelInterfaces(columnData.interfaces, columnItem, parentCommand.data(), false);

            columnPosition += QPointF(columnCopy->getWidth(), 0);
        }

        getEditProvider()->addCommand(parentCommand);
        parentCommand->redo();

        emit clearItemSelection();
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::pasteHierarchicalInterfaces()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::pasteHierarchicalInterfaces(QMimeData const* mimeData)
    {
        GraphicsColumn* column = getLayout()->findColumnAt(contextMenuPosition());
        if (column != 0 )
        {
            BusInterfaceCollectionCopyData collection = mimeData->imageData().value<BusInterfaceCollectionCopyData>();

            QSharedPointer<QUndoCommand> pasteUndoCommand(new QUndoCommand());
            pasteTopLevelInterfaces(collection, column, pasteUndoCommand.data(), true);

            if (pasteUndoCommand->childCount() > 0)
            {
                getEditProvider()->addCommand(pasteUndoCommand); 
            }

            emit clearItemSelection();       
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::onAddToLibraryAction()
    // Changed: 14.09.2026 — Continue/Skip uses MetroMessageDialog::Ask.
    // Changed: 14.09.2026 — Chip Design opens HWDesignWidget/HWDesignDiagram, not Ex.
    // Changed: 14.09.2026 — Metro card + Project Library write (same as HWDesignDiagramEx).
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::onAddToLibraryAction()
    {
        if (!singleSelection())
        {
            return;
        }

        QGraphicsItem* selection = selectedItems().first();
        if (selection != 0 && selection->type() == HWComponentItem::Type)
        {
            selection->setSelected(true);
            HWComponentItem* componentItem = qgraphicsitem_cast<HWComponentItem *>(selection);

            QSharedPointer<AL_IPXACTModels::Component> targetComponent = componentItem->componentModel();

            // Set the instance name as default name suggestion.
            VLNV componentVLNV = targetComponent->getVlnv();
            componentVLNV.setName(componentItem->name());

            MetroAddComponentToLibraryDialog::Result addResult;
            if (MetroAddComponentToLibraryDialog::Exec(getParent(), getLibraryInterface(),
                componentVLNV, &addResult))
            {
                VLNV vlnv = addResult.ComponentVlnv;

                QSharedPointer<QUndoCommand> cmd(new ComponentPacketizeCommand(this, componentItem, vlnv));

                targetComponent->setVlnv(vlnv);
                targetComponent->setHierarchy(addResult.ProductHierarchy);
                targetComponent->setFirmness(addResult.Firmness);
                targetComponent->setTags(addResult.Tags);

                for (ConnectionEndpoint* interfacePoint : componentItem->getEndpoints())
                {
                    interfacePoint->setSelectionHighlight(true);
                    interfacePoint->setTemporary(false);

                    ConnectionEndpoint* definedPoint(0);

                    for (GraphicsConnection* connection : interfacePoint->getConnections())
                    {
                        if (connection->endpoint1() != interfacePoint && !connection->endpoint1()->isTemporary())
                        {
                            definedPoint = connection->endpoint1();
                            break;
                        }
                        else if (connection->endpoint2() != interfacePoint && !connection->endpoint2()->isTemporary())
                        {
                            definedPoint = connection->endpoint2();
                            break;
                        }
                    }

                    if (definedPoint)
                    {
                        copyMode(definedPoint, interfacePoint, cmd.data());
                        copyType(definedPoint, interfacePoint, cmd.data());
                        copyPortMapsAndPhysicalPorts(definedPoint->getOwnerComponent(),
                            definedPoint->getBusInterface(), definedPoint->encompassingComp(), interfacePoint,
                            cmd.data());
                    }

                    interfacePoint->setSelectionHighlight(false);
                    interfacePoint->updateInterface();
                }

                // Changed: 14.09.2026 — Persist under Project Library (library()), never designs/.
                getLibraryInterface()->writeModelToFile(addResult.Directory, targetComponent);

                getEditProvider()->addCommand(cmd);
                cmd->redo();

                // Changed: 14.09.2026 — Metro Continue/Skip (MetroMessageDialog::Ask), not QMessageBox.
                if (MetroMessageDialog::Ask(
                        getParent(),
                        tr("Do you want to continue packaging the component completely?"),
                        tr("Pressing Continue opens up the component editor."),
                        tr("Continue"),
                        tr("Skip")) == EMessageDialogResult::Affirmative)
                {
                    openInComponentEditor(componentItem);
                }
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::openDesignForComponent()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::openDesignForComponent(ComponentItem* component, QString const& viewName)
    {
        if (component->componentModel()->hasView(viewName))
        {
            emit openDesign(component->componentModel()->getVlnv(), viewName);
        }
    }

    // Changed: 27.10.2026 — A Project Design component is owned by the design handler.
    // getInterface() checks that handler before the project library, so double-click
    // opens the component (hierarchical view → HW Design) instead of Add to Library.
    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::mouseDoubleClickEvent()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::mouseDoubleClickEvent(QGraphicsSceneMouseEvent *mouseEvent)
    {
    #if 1//AWM_PROJECT == 0
        // Allow double click only when the mode is select.
        if (getMode() != EDrawMode::MODE_SELECT)
        {
            return;
        }

        // Find the item under the cursor.
        QGraphicsItem *item = itemAt(snapPointToGrid(mouseEvent->scenePos()), QTransform());

        if (item == 0)
        {
            return;
        }

        item = getBaseItemOf(item);

        if (item->type() == HWComponentItem::Type)
        {
            item->setSelected(true);
            HWComponentItem *comp = qgraphicsitem_cast<HWComponentItem *>(item);

            // Changed: 27.10.2026 — Design-handler VLNVs (chip/platform/system) are not
            // in the project library. Unknown VLNVs still open Add Component to Library.
            VLNV const componentVlnv = comp->componentModel()->getVlnv();
            AL_KactusAPI::LibraryInterface* owner = getInterface(componentVlnv);
            if (owner != nullptr && owner->contains(componentVlnv))
            {
                openComponentItem(comp);
            }
            else if (!isProtected())
            {           
               onAddToLibraryAction();
            }
        }
        else if (item->type() == HWColumn::Type)
        {
            if (!isProtected())
            {
                item->setSelected(true);
                HWColumn* column = qgraphicsitem_cast<HWColumn*>(item);

                ColumnEditDialog dialog(getParent(), false, column);

                if (dialog.exec() == QDialog::Accepted)
                {
                    int columnWidth = GraphicsColumnConstants::COMPONENT_COLUMN_WIDTH;

                    if (dialog.getContentType() == ColumnTypes::IO)
                    {
                        columnWidth = GraphicsColumnConstants::IO_COLUMN_WIDTH;
                    }

                    QSharedPointer<AL_IPXACTModels::ColumnDesc> desc(new AL_IPXACTModels::ColumnDesc(dialog.name(), dialog.getContentType(),
                        dialog.getAllowedItems(), columnWidth));

                    // Keep the previous width if the content type did not change.
                    if (dialog.getContentType() == column->getColumnDesc()->getContentType())
                    {
                        desc->setWidth(column->getColumnDesc()->getWidth());
                    }

                    QSharedPointer<QUndoCommand> cmd(new GraphicsColumnChangeCommand(column, desc, this));
                    getEditProvider()->addCommand(cmd);
                    cmd->redo();
                }
            }
        }
    #endif
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::dragEnterEvent()
    // Changed: 17.12.2026 — Accept image VLNV or application/x-vlnv so a tear-off
    // window still receives the dragged document type.
    // Changed: 14.09.2026 — Only Abstraction Definition may set dragBus_ (BusDef drop is rejected).
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::dragEnterEvent(QGraphicsSceneDragDropEvent * event)
    {
        dragCompType_ = AL_IPXACTModels::ColumnTypes::NONE;
        dragBus_ = false;

        // DEBUG: Print all available mime formats
        QStringList formats = event->mimeData()->formats();
        qDebug() << "Available mime formats:" << formats;
        for (const QString& format : formats) {
            qDebug() << "Format:" << format << "Data:" << event->mimeData()->data(format);
        }


        // Changed: 17.12.2026 — Locked diagrams still reject the drag. A missing
        // image VLNV falls back to application/x-vlnv instead of failing the enter.
        if (isProtected())
        {
            return;
        }

        VLNV const draggedVLNV = Local::VlnvFromDragMime(event->mimeData());
        if (!draggedVLNV.isValid())
        {
            return;
        }

        event->acceptProposedAction();

        AL_KactusAPI::LibraryInterface* libraryInterface = getInterface(draggedVLNV);

        // Changed: 14.09.2026 — BusDef drop on draft TOP IO left AbsDef empty; accept AbsDef only.
        if (draggedVLNV.getType() == VLNV::ABSTRACTIONDEFINITION)
        {
            dragBus_ = true;
        }
        else if (draggedVLNV.getType() == VLNV::COMPONENT)
        {
            // Determine the component type.
            QSharedPointer<AL_IPXACTModels::Document const> libComp = libraryInterface->getModelReadOnly(draggedVLNV);

            QSharedPointer<AL_IPXACTModels::Component const> component = libComp.dynamicCast<AL_IPXACTModels::Component const>();

            // component with given vlnv was not found
            if (!component) 
            {
    //            emit errorMessage(tr("Component with the VLNV %1 was not found in the library.").arg(
    //                draggedVLNV.toString()));
                return;
            }

            // Check if the implementation does not match with the edited component.
            if (component->getImplementation() != getEditedComponent()->getImplementation())
            {
                return;
            }

            // Changed: 22.10.2026 — chip/platform/subplat0/subplat1 may be instantiated
            // only in the parent design library. system cannot be instantiated.
            if (!AL_Comm::Validation::Design::Create::CanInstantiateInParent(
                    draggedVLNV.getLibrary(),
                    getEditedComponent()->getVlnv().getLibrary()))
            {
                return;
            }

            if (component->isBridge())
            {
                dragCompType_ = AL_IPXACTModels::ColumnTypes::BRIDGE;
            }
            else if (component->isChannel())
            {
                dragCompType_ = AL_IPXACTModels::ColumnTypes::CHANNEL;
            }
            else
            {
                dragCompType_ = AL_IPXACTModels::ColumnTypes::COMPONENT;
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::dragLeaveEvent()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::dragLeaveEvent(QGraphicsSceneDragDropEvent*)
    {
        dragCompType_ = AL_IPXACTModels::ColumnTypes::NONE;
        dragBus_ = false;
    
        if (dragEndPoint_)
        {
            dragEndPoint_->setHighlight(ConnectionEndpoint::HIGHLIGHT_OFF);
            dragEndPoint_ = 0;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::dropEvent()
    // Changed: 17.12.2026 — Read image VLNV, then application/x-vlnv, for tear-off drops.
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::dropEvent(QGraphicsSceneDragDropEvent *event)
    {
        // Changed: 17.12.2026 — Same VLNV resolution as dragEnterEvent.
        VLNV const droppedVLNV = Local::VlnvFromDragMime(event->mimeData());
        if (!droppedVLNV.isValid())
        {
            return;
        }

        AL_KactusAPI::LibraryInterface* libraryInterface = getInterface(droppedVLNV);

        // Changed: 22.10.2026 — Reject a design-hierarchy library that is not the
        // child of the open design library before creating an instance.
        if (droppedVLNV.getType() == VLNV::COMPONENT &&
            !AL_Comm::Validation::Design::Create::CanInstantiateInParent(
                droppedVLNV.getLibrary(),
                getEditedComponent()->getVlnv().getLibrary()))
        {
            QMessageBox msgBox(QMessageBox::Warning, QCoreApplication::applicationName(),
                AL_Comm::Validation::Design::Create::InstantiateDeniedMessage(
                    droppedVLNV.getLibrary(),
                    getEditedComponent()->getVlnv().getLibrary()),
                QMessageBox::Ok, getParent());
            msgBox.exec();
            return;
        }

        updateDropAction(event);

        // Check if the dragged item was a valid one.
        if (dragCompType_ != ColumnTypes::NONE)
        {
            // Do not allow self-instantiation.
            if (droppedVLNV == getEditedComponent()->getVlnv())
            {
                QMessageBox msgBox(QMessageBox::Warning, QCoreApplication::applicationName(),
                    tr("Component cannot be instantiated to its own design."), QMessageBox::Ok, getParent());
                msgBox.exec();
                return;
            }

            // Create the component model.
            QSharedPointer<AL_IPXACTModels::Component> dropComponent = libraryInterface->getModel(droppedVLNV).staticCast<AL_IPXACTModels::Component>();

            // Disallow instantiation of components marked as template.
    //        if (dropComponent->getFirmness() == AL_IPXACTModels::KactusAttribute::TEMPLATE)
    //        {
    //            QMessageBox msgBox(QMessageBox::Warning, QCoreApplication::applicationName(),
    //                tr("Template component cannot be directly instantiated in a design. "
    //                "Save the template component as a new non-template component to enable instantiation."),
    //                QMessageBox::Ok, getParent());
    //            msgBox.exec();
    //            return;
    //        }

            // Act based on the selected drop action.
            if (event->dropAction() == Qt::CopyAction)
            {
                QSharedPointer<QUndoCommand> addCommand(new QUndoCommand());
                QString instanceName = createInstanceName(dropComponent->getVlnv().getName());

                HWComponentItem* createdItem = createComponentItem(dropComponent, instanceName,
                    event->scenePos(), addCommand.data());

                if (createdItem)
                {
                    getEditProvider()->addCommand(addCommand);

                    emit inputMessage("putlib " + designVLNV.getVendor() + " " + designVLNV.getLibrary() + " " + designVLNV.getName().remove(".design") + " " + designVLNV.getVersion() + " " + droppedVLNV.getVendor() + " " + droppedVLNV.getLibrary() + " " + droppedVLNV.getName() + " " + droppedVLNV.getVersion());

                    emit noticeMessage("[ SYSTEM ] | Put Library | Library has been added on Schematic.");
                }
            }
            else if (event->dropAction() == Qt::MoveAction)
            {
                replaceComponentItemAtPositionWith(event->scenePos(), dropComponent);
            }
        }
        else if (dragBus_ && dragEndPoint_ != 0)
        {
            setInterfaceVLNVatEndpoint(libraryInterface, droppedVLNV);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::setInterfaceVLNVatEndpoint()
    // Changed: 14.09.2026 — Require Abstraction Definition; BusDef-only drop is ignored.
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::setInterfaceVLNVatEndpoint(AL_KactusAPI::LibraryInterface* libraryInterface, VLNV const& droppedVLNV)
    {
        Q_ASSERT(libraryInterface->contains(droppedVLNV));

        // Changed: 14.09.2026 — BusDef drop does not fill AbsDef; AbsDef carries bus type.
        if (libraryInterface->getDocumentType(droppedVLNV) != VLNV::ABSTRACTIONDEFINITION)
        {
            return;
        }

        QSharedPointer<AL_IPXACTModels::AbstractionDefinition const> absDef =
            libraryInterface->getModelReadOnly(droppedVLNV).staticCast<AL_IPXACTModels::AbstractionDefinition const>();
        if (absDef.isNull())
        {
            return;
        }

        VLNV const busVLNV = absDef->getBusType();
        VLNV const absdefVLNV = droppedVLNV;

        Q_ASSERT(busVLNV.getType() == VLNV::BUSDEFINITION);

        // Ask the user for the interface mode.
        BusInterfaceDialog dialog(getParent());
        dialog.addMode(General::MIRROREDMASTER);
        dialog.addMode(General::SLAVE);
        dialog.addMode(General::MIRROREDSLAVE);
        dialog.addMode(General::SYSTEM);
        dialog.addMode(General::MIRROREDSYSTEM);
        dialog.addMode(General::MASTER);

        int result = dialog.exec();
        dragEndPoint_->setHighlight(ConnectionEndpoint::HIGHLIGHT_OFF);

        if (result == QDialog::Accepted)
        {
            QString activeView = getActiveViewForEndPoint(dragEndPoint_);

            QSharedPointer<QUndoCommand> typeCommand(
                new EndPointTypesCommand(dragEndPoint_, busVLNV, absdefVLNV, activeView));
            new EndpointChangeCommand(dragEndPoint_, dialog.getSelectedMode(), typeCommand.data());

            getEditProvider()->addCommand(typeCommand);
            typeCommand->redo();

            dragEndPoint_ = 0;
        }    
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::replaceComponentItemAt()
    // Changed: 14.09.2026 — Metro ShowYesNo, not QMessageBox.
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::replaceComponentItemAtPositionWith(QPointF position, QSharedPointer<AL_IPXACTModels::Component> component)
    {
        // Replace the underlying component with the new one.
        HWComponentItem* previousItem = static_cast<HWComponentItem*>(getTopmostComponent(position));
        Q_ASSERT(previousItem != 0);

        // Changed: 14.09.2026 — Metro ShowYesNo, not QMessageBox.
        if (MetroMessageDialog::ShowYesNo(
            getParent(),
            tr("Component instance '%1' is about to be replaced with an instance of %2. Continue and replace?").arg(
            previousItem->name(), component->getVlnv().toString()),
            QString()) == EMessageDialogResult::Affirmative)
        {
            QSharedPointer<QUndoCommand> parentCommand(new QUndoCommand());

            // Create instance of the dropped component.
            HWComponentItem* newCompItem = createComponentItem(component, previousItem->name(), previousItem->scenePos(),
                parentCommand.data());

            // Perform the replacement.
            ReplaceComponentCommand* replaceCommand(
                new ReplaceComponentCommand(previousItem, newCompItem, this, parentCommand.data()));

            connect(replaceCommand, SIGNAL(componentInstantiated(ComponentItem*)),
                this, SIGNAL(componentInstantiated(ComponentItem*)), Qt::UniqueConnection);
            connect(replaceCommand, SIGNAL(componentInstanceRemoved(ComponentItem*)),
                this, SIGNAL(componentInstanceRemoved(ComponentItem*)), Qt::UniqueConnection);

            replaceCommand->redo();

            // Remove the old component.
            ComponentDeleteCommand* deleteCmd = new ComponentDeleteCommand(this, 
                getLayout()->findColumnAt(previousItem->scenePos()), previousItem, parentCommand.data());

            connect(deleteCmd, SIGNAL(componentInstantiated(ComponentItem*)),
                this, SIGNAL(componentInstantiated(ComponentItem*)), Qt::UniqueConnection);
            connect(deleteCmd, SIGNAL(componentInstanceRemoved(ComponentItem*)),
                this, SIGNAL(componentInstanceRemoved(ComponentItem*)), Qt::UniqueConnection);

            deleteCmd->redo();

            getEditProvider()->addCommand(parentCommand);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::updateDropAction()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::updateDropAction(QGraphicsSceneDragDropEvent* event)
    {
        if (dragCompType_ != ColumnTypes::NONE)
        {
            // Find the topmost component under the cursor.
            ComponentItem* item = getTopmostComponent(event->scenePos());

            GraphicsColumn* column = getLayout()->findColumnAt(snapPointToGrid(event->scenePos()));

            // If the item is a HW component, determine whether the component can be replaced with the dragged one.
            if (item != 0 && item->type() == HWComponentItem::Type && column != 0)
            {
                if (column->getColumnDesc()->getAllowedItems() & dragCompType_)
                {
                    event->setDropAction(Qt::MoveAction);
                }
                else
                {
                    event->setDropAction(Qt::IgnoreAction);
                }
            }
            else
            {
                //ALOGD("column->getColumnDesc()->getAllowedItems()=" << column->getColumnDesc()->getAllowedItems());
                //ALOGD("dragCompType_=" << dragCompType_);
                //ALOGD("column=" << (column!=0));

                // Otherwise check whether the component can be placed to the underlying column.
                if (column != 0 && column->getColumnDesc()->getAllowedItems() & dragCompType_)
                {
                    event->setDropAction(Qt::CopyAction);
                }
                else
                {
                    event->setDropAction(Qt::IgnoreAction);
                }
            }

            event->accept();
        }

        else if (dragBus_)
        {        
            if (dragEndPoint_)
            {
                dragEndPoint_->setHighlight(ConnectionEndpoint::HIGHLIGHT_OFF);
            }
        
            dragEndPoint_ =  DiagramUtil::snapToItem<HWConnectionEndpoint>(event->scenePos(), this, AL_UI::GridSize);     

            // Allow the drop event if the end point is undefined.
            if (dragEndPoint_ != 0 && dragEndPoint_->isBus() && dragEndPoint_->isHierarchical() &&
                (dragEndPoint_->getBusInterface() == 0 || !dragEndPoint_->getBusInterface()->getBusType().isValid()))
            {
                event->setDropAction(Qt::CopyAction);
                dragEndPoint_->setHighlight(ConnectionEndpoint::HIGHLIGHT_HOVER);
            }
            else
            {
                event->setDropAction(Qt::IgnoreAction);
            }

            event->accept();
        }
        else
        {
            event->setDropAction(Qt::IgnoreAction);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::openComponentActionEnabled()
    //-----------------------------------------------------------------------------
    bool HWDesignDiagram::openComponentActionEnabled() const
    {
        return singleSelection() && selectedItems().first()->type() == componentType() && !draftSelected();
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::itemIsCorrectType()
    //-----------------------------------------------------------------------------
    bool HWDesignDiagram::selectedItemIsCorrectType() const
    {
        int type = selectedItems().first()->type();

        return type == componentType() || type == HierarchicalBusInterfaceItem::Type ||
            type == ActiveBusInterfaceItem::Type || type == HWConnection::Type || type == AdHocConnectionItem::Type ||
            type == HWColumn::Type || type == HierarchicalPortItem::Type || type == ActivePortItem::Type ||
            type == StickyNote::Type || type == Association::Type;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::isHierarchicalComponent()
    //-----------------------------------------------------------------------------
    bool HWDesignDiagram::isHierarchicalComponent(QGraphicsItem* item) const
    {
        HWComponentItem* component = qgraphicsitem_cast<HWComponentItem*>(item);
        if (component)
        {
            return component->componentModel()->isHierarchical();
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::copyActionEnabled()
    //-----------------------------------------------------------------------------
    bool HWDesignDiagram::copyActionEnabled() const
    {
        if (selectedItems().empty())
        {
            return false;
        }

        int itemType = getCommonItemType(selectedItems());
        return (!isProtected() && 
            (itemType == ActiveBusInterfaceItem::Type || itemType == HierarchicalBusInterfaceItem::Type ||
             itemType == HWComponentItem::Type || itemType == HWColumn::Type));  
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::pasteActionEnabled()
    //-----------------------------------------------------------------------------
    bool HWDesignDiagram::pasteActionEnabled() const
    {
        // If the selection is empty, check if the clipboard contains components or a column.
        QMimeData const* mimeData = QApplication::clipboard()->mimeData();

        if (isProtected() || !mimeData || !mimeData->hasImage())
        {
            return false;
        }

        bool pasteEnabled = false;        

        QList<QGraphicsItem*> selection = selectedItems();
        int commonType = getCommonItemType(selection);

        if (selection.empty())
        {
            GraphicsColumn* column = getLayout()->findColumnAt(contextMenuPosition());

            pasteEnabled = (mimeData->imageData().canConvert<ColumnCollectionCopyData>() || 
                (column != 0 && mimeData->imageData().canConvert<ComponentCollectionCopyData>()) ||                                    
                (column != 0 && mimeData->imageData().canConvert<BusInterfaceCollectionCopyData>()));
        }
        else if (commonType == HWColumn::Type)
        {
            pasteEnabled = mimeData->imageData().canConvert<ColumnCollectionCopyData>();
        }
        else
        {
            pasteEnabled = singleSelection() && draftSelected() && 
                mimeData->imageData().canConvert<BusInterfaceCollectionCopyData>();
        }

        return pasteEnabled;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::openComponentByActiveView()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::openComponentByActiveView(ComponentItem* comp)
    {
        QString viewName = getActiveViewOf(comp);

        // if view was found
        if (comp->componentModel()->hasView(viewName) && hierarchicalViewsOf(comp).contains(viewName))
        {
            openDesignForComponent(comp, viewName);
        }
        else
        {
            openInComponentEditor(comp);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::hierarchicalViewsOf()
    //-----------------------------------------------------------------------------
    QStringList HWDesignDiagram::hierarchicalViewsOf(ComponentItem* component) const
    {
        return component->componentModel()->getHierViews();
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::componentType()
    //-----------------------------------------------------------------------------
    int HWDesignDiagram::componentType() const
    {
        return HWComponentItem::Type;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::offpageConnectorType()
    //-----------------------------------------------------------------------------
    int HWDesignDiagram::offpageConnectorType() const
    {
        return OffPageConnectorItem::Type;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::connectionType()
    //-----------------------------------------------------------------------------
    int HWDesignDiagram::connectionType() const
    {
        return HWConnection::Type;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::findOrCreateInterfaceExtensionGroup()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::InterfaceGraphicsData> HWDesignDiagram::findOrCreateInterfaceExtensionGroup(
        QSharedPointer<AL_IPXACTModels::Design> design, QString const& busInterfaceName)
    {
        for (QSharedPointer<AL_IPXACTModels::InterfaceGraphicsData> graphicsData : design->getInterfaceGraphicsData())
        {
            if (busInterfaceName == graphicsData->getName())
            {
                return graphicsData;
            }
        }

        QSharedPointer<AL_IPXACTModels::InterfaceGraphicsData> dataGroup (new AL_IPXACTModels::InterfaceGraphicsData(busInterfaceName));
        dataGroup->setDirection(QVector2D(1, 0));
        design->getVendorExtensions()->append(dataGroup);

        return dataGroup;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::onSelected()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::onSelected(QGraphicsItem* newSelection)
    {
        if (newSelection != nullptr && newSelection->scene() == nullptr)
        {
            return;
        }

        // Activate the correct views when something has been selected.
        if (newSelection != 0)
        {
            // Check if the selected item was a component.
            if (newSelection->type() == HWComponentItem::Type)
            {
                HWComponentItem* comp = qgraphicsitem_cast<HWComponentItem *>(newSelection);
                
                //emit componentSelected(comp);
                emit AwmSignal::GetInst()->signalDesignDiagramNotifyUserComponentSelected(this, comp);

                emit AwmSignal::GetInst()->signalHelpUrlRequested("hwdesign/hwinstance.html");
            }
            // Check if the selected item was a port.
            else if (newSelection->type() == ActiveBusInterfaceItem::Type)
            {
                ActiveBusInterfaceItem* port = qgraphicsitem_cast<ActiveBusInterfaceItem*>(newSelection);
                emit interfaceSelected(port);
                emit AwmSignal::GetInst()->signalDesignDiagramNotifyUserInterfaceSelected(this, port);

                emit AwmSignal::GetInst()->signalHelpUrlRequested("hwdesign/busport.html");
            }
            // Check if the selected item was an interface.
            else if (newSelection->type() == HierarchicalBusInterfaceItem::Type)
            {
                HierarchicalBusInterfaceItem* interface = qgraphicsitem_cast<HierarchicalBusInterfaceItem*>(newSelection);
                emit interfaceSelected(interface);
                emit AwmSignal::GetInst()->signalDesignDiagramNotifyUserInterfaceSelected(this, interface);

                emit AwmSignal::GetInst()->signalHelpUrlRequested("hwdesign/busport.html");
            }
            // Check if the selected item was an ad-hoc port.
            else if (newSelection->type() == ActivePortItem::Type)
            {
                ActivePortItem* adHocPort = static_cast<ActivePortItem*>(newSelection);
                emit interfaceSelected(adHocPort);
                emit AwmSignal::GetInst()->signalDesignDiagramNotifyUserInterfaceSelected(this, adHocPort);

                emit AwmSignal::GetInst()->signalHelpUrlRequested("hwdesign/adhocport.html");
            }
            // Check if the selected item was an ad-hoc interface.
            else if (newSelection->type() == HierarchicalPortItem::Type)
            {
                HierarchicalPortItem* adHocIf = static_cast<HierarchicalPortItem*>(newSelection);
                emit interfaceSelected(adHocIf);
                emit AwmSignal::GetInst()->signalDesignDiagramNotifyUserInterfaceSelected(this, adHocIf);

                emit AwmSignal::GetInst()->signalHelpUrlRequested("hwdesign/adhocport.html");
            }
		    // check if the selected item was a connection
		    else if (newSelection->type() == HWConnection::Type)
            {
			    HWConnection* connection = qgraphicsitem_cast<HWConnection*>(newSelection);
			    emit connectionSelected(connection);
                emit AwmSignal::GetInst()->signalDesignDiagramNotifyUserConnectionSelected(this, connection);

                emit AwmSignal::GetInst()->signalHelpUrlRequested("hwdesign/connection.html");
		    }
            else if (newSelection->type() == AdHocConnectionItem::Type)
            {
                AdHocConnectionItem* connection = qgraphicsitem_cast<AdHocConnectionItem*>(newSelection);
                emit connectionSelected(connection);
                emit AwmSignal::GetInst()->signalDesignDiagramNotifyUserConnectionSelected(this, connection);
                emit AwmSignal::GetInst()->signalHelpUrlRequested("hwdesign/adhocconnection.html");
            }
            else
            {
                // inform others that nothing is currently selected
                emit clearItemSelection();
                emit AwmSignal::GetInst()->signalHelpUrlRequested("hwdesign/hwdesign.html");
            }
        }
        else
        {
            // Clear the selection.
            emit clearItemSelection();
            emit AwmSignal::GetInst()->signalHelpUrlRequested("hwdesign/hwdesign.html");
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::createConnection()
    //-----------------------------------------------------------------------------
    GraphicsConnection* HWDesignDiagram::createConnection(ConnectionEndpoint* startPoint, ConnectionEndpoint* endPoint)
    {    
        QSharedPointer<AL_IPXACTModels::ConnectionRoute> route(new AL_IPXACTModels::ConnectionRoute(""));
    
        GraphicsConnection* connection;

        if (startPoint->isAdHoc())
        {
            QSharedPointer<AL_IPXACTModels::AdHocConnection> adHocConnection(new AL_IPXACTModels::AdHocConnection(""));
        
            if (startPoint->isHierarchical())
            {
                QSharedPointer<AL_IPXACTModels::PortReference> startReference(new AL_IPXACTModels::PortReference(startPoint->getPort()->name()));
                adHocConnection->getExternalPortReferences()->append(startReference);
            }
            else
            {
                QSharedPointer<AL_IPXACTModels::PortReference> startReference(new AL_IPXACTModels::PortReference(startPoint->getPort()->name(),
                    startPoint->encompassingComp()->name()));
                adHocConnection->getInternalPortReferences()->append(startReference);
            }
        
            if (endPoint->isHierarchical())
            {
                QSharedPointer<AL_IPXACTModels::PortReference> endReference(new AL_IPXACTModels::PortReference(endPoint->name()));
                adHocConnection->getExternalPortReferences()->append(endReference);
            }
            else
            {
                QSharedPointer<AL_IPXACTModels::PortReference> endReference(new AL_IPXACTModels::PortReference(endPoint->name(),
                    endPoint->encompassingComp()->name()));
                adHocConnection->getInternalPortReferences()->append(endReference);
            }

            connection = new AdHocConnectionItem(startPoint, endPoint, adHocConnection, route, this);   

            QString connectionName = connection->createDefaultName();
            adHocConnection->setName(connectionName);
            route->setName(connectionName);
            connection->setLineWidth(1);
        }
        else
        {
            QSharedPointer<AL_IPXACTModels::Interconnection> interconnection(new AL_IPXACTModels::Interconnection());

            if (startPoint->isHierarchical())
            {
                QSharedPointer<AL_IPXACTModels::HierInterface> startInterface(new AL_IPXACTModels::HierInterface(startPoint->name()));
                interconnection->getHierInterfaces()->append(startInterface);
            }
            else
            {
                QSharedPointer<AL_IPXACTModels::ActiveInterface> startInterface(
                    new AL_IPXACTModels::ActiveInterface(startPoint->encompassingComp()->name(), startPoint->name()));
                interconnection->setStartInterface(startInterface);
            }

            if (endPoint->isHierarchical())
            {
                QSharedPointer<AL_IPXACTModels::HierInterface> endInterface(new AL_IPXACTModels::HierInterface(endPoint->name()));
                interconnection->getHierInterfaces()->append(endInterface);
            }
            else
            {
                QSharedPointer<AL_IPXACTModels::ActiveInterface> endInterface(
                    new AL_IPXACTModels::ActiveInterface(endPoint->encompassingComp()->name(), endPoint->name()));
                if (startPoint->isHierarchical())
                {
                    interconnection->setStartInterface(endInterface);
                }
                else
                {
                    interconnection->getActiveInterfaces()->append(endInterface);
                }            
            }

            connection = new HWConnection(startPoint, endPoint, interconnection, route, this);  

            QString connectionName = connection->createDefaultName();
            interconnection->setName(connectionName);
            route->setName(connectionName);
        }
    
        return connection;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::createConnection()
    //-----------------------------------------------------------------------------
    GraphicsConnection* HWDesignDiagram::createConnection(ConnectionEndpoint* startPoint, QPointF const& endPoint)
    {
        if (startPoint->isAdHoc())
        {
            return new AdHocConnectionItem(startPoint->scenePos(), startPoint->getDirection(), endPoint,
                QVector2D(0.0f, 0.0f), this);
        }
        else
        {
            return new HWConnection(startPoint->scenePos(), startPoint->getDirection(), endPoint,
                QVector2D(0.0f, 0.0f), this);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::createAddCommandForConnection()
    //-----------------------------------------------------------------------------
    QSharedPointer<QUndoCommand> HWDesignDiagram::createAddCommandForConnection(GraphicsConnection* connection)
    {
        AdHocConnectionItem* adhocConnection = dynamic_cast<AdHocConnectionItem*>(connection);
        if (adhocConnection)
        {
            return QSharedPointer<QUndoCommand>(new AdHocConnectionAddCommand(this, adhocConnection, getDesign()));
        }

        HWConnection* hwConnection = dynamic_cast<HWConnection*>(connection);
        if (hwConnection)
        {
            QSharedPointer<QUndoCommand> connectionCommand(new ConnectionAddCommand(this, hwConnection, getDesign()));

            ConnectionEndpoint* startPoint = connection->endpoint1();
            ConnectionEndpoint* endPoint = connection->endpoint2();

            ConnectionEndpoint* definedPoint = 0;
            ConnectionEndpoint* draftPoint = 0;
        
            if (!startPoint->isTypeLocked())
            {
                draftPoint = startPoint;
            }
            else
            {
                definedPoint = startPoint;
            }

            if (!endPoint->isTypeLocked())
            {
                draftPoint = endPoint;
            }
            else
            {
                definedPoint = endPoint;
            }

            if (definedPoint && draftPoint && draftPoint->isHierarchical())
            {
                if (!copyDefinitions(definedPoint, draftPoint, hwConnection, connectionCommand.data()))
                {
                    connectionCommand->undo();
                    return QSharedPointer<QUndoCommand>(new QUndoCommand());
                }
            }

            QString con_name = connection->createDefaultName();

            QString con_start_port = connection->endpoint1()->name();
            QString con_end_port = connection->endpoint2()->name();

            QString con_start;
            QString con_end;

            QString command = "";
            QString command_start = "";
            QString command_end = "";

            bool isStartHaveTopIO;
            bool isEndHaveTopIO;

            QStringList con_name_split = con_name.split(con_start_port + "_to_" + con_end_port);

            if (con_name_split.size() < 2 || con_name_split.size() > 2)
            {
                con_name = connection->createDefaultName();
                QString con_temp_port = con_start_port;

                con_start_port = con_end_port;
                con_end_port = con_temp_port;

                con_name_split = con_name.split(con_start_port + "_to_" + con_end_port);

                if (con_name_split.size() < 2 || con_name_split.size() > 2)
                {
                    con_start_port = connection->endpoint1()->name();
                    con_end_port = connection->endpoint2()->name();
                    con_name = connection->createDefaultName();

                    con_name_split = con_name.split(con_start_port + "_to_");

                    if (con_name_split.size() < 2 || con_name_split.size() > 2)
                    {
                        QString message = "[ ERROR ] | Connect | Something is wrong while parsing connection.";
                        emit errorMessage(message);
                    }

                    else
                    {
                        con_start = con_name_split[0] + con_start_port;
                        con_end = con_name_split[1];

                        if (con_start == con_start_port)
                        {
                            command_start = "topio " + con_start_port;
                            isStartHaveTopIO = true;
                        }

                        else
                        {
                            command_start = con_start.remove("_" + con_start_port) + " " + con_start_port;
                            isStartHaveTopIO = false;
                        }

                        if (con_end == con_end_port)
                        {
                            command_end = "topio " + con_end_port;
                            isEndHaveTopIO = true;
                        }

                        else
                        {
                            command_end = con_end.remove("_" + con_end_port) + " " + con_end_port;
                            isEndHaveTopIO = false;
                        }
                    }
                }

                else
                {
                    con_start = con_name_split[0] + con_start_port;
                    con_end = con_end_port + con_name_split[1];

                    if (con_start == con_start_port)
                    {
                        command_start = "topio " + con_start_port;
                        isStartHaveTopIO = true;
                    }

                    else
                    {
                        command_start = con_start.remove("_" + con_start_port) + " " + con_start_port;
                        isStartHaveTopIO = false;
                    }

                    if (con_end == con_end_port)
                    {
                        command_end = "topio " + con_end_port;
                        isEndHaveTopIO = true;
                    }

                    else
                    {
                        command_end = con_end.remove(con_end_port + "_") + " " + con_end_port;
                        isEndHaveTopIO = false;
                    }
                }
            }

            else
            {
                con_start = con_name_split[0] + con_start_port;
                con_end = con_end_port + con_name_split[1];

                if (con_start == con_start_port)
                {
                    command_start = "topio " + con_start_port;
                    isStartHaveTopIO = true;
                }

                else
                {
                    command_start = con_start.remove("_" + con_start_port) + " " + con_start_port;
                    isStartHaveTopIO = false;
                }

                if (con_end == con_end_port)
                {
                    command_end = "topio " + con_end_port;
                    isEndHaveTopIO = true;
                }

                else
                {
                    command_end = con_end.remove(con_end_port + "_") + " " + con_end_port;
                    isEndHaveTopIO = false;
                }
            }

            if (isStartHaveTopIO == true && isEndHaveTopIO == false)
            {
                command = "connect " + designVLNV.getVendor() + " " + designVLNV.getLibrary() + " " + designVLNV.getName().remove(".design") + " " + designVLNV.getVersion() + " ioip " + command_start + " " + command_end;
                emit inputMessage(command);
            }

            else if (isStartHaveTopIO == false && isEndHaveTopIO == true)
            {
                command = "connect " + designVLNV.getVendor() + " " + designVLNV.getLibrary() + " " + designVLNV.getName().remove(".design") + " " + designVLNV.getVersion() + " ipio " + command_start + " " + command_end;
                emit inputMessage(command);
            }

            else if (isStartHaveTopIO == false && isEndHaveTopIO == false)
            {
                command = "connect " + designVLNV.getVendor() + " " + designVLNV.getLibrary() + " " + designVLNV.getName().remove(".design") + " " + designVLNV.getVersion() + " ipip " + command_start + " " + command_end;
                emit inputMessage(command);
            }

            else
            {
                QString message = "[ ERROR ] | Connect | Something is wrong on connect.";
                emit errorMessage(message);
            }

            return connectionCommand;
        }

        return QSharedPointer<QUndoCommand>(new QUndoCommand());
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::copyDefinitions()
    //-----------------------------------------------------------------------------
    bool HWDesignDiagram::copyDefinitions(ConnectionEndpoint* definedPoint, ConnectionEndpoint* undefinedPoint,
        HWConnection* definingConnection, QUndoCommand* parentCommand)
    {    
        if (undefinedPoint->isHierarchical() && hasDefaultName(undefinedPoint))
        {
            copyInterfaceName(definedPoint, undefinedPoint, definingConnection, parentCommand);
        }
    
        copyMode(definedPoint, undefinedPoint, parentCommand);

        copyType(definedPoint, undefinedPoint, parentCommand);
   
        return copyPortsAndMapsForHierarchicalPoint(definedPoint, undefinedPoint, parentCommand);
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::hasDefaultName()
    //-----------------------------------------------------------------------------
    bool HWDesignDiagram::hasDefaultName(ConnectionEndpoint const* connectionPoint) const
    {
        QRegularExpression defaultInterfaceName("bus(_\\d+)?");
        return defaultInterfaceName.match(connectionPoint->name()).hasMatch();
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::copyInterfaceName()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::copyInterfaceName(ConnectionEndpoint* sourceInterface,
        ConnectionEndpoint* targetInterface, HWConnection* definingConnection, QUndoCommand* parentCommand)
    {
        QString previousName = targetInterface->name();
    
        QStringList reservedNames = getTopLevelInterfaceNames();
        QString interfaceName = generateUniqueName(sourceInterface->name(), reservedNames);
       
        QList<QSharedPointer<AL_IPXACTModels::HierInterface> > affectedInterfaces = findInterfacesByName(previousName, definingConnection->getInterconnection());

        QUndoCommand* nameCommand = new EndpointNameChangeCommand(targetInterface, interfaceName, affectedInterfaces,
            parentCommand);
        nameCommand->redo();
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::findInterfacesByName()
    //-----------------------------------------------------------------------------
    QList<QSharedPointer<AL_IPXACTModels::HierInterface> > HWDesignDiagram::findInterfacesByName(QString const& previousName, 
         QSharedPointer<AL_IPXACTModels::Interconnection> connection) const
    {
        QList<QSharedPointer<AL_IPXACTModels::HierInterface> > foundInterfaces;

        for (QSharedPointer<AL_IPXACTModels::HierInterface> designInterface : *connection->getHierInterfaces())
        {
            if (designInterface->getBusReference().compare(previousName) == 0)
            {
                foundInterfaces.append(designInterface);
            }
        }

        return foundInterfaces;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::copyMode()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::copyMode(ConnectionEndpoint* sourceInterface, ConnectionEndpoint* targetInterface,
        QUndoCommand* parentCommand)
    {
        General::InterfaceMode selectedMode = targetInterface->getBusInterface()->getInterfaceMode();

        if (selectedMode == General::INTERFACE_MODE_COUNT)
        {
            General::InterfaceMode sourceMode = sourceInterface->getBusInterface()->getInterfaceMode();

            if (targetInterface->isHierarchical() || sourceInterface->isHierarchical())
            {
                selectedMode = sourceMode;
            }
            else
            {
                selectedMode = General::getCompatibleInterfaceMode(sourceMode);
            }
        }    

        QUndoCommand* modeChangeCommand = new EndpointChangeCommand(targetInterface, selectedMode, parentCommand);
        modeChangeCommand->redo();
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::copyType()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::copyType(ConnectionEndpoint* definedPoint, ConnectionEndpoint* draftPoint,
        QUndoCommand* parentCommand)
    {
        VLNV busVLNV = definedPoint->getBusInterface()->getBusType();

        QString activeView = getActiveViewForEndPoint(definedPoint);

        VLNV absVLNV;
        if (definedPoint && definedPoint->getBusInterface() &&
            definedPoint->getBusInterface()->getAbstractionContainingView(activeView))
        {
            QSharedPointer<AL_IPXACTModels::AbstractionType> sourceAbstraction =
                definedPoint->getBusInterface()->getAbstractionContainingView(activeView);
            if (sourceAbstraction)
            {
                absVLNV = *sourceAbstraction->getAbstractionRef().data();
            }
        }

        QUndoCommand* typeChangeCommand =
            new EndPointTypesCommand(draftPoint, busVLNV, absVLNV, activeView, parentCommand);
        typeChangeCommand->redo();
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::copyPortsAndMapsForHierarchicalPoint()
    // Changed: 14.09.2026 — ShowSelect Copy / Cancel only (drop Manual Setup).
    // Changed: 14.09.2026 — Metro ShowSelect (Copy / Manual Setup / Cancel), not QMessageBox.
    //-----------------------------------------------------------------------------
    bool HWDesignDiagram::copyPortsAndMapsForHierarchicalPoint(ConnectionEndpoint* sourcePoint,
        ConnectionEndpoint* targetPoint, QUndoCommand* parentCommand)
    {
        targetPoint->setSelectionHighlight(true);
        EMessageDialogResult const choice = MetroMessageDialog::ShowSelect(
            getParent(),
            tr("Do you want to auto-copy the port maps or perform a manual setup using the existing ports instead?"),
            tr("Copy copies port maps onto the TOP IO."),
            QStringList{ tr("Copy") },
            tr("Cancel"));
        targetPoint->setSelectionHighlight(false);

        bool setupDone = false;
        if (choice == EMessageDialogResult::Affirmative)
        {
            copyPortMapsAndPhysicalPorts(sourcePoint->getOwnerComponent(), sourcePoint->getBusInterface(),
                sourcePoint->encompassingComp(), targetPoint, parentCommand);
            setupDone = true;
        }

        return setupDone;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceItem::copyPortMapsAndPhysicalPorts()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::copyPortMapsAndPhysicalPorts(QSharedPointer<AL_IPXACTModels::Component> sourceComponent,
        QSharedPointer<AL_IPXACTModels::BusInterface> sourceInterface, ComponentItem* sourceInstanceItem, ConnectionEndpoint* target,
        QUndoCommand* parentCommand)
    {
        QString sourceView;
        if (!sourceInstanceItem)
        {
            sourceView = getTopView();
        }
        else
        {
            sourceView = getActiveViewOf(sourceInstanceItem);
        }

        QSharedPointer<AL_IPXACTModels::AbstractionType> sourceAbstraction = sourceInterface->getAbstractionContainingView(sourceView);

        if (!sourceAbstraction || (sourceAbstraction && !sourceAbstraction->getAbstractionRef()))
        {
           return;
        }

        VLNV abstractionVLNV = *sourceAbstraction->getAbstractionRef().data();
        QSharedPointer<AL_IPXACTModels::AbstractionDefinition const> absDef =
            getDesignInterface()->getModelReadOnly(abstractionVLNV).staticCast<AL_IPXACTModels::AbstractionDefinition const>();

        diagramResolver_->setContext(sourceComponent);

        General::InterfaceMode mode = target->getBusInterface()->getInterfaceMode();
        QStringList reservedNames = target->getOwnerComponent()->getPortNames();

        QUndoCommand* copyCommand = new QUndoCommand(parentCommand);

        QMap<QString, QString> nameTranslations;
        QList< QSharedPointer<AL_IPXACTModels::PortMap> > newPortMaps;   
        for (QSharedPointer<AL_IPXACTModels::PortMap> portMap : *sourceAbstraction->getPortMaps())
        {
            if (portMap->getPhysicalPort() && portMap->getLogicalPort())
            {
                QString logicalName = portMap->getLogicalPort()->name_;
                QString physicalName = portMap->getPhysicalPort()->name_;

                if (!nameTranslations.contains(physicalName) && sourceComponent->hasPort(physicalName))
                { 
                    QSharedPointer<AL_IPXACTModels::Port> sourcePort = sourceComponent->getPort(physicalName);

                    AL_IPXACTModels::DirectionTypes::Direction directionOverride = sourcePort->getDirection();
                    if (absDef && absDef->hasPort(logicalName, mode))
                    { 
                        directionOverride = absDef->getPortDirection(logicalName, mode, target->getBusInterface()->getSystem());
                    }

                    QSharedPointer<AL_IPXACTModels::Port> clonePort = createConnectingPhysicalPort(sourcePort, directionOverride, reservedNames);
                    nameTranslations.insert(physicalName, clonePort->name());

                    QUndoCommand* portCopyCommand = new AddPhysicalPortCommand(target->getOwnerComponent(), clonePort, copyCommand);
                    portCopyCommand->redo();
                }

                QSharedPointer<AL_IPXACTModels::PortMap> cloneMap(new AL_IPXACTModels::PortMap(*portMap));
                cloneMap->getPhysicalPort()->name_ = nameTranslations.value(physicalName);   

                QSharedPointer<AL_IPXACTModels::PartSelect> clonePart = cloneMap->getPhysicalPort()->partSelect_;
                if (clonePart)
                {
                    clonePart->setLeftRange(diagramResolver_->parseToConstant(clonePart->getLeftRange()));
                    clonePart->setRightRange(diagramResolver_->parseToConstant(clonePart->getRightRange()));
                }

                QSharedPointer<AL_IPXACTModels::Range> logicalRange = cloneMap->getLogicalPort()->range_;
                if (logicalRange)
                {
                    logicalRange->setLeft(diagramResolver_->parseToConstant(logicalRange->getLeft()));
                    logicalRange->setRight(diagramResolver_->parseToConstant(logicalRange->getRight()));
                }

                cloneMap->setLogicalTieOff(diagramResolver_->parseToConstant(portMap->getLogicalTieOff()));

                newPortMaps.append(cloneMap);
            }
        }

        QUndoCommand* portMapCreationCommand = new EndPointPortMapCommand(target, newPortMaps, copyCommand);
        portMapCreationCommand->redo();
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::createConnectingPhysicalPort()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Port> HWDesignDiagram::createConnectingPhysicalPort(QSharedPointer<AL_IPXACTModels::Port> sourcePort, 
        AL_IPXACTModels::DirectionTypes::Direction portDirection, QStringList const& reservedNames)
    {
        QSharedPointer<AL_IPXACTModels::Port> connectingPort(new AL_IPXACTModels::Port(*sourcePort));

        QString newPortName = sourcePort->name();
        QRegularExpression directionalEnd("_((i)|(in)|(o)|(out)|(inout))$");                    
        if (sourcePort->getDirection() != portDirection && directionalEnd.match(newPortName).hasMatch())
        {
            newPortName.remove(directionalEnd);
            newPortName.append('_');
            newPortName.append(AL_IPXACTModels::DirectionTypes::direction2Str(portDirection));
        }

        newPortName = generateUniqueName(newPortName, reservedNames);
        connectingPort->setName(newPortName);

        connectingPort->setDirection(portDirection);

        connectingPort->setLeftBound(diagramResolver_->parseToConstant(sourcePort->getLeftBound()));
        connectingPort->setRightBound(diagramResolver_->parseToConstant(sourcePort->getRightBound()));

        connectingPort->setDefaultValue(diagramResolver_->parseToConstant(sourcePort->getDefaultValue()));

        connectingPort->setArrayLeft(diagramResolver_->parseToConstant(sourcePort->getArrayLeft()));
        connectingPort->setArrayRight(diagramResolver_->parseToConstant(sourcePort->getArrayRight()));

        return connectingPort;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::createPortMapsManually()
    //-----------------------------------------------------------------------------
    bool HWDesignDiagram::createPortMapsManually(ConnectionEndpoint* sourcePoint, ConnectionEndpoint* targetPoint,
        QUndoCommand* parentCommand)
    {
        PortmapDialog dialog(getDesignInterface(), targetPoint->getOwnerComponent(),
            targetPoint->getBusInterface(), sourcePoint->getBusInterface(), getParent());

        int accepted = dialog.exec() == QDialog::Accepted;

        QList<QSharedPointer<AL_IPXACTModels::PortMap> > newMaps = *targetPoint->getBusInterface()->getAllPortMaps();
        sourcePoint->getBusInterface()->clearAllPortMaps();

        new EndPointPortMapCommand(targetPoint, newMaps, parentCommand);

        return accepted;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::addTopLevelInterface()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::addTopLevelInterface(GraphicsColumn* column, QPointF const& pos)
    {
        QStringList reservedNames = getTopLevelInterfaceNames();
        QString draftInterfaceName = generateUniqueName("bus", reservedNames);

        QSharedPointer<AL_IPXACTModels::BusInterface> busif(new AL_IPXACTModels::BusInterface());
        busif->setName(draftInterfaceName);

        QPointF newPosition = snapPointToGrid(pos);

        QSharedPointer<AL_IPXACTModels::InterfaceGraphicsData> dataGroup(new AL_IPXACTModels::InterfaceGraphicsData(busif->name()));
        dataGroup->setPosition(newPosition);
        getDesign()->getVendorExtensions()->append(dataGroup);

        HierarchicalBusInterfaceItem* newItem =
            new HierarchicalBusInterfaceItem(getEditedComponent(), busif, dataGroup, getDesignInterface());
        newItem->setPos(newPosition);

        // Save the positions of the other diagram interfaces.
        QMap<HierarchicalBusInterfaceItem*, QPointF> oldPositions;

        if (column->getContentType() == ColumnTypes::IO)
        {
            for (QGraphicsItem* item : column->childItems())
            {
                if (item->type() == HierarchicalBusInterfaceItem::Type)
                {
                    HierarchicalBusInterfaceItem* interface = static_cast<HierarchicalBusInterfaceItem*>(item);
                    oldPositions.insert(interface, interface->scenePos());
                }
            }
        }

        QSharedPointer<QUndoCommand> cmd(new ItemAddCommand(column, newItem, this));
        cmd->redo();

        // Determine if the other interfaces changed their position and create undo commands for them.
        if (column->getContentType() == ColumnTypes::IO)
        {
            for (QMap<HierarchicalBusInterfaceItem*, QPointF>::iterator cur = oldPositions.begin(); cur != oldPositions.end();
                ++cur)
            {
                if (cur.key()->scenePos() != cur.value())
                {
                    new ItemMoveCommand(cur.key(), cur.value(), column, this, cmd.data());
                }
            }
        }

        getEditProvider()->addCommand(cmd);
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::draftAt()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::draftAt(QPointF const& clickedPosition)
    {
        // Find the bottom-most item under the cursor.
        QList<QGraphicsItem*> itemList = items(clickedPosition);
        QGraphicsItem* clickedItem = 0;
        if (!itemList.empty())
        {
            clickedItem = itemList.back();
        }

        // If there was no item, then the new item should be added to the column under cursor.
        if (clickedItem == 0)
        {
            GraphicsColumn* column = getLayout()->findColumnAt(clickedPosition);

            if (column != 0)
            {
                // Check what kind of item should be created.
                unsigned int itemType = findColumnItemType(column);

                if (itemType == ColumnTypes::INTERFACE)
                {
                    addTopLevelInterface(column, clickedPosition);
                }
                else if (itemType != ColumnTypes::NONE)
                {
                    addDraftComponentInstance(column, clickedPosition);
                }
            }
        }
        // Otherwise check if the item is an unpackaged component in which case
        // we can add a new port (bus interface) to it.
        else if (clickedItem->type() == HWComponentItem::Type)
        {
            HWComponentItem* component = static_cast<HWComponentItem*>(clickedItem);
            addDraftComponentInterface(component, clickedPosition);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::findItemTypeForColumn()
    //-----------------------------------------------------------------------------
    unsigned int HWDesignDiagram::findColumnItemType(GraphicsColumn* column) const
    {
        unsigned int itemType = column->getColumnDesc()->getAllowedItems();

        // Check if the item type is ambiguous (interface vs. the rest of the types).
        if (itemType != ColumnTypes::INTERFACE && itemType & ColumnTypes::INTERFACE)
        {
            // Open a dialog to determine which type of item to create.
            SelectItemTypeDialog dialog(column->getColumnDesc()->getAllowedItems(), getParent());

            if (dialog.exec() == QDialog::Accepted)
            {
                itemType = dialog.getSelectedItemType();
            }
            else
            {
                itemType = ColumnTypes::NONE;
            }
        }

        return itemType;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::createDraftInnstance()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::addDraftComponentInstance(GraphicsColumn* column, QPointF const& position)
    {
        // Determine an unused name for the component instance.
        QString name = createInstanceName("instance");

        // Create a component model without a valid vlnv.
        QSharedPointer<AL_IPXACTModels::Component> comp = QSharedPointer<AL_IPXACTModels::Component>(new AL_IPXACTModels::Component());
        comp->setVlnv(VLNV());
        comp->setImplementation(getEditedComponent()->getImplementation());

        // Create the corresponding diagram component.
        QSharedPointer<AL_IPXACTModels::ComponentInstance> componentInstance(new AL_IPXACTModels::ComponentInstance());
        componentInstance->setInstanceName(name);

        HWComponentItem* diagComp = new HWComponentItem(getDesignInterface(), getLibraryInterface(), componentInstance, comp, column);
        diagComp->setDraft();
        diagComp->setPos(snapPointToGrid(position));

        QSharedPointer<HWComponentAddCommand> addCommand(new HWComponentAddCommand(this, column, diagComp));

        connect(addCommand.data(), SIGNAL(componentInstantiated(ComponentItem*)),
            this, SIGNAL(componentInstantiated(ComponentItem*)), Qt::UniqueConnection);
        connect(addCommand.data(), SIGNAL(componentInstanceRemoved(ComponentItem*)),
            this, SIGNAL(componentInstanceRemoved(ComponentItem*)), Qt::UniqueConnection);

        getEditProvider()->addCommand(addCommand);
        addCommand->redo();
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::addDraftInterface()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::addDraftComponentInterface(HWComponentItem* targetComponent, QPointF const& position)
    {
        // The component is unpackaged if it has an invalid vlnv.
        if (!targetComponent->componentModel()->getVlnv().isValid())
        {
            QMap<ActiveBusInterfaceItem*, QPointF> oldPositions;

            // Save old port positions.
            for (QGraphicsItem* item : targetComponent->childItems())
            {
                if (item->type() == ActiveBusInterfaceItem::Type)
                {
                    ActiveBusInterfaceItem* port = static_cast<ActiveBusInterfaceItem*>(item);
                    oldPositions.insert(port, port->pos());
                }
            }

            QSharedPointer<QUndoCommand> cmd(new PortAddCommand(targetComponent, snapPointToGrid(position), this));
            cmd->redo();

            // Create child undo commands for the ports with changed position.
            for (QMap<ActiveBusInterfaceItem*, QPointF>::iterator current = oldPositions.begin();
                current != oldPositions.end(); ++current)
            {
                if (current.key()->pos() != current.value())
                {
                    new PortMoveCommand(current.key(), current.value(), this, cmd.data());
                }
            }

            // Add the command to the edit stack.
            getEditProvider()->addCommand(cmd);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::replace()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::replace(ComponentItem* destComp, ComponentItem* sourceComp)
    {
        HWComponentItem* destHWComponent = qgraphicsitem_cast<HWComponentItem*>(destComp);
        HWComponentItem* sourceHWComponent = qgraphicsitem_cast<HWComponentItem*>(sourceComp);

        if (destHWComponent && sourceHWComponent)
        {
            QSharedPointer<ReplaceComponentCommand> cmd(
                new ReplaceComponentCommand(destHWComponent, sourceHWComponent, this));

            connect(cmd.data(), SIGNAL(componentInstantiated(ComponentItem*)),
                this, SIGNAL(componentInstantiated(ComponentItem*)), Qt::UniqueConnection);
            connect(cmd.data(), SIGNAL(componentInstanceRemoved(ComponentItem*)),
                this, SIGNAL(componentInstanceRemoved(ComponentItem*)), Qt::UniqueConnection);

            getEditProvider()->addCommand(cmd);
            cmd->redo();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::createComponentItem()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::createComponentItem(QSharedPointer<AL_IPXACTModels::ComponentInstance> instance, QSharedPointer<AL_IPXACTModels::Design> design)
    {
        QSharedPointer<AL_IPXACTModels::Component> component;

        AL_KactusAPI::LibraryInterface* libraryInterface = getInterface(*instance->getComponentRef().data());

        if (!instance->isDraft())
        {
            component = libraryInterface->getModel(*instance->getComponentRef()).dynamicCast<AL_IPXACTModels::Component>();

            if (!component && instance->getComponentRef()->isValid())
            {
    //            emit errorMessage(tr("Component %1 instantiated within design %2 was not found in the library").arg(
    //                instance->getComponentRef()->getName(), design->getVlnv().getName()));
            }           
        }

        if(!component)
        {
            // Create an unpackaged component so that we can still visualize the component instance.
            component = QSharedPointer<AL_IPXACTModels::Component>(new AL_IPXACTModels::Component(*instance->getComponentRef()));
            component->setImplementation(AL_IPXACTModels::KactusAttribute::HW);
        }
    
        HWComponentItem* item = new HWComponentItem(getDesignInterface(), getLibraryInterface(), instance, component);

        // Check if the position is not found.
        // Migrate from the old layout to the column based layout.
        QPointF instancePosition = instance->getPosition();
        if (instancePosition.isNull())
        {
            getLayout()->addItem(item);
        }
        else
        {
            GraphicsColumn* column = getLayout()->findColumnAt(instancePosition);
            if (column != 0 && column->isItemAllowed(item))
            {
                column->addItem(item, true);
            }
            else
            {
                getLayout()->addItem(item);
            }
        }

        onComponentInstanceAdded(item);
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::createComponentItem()
    //-----------------------------------------------------------------------------
    HWComponentItem* HWDesignDiagram::createComponentItem(QSharedPointer<AL_IPXACTModels::Component> comp, QString const& instanceName,
        QPointF position, QUndoCommand* parentCommand)
    {
        GraphicsColumn* column = getLayout()->findColumnAt(snapPointToGrid(position));
    
        if (column != 0)
        {
            if (!referenceFinderContainsComponent(comp))
            {
                QSharedPointer<AL_KactusAPI::ComponentParameterFinder> componentFinder(new AL_KactusAPI::ComponentParameterFinder(comp));
                designAndInstancesParameterFinder_->addFinder(componentFinder);
            }

            // Create the diagram component.                            
            QSharedPointer<AL_IPXACTModels::ComponentInstance> componentInstance(new AL_IPXACTModels::ComponentInstance());
            componentInstance->setComponentRef(QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference>(
                new AL_IPXACTModels::ConfigurableVLNVReference(comp->getVlnv())));

            componentInstance->setInstanceName(instanceName);

            HWComponentItem* newItem = new HWComponentItem(getDesignInterface(), getLibraryInterface(), componentInstance, comp);
            newItem->setPos(snapPointToGrid(position));

            HWComponentAddCommand* addCommand(new HWComponentAddCommand(this, column, newItem, parentCommand));

            connect(addCommand, SIGNAL(componentInstantiated(ComponentItem*)),
                this, SIGNAL(componentInstantiated(ComponentItem*)), Qt::UniqueConnection);
            connect(addCommand, SIGNAL(componentInstanceRemoved(ComponentItem*)),
                this, SIGNAL(componentInstanceRemoved(ComponentItem*)), Qt::UniqueConnection);

            addCommand->redo();

            return newItem;
        }

        return 0;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::referenceFinderContainsComponent()
    //-----------------------------------------------------------------------------
    bool HWDesignDiagram::referenceFinderContainsComponent(QSharedPointer<AL_IPXACTModels::Component> component)
    {
        for (QSharedPointer<AL_IPXACTModels::ComponentInstance> instance : *getDesign()->getComponentInstances())
        {
            if (instance->getComponentRef())
            {
                AL_KactusAPI::LibraryInterface* libraryInterface = getInterface(*instance->getComponentRef().data());

                QSharedPointer<AL_IPXACTModels::Document> componentDocument =
                    libraryInterface->getModel(*instance->getComponentRef().data());
                if (componentDocument)
                {
                    QSharedPointer<AL_IPXACTModels::Component> instancedComponent = componentDocument.dynamicCast<AL_IPXACTModels::Component>();
                    if (instancedComponent && instancedComponent->getVlnv() == component->getVlnv())
                    {
                        return true;
                    }
                }
            }
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::createInterconnection()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::createInterconnection(QSharedPointer<AL_IPXACTModels::Interconnection> interconnection,
        QSharedPointer<AL_IPXACTModels::Design> design)
    {
        if (!interconnection->getHierInterfaces()->isEmpty())
        {
            createHierarchicalConnection(interconnection, design);
        }
    
        if (!interconnection->getActiveInterfaces()->isEmpty())
        {
            createInterconnectionBetweenComponents(interconnection, design);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::createInterconnectionBetweenComponents()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::createInterconnectionBetweenComponents(QSharedPointer<AL_IPXACTModels::Interconnection> interconnection,
        QSharedPointer<AL_IPXACTModels::Design> design)
    {
        QSharedPointer<AL_IPXACTModels::ActiveInterface> startInterface = interconnection->getStartInterface();
        QString startComponentRef = startInterface->getComponentReference();
        HWComponentItem* startComponent = getComponentItem(startComponentRef);
        if (!startComponent)
        {
    //        emit errorMessage(tr("Component %1 was not found in the design").arg(startComponentRef));
            return;
        }

        QSharedPointer<AL_IPXACTModels::ActiveInterface> endInterface = interconnection->getActiveInterfaces()->first();
        QString endComponentRef = endInterface->getComponentReference();
        HWComponentItem* endComponent = getComponentItem(endComponentRef);
        if (!endComponent)
        {
    //        emit errorMessage(tr("Component %1 was not found in the design").arg(endComponentRef));
            return;
        }

        // Find the referenced ports.
        ConnectionEndpoint* startPort = findOrCreateMissingInterface(startComponent, 
            startInterface->getComponentReference(), startInterface->getBusReference(), design);
        ConnectionEndpoint* endPort = findOrCreateMissingInterface(endComponent, 
            endComponentRef, endInterface->getBusReference(), design);

        QSharedPointer<AL_IPXACTModels::ConnectionRoute> route = findOrCreateRouteForInterconnection(interconnection->name());

        if ((startPort != nullptr) && (endPort != nullptr) && (route != nullptr)) {
            if (route->isOffpage())
            {
                startPort = startPort->getOffPageConnector();
                endPort = endPort->getOffPageConnector();
            }

            HWConnection* connectionItem = new HWConnection(startPort, endPort, interconnection, route, this);
            addItem(connectionItem);

            startPort->onConnect(endPort);
            endPort->onConnect(startPort);

            connectionItem->validate();

            startPort->addConnection(connectionItem);
            endPort->addConnection(connectionItem);

            if (route->isOffpage())
            {
                connectionItem->hide();
            }

            connectionItem->updatePosition();

            connect(connectionItem, SIGNAL(errorMessage(QString const&)), this, SIGNAL(errorMessage(QString const&)));
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::findOrCreateRouteForInterconnection()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::ConnectionRoute> HWDesignDiagram::findOrCreateRouteForInterconnection(QString const& interconnectionName)
    {
        for (QSharedPointer<AL_IPXACTModels::ConnectionRoute> knownRoute : getDesign()->getRoutes())
        {
            if (knownRoute->name() == interconnectionName)
            {
                return knownRoute;
            }
        }

        QSharedPointer<AL_IPXACTModels::ConnectionRoute> route(new AL_IPXACTModels::ConnectionRoute(interconnectionName));
        getDesign()->addRoute(route);
        return route;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::findOrCreateMissingInterface()
    //-----------------------------------------------------------------------------
    ConnectionEndpoint* HWDesignDiagram::findOrCreateMissingInterface(HWComponentItem* componentItem, 
        QString const& componentRef, QString const& busRef, QSharedPointer<AL_IPXACTModels::Design> design)
    {
        ConnectionEndpoint* interfaceItem = componentItem->getBusPort(busRef);

        if (!interfaceItem)
        {
    //        emit errorMessage(tr("Bus interface %1 was not found in the component %2").arg(busRef, componentRef));
    //        interfaceItem = createMissingBusInterface(busRef, componentItem, design);
        }	

        return interfaceItem;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::createMissingBusInterface()
    //-----------------------------------------------------------------------------
    ActiveBusInterfaceItem* HWDesignDiagram::createMissingBusInterface(QString const& interfaceName,
        HWComponentItem* containingComponent, QSharedPointer<AL_IPXACTModels::Design> design)
    {
        QSharedPointer<AL_IPXACTModels::BusInterface> busIf(new AL_IPXACTModels::BusInterface());
        busIf->setName(interfaceName);

        ActiveBusInterfaceItem* missingInterface =
            new ActiveBusInterfaceItem(busIf, getDesignInterface(), containingComponent);
        missingInterface->setTemporary(true);
        containingComponent->addPort(missingInterface);

        for (QSharedPointer<AL_IPXACTModels::ComponentInstance> instance : *design->getComponentInstances())
        {
            if (instance->getInstanceName() == containingComponent->name())
            {
                missingInterface->setPos(instance->getBusInterfacePositions().value(interfaceName));
                containingComponent->onMovePort(missingInterface);
                return missingInterface;
            }
        }

        return missingInterface;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::createHierarchicalConnection()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::createHierarchicalConnection(QSharedPointer<AL_IPXACTModels::Interconnection> connection,
        QSharedPointer<AL_IPXACTModels::Design> design)
    {
        QSharedPointer<AL_IPXACTModels::ActiveInterface> startInterface = connection->getStartInterface();

        QString startComponentRef = startInterface->getComponentReference();
        HWComponentItem* startComponent = getComponentItem(startComponentRef);
        if (!startComponent)
        {
    //        emit errorMessage(tr("Component %1 was not found in the design").arg(startComponentRef));
            return;
        }

        QSharedPointer<AL_IPXACTModels::HierInterface> hierInterface = connection->getHierInterfaces()->first();
        ConnectionEndpoint* hierarchicalInterface = findOrCreateHierarchicalInterface(hierInterface->getBusReference());
        Q_ASSERT(hierarchicalInterface != 0);

        // Check if the interface item is already assigned to a column.
        GraphicsColumn* column = getLayout()->findColumnAt(hierarchicalInterface->scenePos());
        if (column != 0)
        {
            column->addItem(hierarchicalInterface);
        }
        else
        {
            getLayout()->addItem(hierarchicalInterface);
        }

        // Find the component where the hierarchical connection is connected.
        HWComponentItem *comp = getComponentItem(startInterface->getComponentReference());
        if (!comp)
        {
    //        emit errorMessage(tr("Component %1 was not found in the top-design").arg(
    //            startInterface->getComponentReference()));
            return;
        }

        // Find the port of the component.
        ConnectionEndpoint* componentPort = findOrCreateMissingInterface(comp, startInterface->getComponentReference(), startInterface->getBusReference(), design);
        //Q_ASSERT(componentPort != nullptr);
        QSharedPointer<AL_IPXACTModels::ConnectionRoute> route = findOrCreateRouteForInterconnection(connection->name());
        //Q_ASSERT(route != nullptr);
        if ((componentPort != nullptr) && (route != nullptr)) {

            if (route->isOffpage())
            {
                componentPort = componentPort->getOffPageConnector();
                hierarchicalInterface = hierarchicalInterface->getOffPageConnector();
            }

            HWConnection* connectionItem = new HWConnection(componentPort, hierarchicalInterface, connection, route, this);
            if (route->isOffpage())
            {
                connectionItem->hide();
            }

            componentPort->onConnect(hierarchicalInterface);
            hierarchicalInterface->onConnect(componentPort);

            connectionItem->validate();
            componentPort->addConnection(connectionItem);

            hierarchicalInterface->addConnection(connectionItem);

            connect(connectionItem, SIGNAL(errorMessage(QString const&)), this, SIGNAL(errorMessage(QString const&)));
            addItem(connectionItem);
            connectionItem->updatePosition();
        }
        
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::findOrCreateHierarchicalInterface()
    //-----------------------------------------------------------------------------
    ConnectionEndpoint* HWDesignDiagram::findOrCreateHierarchicalInterface(QString const& busRef)
    {
        QSharedPointer<AL_IPXACTModels::BusInterface> busIf = getEditedComponent()->getBusInterface(busRef);

        // if the bus interface was not found
        if (busIf != 0)
        {
            // Find the corresponding diagram interface.
            for (QGraphicsItem* item : items())
            {
                if (item->type() == HierarchicalBusInterfaceItem::Type &&
                    qgraphicsitem_cast<HierarchicalBusInterfaceItem*>(item)->getBusInterface() == busIf)
                {
                    return qgraphicsitem_cast<HierarchicalBusInterfaceItem*>(item);
                }
            }
        }
        else
        {			
    //        emit errorMessage(tr("Bus interface %1 was not found in the top-component").arg(busRef));

            // Create a dummy interface which is marked as invalid.
            busIf = QSharedPointer<AL_IPXACTModels::BusInterface>(new AL_IPXACTModels::BusInterface());
            busIf->setName(busRef);

            QSharedPointer<AL_IPXACTModels::InterfaceGraphicsData> dataGroup(new AL_IPXACTModels::InterfaceGraphicsData(busIf->name()));
            getDesign()->getVendorExtensions()->append(dataGroup);

            ConnectionEndpoint* hierarchicalInterface =
                new HierarchicalBusInterfaceItem(getEditedComponent(), busIf, dataGroup, 0);
            hierarchicalInterface->setTemporary(true);
            hierarchicalInterface->updateInterface();

            return hierarchicalInterface;
        }

        return 0;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::createHierachicalAdHocPorts()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::createHierachicalAdHocPorts(QSharedPointer<AL_IPXACTModels::Design> design)
    {
        QSharedPointer<AL_IPXACTModels::VendorExtension> adHocPortPositions = design->getAdHocPortPositions();
        QSharedPointer<AL_IPXACTModels::Kactus2Group> adhocGroup = adHocPortPositions.dynamicCast<AL_IPXACTModels::Kactus2Group>();

        QStringList visiblePortNames;

        if (adhocGroup.isNull())
	    {
		    adhocGroup = QSharedPointer<AL_IPXACTModels::Kactus2Group>(new AL_IPXACTModels::Kactus2Group("kactus2:adHocVisibilities"));
		    design->getVendorExtensions()->append(adhocGroup);
	    }

        for (QSharedPointer<AL_IPXACTModels::VendorExtension> positionExtension : adhocGroup->getByType("kactus2:adHocVisible"))
        {
            QSharedPointer<AL_IPXACTModels::Kactus2Placeholder> adHocExtension = positionExtension.dynamicCast<AL_IPXACTModels::Kactus2Placeholder>();
            QString portName = adHocExtension->getAttributeValue("portName");

            QSharedPointer<AL_IPXACTModels::Port> adHocPort = getEditedComponent()->getPort(portName);

            HierarchicalPortItem* adHocIf;

            if (adHocPort)
            {
                adHocIf = new HierarchicalPortItem(getEditedComponent(), adHocPort, adHocExtension, 0);
                visiblePortNames.append(portName);
            }
            else
            {
                adHocIf = createMissingHierarchicalAdHocPort(portName, adHocExtension, 0);
            }

            // Add the ad-hoc interface to the first column where it is allowed to be placed.
            GraphicsColumn* column = getLayout()->findColumnAt(adHocIf->scenePos());
            if (column != 0 && column->isItemAllowed(adHocIf))
            {
                column->addItem(adHocIf, true);
            }
            else
            {
                getLayout()->addItem(adHocIf);
            }
        }

        for (QSharedPointer<AL_IPXACTModels::Port> adhocPort : *getEditedComponent()->getPorts())
        {
            if (adhocPort->isAdHocVisible() && !visiblePortNames.contains(adhocPort->name()))
            {
                QSharedPointer<AL_IPXACTModels::Kactus2Placeholder> positionPlaceHolder(new AL_IPXACTModels::Kactus2Placeholder("kactus2:adHocVisible"));
                positionPlaceHolder->setAttribute("portName", adhocPort->name());

                adhocGroup->addToGroup(positionPlaceHolder);

                HierarchicalPortItem* adhocInterface
                    (new HierarchicalPortItem(getEditedComponent(), adhocPort, positionPlaceHolder, 0));

                getLayout()->addItem(adhocInterface);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::createMissingHierarchicalAdHocPort()
    //-----------------------------------------------------------------------------
    HierarchicalPortItem* HWDesignDiagram::createMissingHierarchicalAdHocPort(QString const& portName,
        QSharedPointer<AL_IPXACTModels::Kactus2Placeholder> adHocExtension, QGraphicsItem* parentItem)
    {
        QSharedPointer<AL_IPXACTModels::Port> missingPort (new AL_IPXACTModels::Port(portName));

        HierarchicalPortItem* missingInterface =
            new HierarchicalPortItem(getEditedComponent(), missingPort, adHocExtension, parentItem);

        return missingInterface;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::createAdHocConnection()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::createAdHocConnection(QSharedPointer<AL_IPXACTModels::AdHocConnection> adHocConnection)
    {
        if (!adHocConnection->getTiedValue().isEmpty())
        {
            createAdHocTieOffConnection(adHocConnection);
            return;
        }

        // Convert one-to-many internal connections to one-to-one connections.
        if (adHocConnection->getExternalPortReferences()->isEmpty() &&
            !adHocConnection->getInternalPortReferences()->isEmpty())
        {
            QSharedPointer<AL_IPXACTModels::PortReference> primaryPort = adHocConnection->getInternalPortReferences()->at(0);


            HWConnectionEndpoint* primaryPortItem = findAdhocPort(primaryPort);        

            if (primaryPortItem == nullptr)
            {
                return;
            }

            if (adHocConnection->isOffPage())
            {
                primaryPortItem = static_cast<HWConnectionEndpoint*>(primaryPortItem->getOffPageConnector());
            }

            for (int i = 1; i < adHocConnection->getInternalPortReferences()->size(); ++i)
            {
                QSharedPointer<AL_IPXACTModels::PortReference> secondaryPort = adHocConnection->getInternalPortReferences()->at(i);
                createConnectionForAdHocPorts(adHocConnection, secondaryPort, primaryPortItem);
            }    
        }

        const int EXTERNAL_PORT_COUNT = adHocConnection->getExternalPortReferences()->count();
        for (int i = 0; i < EXTERNAL_PORT_COUNT; i++)
        {
            QSharedPointer<AL_IPXACTModels::PortReference> externalPort = adHocConnection->getExternalPortReferences()->at(i);

            if (!getEditedComponent()->hasPort(externalPort->getPortRef()))
            {
    //            emit errorMessage(tr("Port %1 was not found in the top-level component").arg(
    //                externalPort->getPortRef()));
                continue;
            }

            setPortAdHocVisible(externalPort->getPortRef(), true);
            ConnectionEndpoint* topPortItem = getDiagramAdHocPort(externalPort->getPortRef());

            for (int j = i + 1; j < EXTERNAL_PORT_COUNT; j++)
            {
                QSharedPointer<AL_IPXACTModels::PortReference> connectedExternalPort = 
                    adHocConnection->getExternalPortReferences()->at(j);
                createConnectionForAdHocPorts(adHocConnection, connectedExternalPort, topPortItem);
            }

            for (QSharedPointer<AL_IPXACTModels::PortReference> internalPort : *adHocConnection->getInternalPortReferences())
            {
                createConnectionForAdHocPorts(adHocConnection, internalPort, topPortItem);
            }

        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::findAdhocPort()
    //-----------------------------------------------------------------------------
    ActivePortItem* HWDesignDiagram::findAdhocPort(QSharedPointer<AL_IPXACTModels::PortReference> primaryPort)
    {
        ActivePortItem* portItem(0);

        HWComponentItem* componentItem = getComponentItem(primaryPort->getComponentRef());
        if (componentItem == 0)
        {
    //        emit errorMessage(tr("Component %1 was not found in the design").arg(primaryPort->getComponentRef()));
        }
        else
        {
            portItem = componentItem->getAdHocPort(primaryPort->getPortRef());
        
            if (portItem == 0)
            {
                QSharedPointer<AL_IPXACTModels::Port> physicalPort = componentItem->componentModel()->getPort(primaryPort->getPortRef());
                if (!physicalPort)
                {
    //                emit errorMessage(tr("Port %1 was not found in the component %2").arg(primaryPort->getPortRef(),
    //                    primaryPort->getComponentRef()));
                }
                else
                {
                    portItem = new ActivePortItem(physicalPort, componentItem);
                    componentItem->addPort(portItem);
                    componentItem->setPortAdHocVisible(primaryPort->getPortRef(), true);
                }
            }
        }    

        return portItem;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::createAdHocTieOffConnection()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::createAdHocTieOffConnection(QSharedPointer<AL_IPXACTModels::AdHocConnection> connection)
    {
        for (QSharedPointer<AL_IPXACTModels::PortReference> internalPort : *connection->getInternalPortReferences())
        {
            HWComponentItem* comp1 = getComponentItem(internalPort->getComponentRef());

            if (!comp1)
            {
                continue;
            }

            AdHocItem* componentPort = comp1->getAdHocPort(internalPort->getPortRef());

            if (!componentPort)
            {
                componentPort = comp1->createAdhocItem(internalPort->getPortRef());
            }

            QSharedPointer<AL_IPXACTModels::Component> referencedComponent = componentPort->getOwnerComponent();
            diagramResolver_->setContext(referencedComponent);

            diagramResolver_->resolveAdhocTieOff(connection->getTiedValue(), componentPort);
        }

        for (QSharedPointer<AL_IPXACTModels::PortReference> externalPort : *connection->getExternalPortReferences())
        {
            HWConnectionEndpoint* topAdHocPort = getDiagramAdHocPort(externalPort->getPortRef());

            AdHocItem* topPort;
            if (topAdHocPort)
            {
                topPort = dynamic_cast<AdHocItem*>(topAdHocPort);
            }
            else
            {
                topPort = createAdhocItem(externalPort->getPortRef());
            }

            QSharedPointer<AL_IPXACTModels::Component> referencedComponent = topPort->getOwnerComponent();
            diagramResolver_->setContext(referencedComponent);

            diagramResolver_->resolveAdhocTieOff(connection->getTiedValue(), topPort);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::createConnectionForAdHocPorts()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::createConnectionForAdHocPorts(QSharedPointer<AL_IPXACTModels::AdHocConnection> adHocConnection, 
        QSharedPointer<AL_IPXACTModels::PortReference> secondaryPort, 
        ConnectionEndpoint* primaryPortItem)
    { 
        HWConnectionEndpoint* secondaryPortItem(0);

        if (secondaryPort->getComponentRef().isEmpty())
        {
            secondaryPortItem = getDiagramAdHocPort(secondaryPort->getPortRef());
        }
        else
        {
            secondaryPortItem = findAdhocPort(secondaryPort); 
        }

        if (secondaryPortItem == 0)
        {
            return;
        }

        QSharedPointer<AL_IPXACTModels::ConnectionRoute> route = findOrCreateRouteForInterconnection(adHocConnection->name());

        if (route->isOffpage())
        {
            secondaryPortItem = static_cast<HWConnectionEndpoint*>(secondaryPortItem->getOffPageConnector());

            primaryPortItem = primaryPortItem->getOffPageConnector();
        }

        // Create the ad-hoc connection graphics item.
        AdHocConnectionItem* connection =
            new AdHocConnectionItem(primaryPortItem, secondaryPortItem, adHocConnection, route, this);

        connection->setRoute(adHocConnection->getRoute());

        if (route->isOffpage())
        {
            connection->hide();
        }

#ifndef __AL_AWM_MODIFY__
        connect(connection, SIGNAL(errorMessage(QString const&)), this, SIGNAL(errorMessage(QString const&)));
#endif

        addItem(connection);
        connection->updatePosition();
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::copyInterfaces()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::copyInterfaces(QList<QGraphicsItem*> const& items, BusInterfaceCollectionCopyData &collection)
    {
        // Create instance copies.
        for (QGraphicsItem* item : items)
        {
            if (item->type() == HierarchicalBusInterfaceItem::Type || item->type() == ActiveBusInterfaceItem::Type)
            {
                HierarchicalBusInterfaceItem* busPort = static_cast<HierarchicalBusInterfaceItem*>(item);

                collection.instances.append(BusInterfaceCopyData());
                BusInterfaceCopyData& instance = collection.instances.back();

                instance.srcComponent = busPort->getOwnerComponent();
                instance.busInterface = busPort->getBusInterface();
                instance.containingItem = busPort->encompassingComp();
                instance.position = busPort->pos();
                instance.topLevelIf = item->type() == HierarchicalBusInterfaceItem::Type;
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::copyInstances()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::copyInstances(QList<QGraphicsItem*> const& items, ComponentCollectionCopyData &collection)
    {
        // Create instance copies.
        for (QGraphicsItem* item : items)
        {
            if (item->type() == HWComponentItem::Type)
            {
                HWComponentItem* comp = static_cast<HWComponentItem*>(item);

                collection.instances.append(ComponentInstanceCopyData());
                ComponentInstanceCopyData& instance = collection.instances.back();

                instance.component = comp->componentModel(); 
                instance.instance = comp->getComponentInstance();
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::pasteInterfaces()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::pasteInterfaces(BusInterfaceCollectionCopyData const& collection,
        HWComponentItem* component, QUndoCommand* cmd)
    {
        QStringList reservedNames = component->componentModel()->getBusInterfaceNames();

        for (BusInterfaceCopyData const& instance : collection.instances)
        {        
            QString uniqueBusName = generateUniqueName(instance.busInterface->name(), reservedNames);        	      
            reservedNames.append(uniqueBusName);

            QSharedPointer<AL_IPXACTModels::BusInterface> interfaceCopy;
            if (!component->isDraft())
            {
                interfaceCopy = QSharedPointer<AL_IPXACTModels::BusInterface>(new AL_IPXACTModels::BusInterface(*instance.busInterface));            
            }
            else
            {
                interfaceCopy = QSharedPointer<AL_IPXACTModels::BusInterface>(new AL_IPXACTModels::BusInterface());
                interfaceCopy->setInterfaceMode(instance.busInterface->getInterfaceMode());
            }

            interfaceCopy->setName(uniqueBusName);

            ActiveBusInterfaceItem* interfaceItem =
                new ActiveBusInterfaceItem(interfaceCopy, getDesignInterface(), component);
            interfaceItem->setPos(snapPointToGrid(component->mapFromScene(contextMenuPosition())));
        
            // Lock the interface type for non-draft interfaces.
            interfaceItem->setTemporary(true);
            interfaceItem->setTypeLocked(interfaceCopy->getInterfaceMode() != General::INTERFACE_MODE_COUNT);

            QMap<QString, QPointF> oldLocations = component->getBusInterfacePositions();

            PortPasteCommand* pasteCmd = new PortPasteCommand(component, interfaceItem, this, cmd);

            if (!component->isDraft())
            {
                copyPortMapsAndPhysicalPorts(instance.srcComponent, instance.busInterface, instance.containingItem,
                    interfaceItem, pasteCmd);
            }
        
            pasteCmd->redo();

            QMap<QString, QPointF>::iterator current = oldLocations.begin();
            while (current != oldLocations.end())
            {
                if (component->getBusPort(current.key())->pos() != current.value())
                {
                    new PortMoveCommand(component->getBusPort(current.key()), current.value(), this, pasteCmd);
                }
                ++current;
            }  
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::pasteTopLevelInterfaces()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::pasteTopLevelInterfaces(BusInterfaceCollectionCopyData const& collection,
        GraphicsColumn* column, QUndoCommand* cmd, bool useCursorPos)
    {
        QStringList existingNames = getTopLevelInterfaceNames();

        for (BusInterfaceCopyData const& instance : collection.instances)
        {
            GraphicsColumn* targetColumn = column;
            if (!targetColumn->getContentType() == ColumnTypes::IO)
            {
                targetColumn = 0;

                for (GraphicsColumn* otherColumn : getLayout()->getColumns())
                {
                    if (otherColumn->getContentType() == ColumnTypes::IO)
                    {
                        targetColumn = otherColumn;
                        break;
                    }
                }
            }
        
            if (targetColumn != 0)
            {           
                // Bus interface must have a unique name within the component.
                QString uniqueBusName = generateUniqueName(instance.busInterface->name(), existingNames);
                existingNames.append(uniqueBusName);

                QSharedPointer<AL_IPXACTModels::BusInterface> copyBusIf(new AL_IPXACTModels::BusInterface(*instance.busInterface));
                copyBusIf->setName(uniqueBusName);

                QSharedPointer<AL_IPXACTModels::InterfaceGraphicsData> dataGroup(new AL_IPXACTModels::InterfaceGraphicsData(copyBusIf->name()));

                HierarchicalBusInterfaceItem* pastedItem = new HierarchicalBusInterfaceItem(
                    getEditedComponent(), copyBusIf, dataGroup, getDesignInterface(), targetColumn);

                BusInterfacePasteCommand* pasteCmd = new BusInterfacePasteCommand(getEditedComponent(), pastedItem,
                    targetColumn, this, cmd);    

                copyPortMapsAndPhysicalPorts(instance.srcComponent, instance.busInterface, instance.containingItem,
                    pastedItem, pasteCmd);

                if (useCursorPos)
                {
                    pastedItem->setPos(findCursorPositionMappedToScene());
                }
                else
                {
                    pastedItem->setPos(instance.position);
                }

                // Store the positions of other interfaces.
                QMap<HierarchicalBusInterfaceItem*, QPointF> oldPositions;
                for (QGraphicsItem* item : targetColumn->childItems())
                {
                    if (item->type() == HierarchicalBusInterfaceItem::Type)
                    {
                        HierarchicalBusInterfaceItem* interface = static_cast<HierarchicalBusInterfaceItem*>(item);
                        oldPositions.insert(interface, interface->scenePos());
                    }
                }

                // Paste interface to component.
                pasteCmd->redo();

                // Determine if the other interfaces changed their position and create undo commands for them.
                QMap<HierarchicalBusInterfaceItem*, QPointF>::iterator cur = oldPositions.begin();

                while (cur != oldPositions.end())
                {
                    if (cur.key()->scenePos() != cur.value())
                    {
                        new ItemMoveCommand(cur.key(), cur.value(), targetColumn, this, pasteCmd);
                    }
                    ++cur;
                }  
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::createComponentPasteCommand()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::createComponentPasteCommand(ComponentCollectionCopyData const& collection, GraphicsColumn* column,
        QUndoCommand* parentCommand, bool useCursorPos)
    {
        for (ComponentInstanceCopyData const& instance : collection.instances)
        {
            QPointF position;
            if (useCursorPos)
            {
                position = findCursorPositionMappedToScene();
            }
            else
            {
                position = instance.instance->getPosition();
            }

            new ComponentInstancePasteCommand(instance.component, instance.instance, position, column, this,
                parentCommand);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::createAdhocItem()
    //-----------------------------------------------------------------------------
    AdHocItem* HWDesignDiagram::createAdhocItem(QString const& portName)
    {
        QSharedPointer<AL_IPXACTModels::VendorExtension> adhocExtension = getDesign()->getAdHocPortPositions();
        QSharedPointer<AL_IPXACTModels::Kactus2Group> adhocGroup = adhocExtension.dynamicCast<AL_IPXACTModels::Kactus2Group>();

        if (!adhocGroup)
        {
            adhocGroup = QSharedPointer<AL_IPXACTModels::Kactus2Group>(new AL_IPXACTModels::Kactus2Group("kactus2:adHocVisibilities"));
            getDesign()->getVendorExtensions()->append(adhocGroup);
        }

        QSharedPointer<AL_IPXACTModels::Kactus2Placeholder> adhocData(new AL_IPXACTModels::Kactus2Placeholder("kactus2:adHocVisible"));
        adhocGroup->addToGroup(adhocData);

        HierarchicalPortItem* adHocIf;

        QSharedPointer<AL_IPXACTModels::Port> adhocPort = getEditedComponent()->getPort(portName);
        if (adhocPort)
        {
            adHocIf = new HierarchicalPortItem(getEditedComponent(), adhocPort, adhocData, 0);
        }
        else
        {
            adHocIf = createMissingHierarchicalAdHocPort(portName, adhocData, 0);
        }

        return adHocIf;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::showAdhocPort()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::showAdhocPort(AdHocItem* portItem)
    {
        HierarchicalPortItem* interfaceItem = dynamic_cast<HierarchicalPortItem*>(portItem);
        if (interfaceItem)
        {
            QPointF interfacePosition = interfaceItem->scenePos();

            GraphicsColumn* targetColumn = getLayout()->findColumnAt(interfacePosition);

            if (targetColumn->isItemAllowed(interfaceItem))
            {
                targetColumn->addItem(interfaceItem);
            }
            else
            {
                getLayout()->addItem(interfaceItem);
            }
        }

        QSharedPointer<AL_IPXACTModels::VendorExtension> adhocExtension = getDesign()->getAdHocPortPositions();
        QSharedPointer<AL_IPXACTModels::Kactus2Group> adhocGroup = adhocExtension.dynamicCast<AL_IPXACTModels::Kactus2Group>();
        if (!adhocGroup)
        {
            adhocGroup = QSharedPointer<AL_IPXACTModels::Kactus2Group>(new AL_IPXACTModels::Kactus2Group("kactus2:adHocVisibilities"));
            getDesign()->getVendorExtensions()->append(adhocGroup);
        }

        for (QSharedPointer<AL_IPXACTModels::VendorExtension> extension : adhocGroup->getByType("kactus2:adHocVisible"))
        {
            QSharedPointer<AL_IPXACTModels::Kactus2Placeholder> portExtension = extension.dynamicCast<AL_IPXACTModels::Kactus2Placeholder>();
            if (portExtension->getAttributeValue("portName") == portItem->name())
            {
                return;
            }
        }

        QSharedPointer<AL_IPXACTModels::Kactus2Placeholder> newPortExtension = interfaceItem->getDataGroup();
        if (newPortExtension.isNull())
        {
            newPortExtension = QSharedPointer<AL_IPXACTModels::Kactus2Placeholder>(new AL_IPXACTModels::Kactus2Placeholder("kactus2:adHocVisible"));
            newPortExtension->setAttribute("portName", portItem->name());
            newPortExtension->setAttribute("x", QString::number(portItem->scenePos().x()));
            newPortExtension->setAttribute("y", QString::number(portItem->scenePos().y()));

            interfaceItem->setDataGroup(newPortExtension);
        }

        adhocGroup->addToGroup(newPortExtension);
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::hideAdhocPort()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::hideAdhocPort(AdHocItem* portItem)
    {
        QSharedPointer<AL_IPXACTModels::VendorExtension> adhocExtension = getDesign()->getAdHocPortPositions();
        QSharedPointer<AL_IPXACTModels::Kactus2Group> adhocGroup = adhocExtension.dynamicCast<AL_IPXACTModels::Kactus2Group>();

        HierarchicalPortItem* interfaceItem = dynamic_cast<HierarchicalPortItem*>(portItem);
        if (adhocGroup && interfaceItem && interfaceItem->parentItem())
        {
            static_cast<GraphicsColumn*>(interfaceItem->parentItem())->removeItem(interfaceItem);

            for (QSharedPointer<AL_IPXACTModels::VendorExtension> extension : adhocGroup->getByType("kactus2:adHocVisible"))
            {
                QSharedPointer<AL_IPXACTModels::Kactus2Placeholder> portExtension = extension.dynamicCast<AL_IPXACTModels::Kactus2Placeholder>();
                if (portExtension->getAttributeValue("portName") == interfaceItem->name())
                {
                    adhocGroup->removeFromGroup(portExtension);
                }
            }

            if (adhocGroup->getByType("kactus2:adHocVisible").isEmpty())
            {
                getDesign()->getVendorExtensions()->removeAll(adhocExtension);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::createUniqueName()
    //-----------------------------------------------------------------------------
    QString HWDesignDiagram::generateUniqueName(QString const& name, QStringList const& reservedNames) const
    {
        QString uniqueName = name;
        QRegularExpression trailingCount("_\\d+$");

        int count = 0;

        while (reservedNames.contains(uniqueName))
        {
            uniqueName.remove(trailingCount);
            count++;        
            uniqueName.append("_");
            uniqueName.append(QString::number(count));
        }    

        return uniqueName;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::getTopLevelInterfaceNames()
    //-----------------------------------------------------------------------------
    QStringList HWDesignDiagram::getTopLevelInterfaceNames() const
    {
        QStringList existingNames;
        for (QGraphicsItem* item : items())
        {
            if (item->type() == HierarchicalBusInterfaceItem::Type)
            {
                HierarchicalBusInterfaceItem* interface = static_cast<HierarchicalBusInterfaceItem*>(item);
                existingNames.append(interface->name());
            }
        }

        return existingNames;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::createAutoConnector()
    //-----------------------------------------------------------------------------
    ComponentItemAutoConnector* HWDesignDiagram::createAutoConnector(ComponentItem* firstItem) const
    {
        QString firstItemName = firstItem->name();
        QString firstItemVisibleName = getVisibleNameForComponentItem(firstItem);
        QString secondItemName = "";
        QString secondItemVisibleName = "";
        QSharedPointer<AL_IPXACTModels::Component> firstComponent = firstItem->componentModel();
        QSharedPointer<AL_IPXACTModels::Component> secondComponent = nullptr;

        QSharedPointer<TableItemMatcher> busItemMatcher;
        QSharedPointer<TableAutoConnector> busAutoConnector;
        QSharedPointer<TableItemMatcher> portItemMatcher;
        QSharedPointer<TableAutoConnector> portAutoConnector;

        AutoConnectorItem::ContainerType secondContainerType;

        AL_KactusAPI::LibraryInterface* firstCompLibrary = nullptr;
        AL_KactusAPI::LibraryInterface* secondCompLibrary = nullptr;

        if (selectedItems().count() == 1)
        {
            secondComponent = getEditedComponent();
            secondItemName = secondComponent->getVlnv().getName();
            secondItemVisibleName = secondItemName;

            busItemMatcher = QSharedPointer<TableItemMatcher>(new HierarchicalBusInterfaceItemMatcher(getLibraryInterface()));
            busAutoConnector = QSharedPointer<TableAutoConnector>(new HierarchicalBusInterfaceTableAutoConnector());

            portItemMatcher = QSharedPointer<TableItemMatcher>(new HierarchicalPortItemMatcher());
            portAutoConnector = QSharedPointer<TableAutoConnector>(new HierarchicalPortTableAutoConnector());

            secondContainerType = AutoConnectorItem::TOP_COMPONENT;

            secondCompLibrary = this->getDesignInterface();
        }
        else
        {
            QGraphicsItem* secondItem = selectedItems().first();
            if (secondItem == firstItem)
            {
                secondItem = selectedItems().last();
            }

            ComponentItem* secondComponentItem = dynamic_cast<ComponentItem*>(secondItem);

            secondItemName = secondComponentItem->name();
            secondItemVisibleName = getVisibleNameForComponentItem(secondComponentItem);
            secondComponent = secondComponentItem->componentModel();

            busItemMatcher = QSharedPointer<TableItemMatcher>(new BusInterfaceItemMatcher(getLibraryInterface()));
            busAutoConnector = QSharedPointer<TableAutoConnector>(new BusInterfaceTableAutoConnector());

            portItemMatcher = QSharedPointer<TableItemMatcher>(new PortItemMatcher());
            portAutoConnector = QSharedPointer<TableAutoConnector>(new PortTableAutoConnector());

            secondContainerType = AutoConnectorItem::COMPONENT_ITEM;
        }
                
        Q_ASSERT(firstComponent);
        if (this->getLibraryInterface()->contains(firstComponent->getVlnv())) {
            firstCompLibrary = this->getLibraryInterface();
        }
        else if (this->getDesignInterface()->contains(firstComponent->getVlnv())) {
            firstCompLibrary = this->getDesignInterface();
        }
        else {
            Q_ASSERT(false);
        }

        Q_ASSERT(secondComponent);
        if (this->getLibraryInterface()->contains(secondComponent->getVlnv())) {
            secondCompLibrary = this->getLibraryInterface();
        }
        else if (this->getDesignInterface()->contains(secondComponent->getVlnv())) {
            secondCompLibrary = this->getDesignInterface();
        }
        else {
            Q_ASSERT(false);
        }


        ComponentItemAutoConnector::AutoContainer firstContainer(firstComponent, firstItemName, firstItemVisibleName, firstCompLibrary);
        //firstContainer.component_ = firstComponent;
        //firstContainer.name_ = firstItemName;
        //firstContainer.visibleName_ = firstItemVisibleName;
        ComponentItemAutoConnector::AutoContainer secondContainer(secondComponent, secondItemName, secondItemName, secondCompLibrary);
        //secondContainer.component_ = secondComponent;
        //secondContainer.name_ = secondItemName;
        //secondContainer.visibleName_ = secondItemName;
        //ComponentItemAutoConnector::TableTools busTools;
        //busTools.itemMatcher_ = busItemMatcher;
        //busTools.tableConnector_ = busAutoConnector;
        //busTools.listFiller_ = QSharedPointer<BusInterfaceListFiller>(new BusInterfaceListFiller());
        //ComponentItemAutoConnector::TableTools portTools;
        //portTools.itemMatcher_ = portItemMatcher;
        //portTools.tableConnector_ = portAutoConnector;
        //portTools.listFiller_ = QSharedPointer<PortListFiller>(new PortListFiller());

        ComponentItemAutoConnector::TableTools busTools(busItemMatcher, busAutoConnector, QSharedPointer<BusInterfaceListFiller>(new BusInterfaceListFiller()));
        ComponentItemAutoConnector::TableTools portTools(portItemMatcher, portAutoConnector, QSharedPointer<PortListFiller>(new PortListFiller()));

        ComponentItemAutoConnector* autoConnector = new ComponentItemAutoConnector(firstContainer, secondContainer, busTools, portTools, secondContainerType, getDesign(), getParent());

        // Changed: 15.09.2026 — Match createAutoConnectorDev: set diagram libraries
        // so AutoConnector member libs are available for Auto connect all.
        autoConnector->setLibraryInterface(this->getLibraryInterface());
        autoConnector->setDesignInterface(this->getDesignInterface());

        return autoConnector;
    }

    ComponentItemAutoConnector* HWDesignDiagram::createAutoConnectorDev(ComponentItem* firstItem, QList<ComponentItem*> componentItems) const
    {
        QList<ComponentItemAutoConnector*> autoConnectorDevList;

        QSharedPointer<TableItemMatcher> busItemMatcher;
        QSharedPointer<TableAutoConnector> busAutoConnector;

        QSharedPointer<TableItemMatcher> portItemMatcher;
        QSharedPointer<TableAutoConnector> portAutoConnector;

        QString firstItemName = firstItem->name();
        QString firstItemVisibleName = getVisibleNameForComponentItem(firstItem);
        QSharedPointer<AL_IPXACTModels::Component> firstComponent = firstItem->componentModel();
        AL_KactusAPI::LibraryInterface* firstCompLibrary = nullptr;

        QString secondItemName = "";
        QString secondItemVisibleName = "";
        QSharedPointer<AL_IPXACTModels::Component> secondComponent = nullptr;
        AL_KactusAPI::LibraryInterface* secondCompLibrary = nullptr;
        AutoConnectorItem::ContainerType secondContainerType;

        if (selectedItems().count() == 1)
        {
            secondComponent = getEditedComponent();
            secondItemName = secondComponent->getVlnv().getName();
            secondItemVisibleName = secondItemName;

            busItemMatcher = QSharedPointer<TableItemMatcher>(new HierarchicalBusInterfaceItemMatcher(getLibraryInterface()));
            busAutoConnector = QSharedPointer<TableAutoConnector>(new HierarchicalBusInterfaceTableAutoConnector());

            portItemMatcher = QSharedPointer<TableItemMatcher>(new HierarchicalPortItemMatcher());
            portAutoConnector = QSharedPointer<TableAutoConnector>(new HierarchicalPortTableAutoConnector());

            secondContainerType = AutoConnectorItem::TOP_COMPONENT;

            secondCompLibrary = this->getDesignInterface();
        }
        else
        {
            QGraphicsItem* secondItem = selectedItems().first();

            if (secondItem == firstItem)
            {
                secondItem = selectedItems().last();
            }

            ComponentItem* secondComponentItem = dynamic_cast<ComponentItem*>(secondItem);

            secondItemName = secondComponentItem->name();
            secondItemVisibleName = getVisibleNameForComponentItem(secondComponentItem);
            secondComponent = secondComponentItem->componentModel();

            busItemMatcher = QSharedPointer<TableItemMatcher>(new BusInterfaceItemMatcher(getLibraryInterface()));
            busAutoConnector = QSharedPointer<TableAutoConnector>(new BusInterfaceTableAutoConnector());

            portItemMatcher = QSharedPointer<TableItemMatcher>(new PortItemMatcher());
            portAutoConnector = QSharedPointer<TableAutoConnector>(new PortTableAutoConnector());

            secondContainerType = AutoConnectorItem::COMPONENT_ITEM;
        }

        Q_ASSERT(firstComponent);

        if (this->getLibraryInterface()->contains(firstComponent->getVlnv()))
        {
            firstCompLibrary = this->getLibraryInterface();
        }
        else if (this->getDesignInterface()->contains(firstComponent->getVlnv()))
        {
            firstCompLibrary = this->getDesignInterface();
        }
        else
        {
            Q_ASSERT(false);
        }

        Q_ASSERT(secondComponent);

        if (this->getLibraryInterface()->contains(secondComponent->getVlnv()))
        {
            secondCompLibrary = this->getLibraryInterface();
        }
        else if (this->getDesignInterface()->contains(secondComponent->getVlnv()))
        {
            secondCompLibrary = this->getDesignInterface();
        }
        else
        {
            Q_ASSERT(false);
        }

        ComponentItemAutoConnector::AutoContainer firstContainer(firstComponent, firstItemName, firstItemVisibleName, firstCompLibrary);
        ComponentItemAutoConnector::AutoContainer secondContainer(secondComponent, secondItemName, secondItemName, secondCompLibrary);

        ComponentItemAutoConnector::TableTools busTools(busItemMatcher, busAutoConnector, QSharedPointer<BusInterfaceListFiller>(new BusInterfaceListFiller()));
        ComponentItemAutoConnector::TableTools portTools(portItemMatcher, portAutoConnector, QSharedPointer<PortListFiller>(new PortListFiller()));

        ComponentItemAutoConnector* autoConnectorDev = new ComponentItemAutoConnector(firstContainer, secondContainer, busTools, portTools, secondContainerType, getDesign(), getParent());

        if (componentItems.contains(firstItem))
        {
            int index = componentItems.indexOf(firstItem);

            componentItems.removeAt(index);
        }

        QList<ComponentItemAutoConnector::AutoContainer> autoContainers;

        for (AL_UI::ComponentItem* item : componentItems) {
            autoContainers.append(ComponentItemAutoConnector::AutoContainer(
                item->componentModel(),
                item->name(),
                getVisibleNameForComponentItem(item),
                this->getLibraryInterface())
            );
        }

        autoConnectorDev->setLibraryInterface(this->getLibraryInterface());
        autoConnectorDev->setDesignInterface(this->getDesignInterface());

        autoConnectorDev->setComponentItems(autoContainers);

        return autoConnectorDev;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::getEndPointForItem()
    //-----------------------------------------------------------------------------
    ConnectionEndpoint* HWDesignDiagram::getEndPointForItem(AutoConnectorItem* connectorItem)
    {
        if (connectorItem->getContainterType() == AutoConnectorItem::COMPONENT_ITEM)
        {
            return getEndPointFromComponentItem(connectorItem);
        }
        else
        {
            return getEndPointForTopComponentItem(connectorItem);
        }

        return 0;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::getEndPointFromComponentItem()
    //-----------------------------------------------------------------------------
    ConnectionEndpoint* HWDesignDiagram::getEndPointFromComponentItem(AutoConnectorItem* connectorItem)
    {
        HWComponentItem* containingItem = getComponentItem(connectorItem->getContainingItem());
        QString itemName = connectorItem->getName();
        if (connectorItem->getItemType() == AutoConnectorItem::PORT)
        {
            for (auto const& endpoint : containingItem->getEndpoints())
            {
                if (endpoint->isAdHoc() && endpoint->name() == itemName)
                {
                    return endpoint;
                }
            }

            for (auto const& port : *containingItem->componentModel()->getPorts())
            {
                if (port->name() == itemName)
                {
                    AdHocVisibilityChangeCommand* newVisibilityCommand =
                        new AdHocVisibilityChangeCommand(containingItem, itemName, true);
                    newVisibilityCommand->redo();

                    for (auto const& endpoint : containingItem->getEndpoints())
                    {
                        if (endpoint->isAdHoc() && endpoint->getPort()->name() == itemName)
                        {
                            return endpoint;
                        }
                    }
                }
            }
        }
        else if (connectorItem->getItemType() == AutoConnectorItem::BUS_INTERFACE)
        {
            for (auto const& endPoint : containingItem->getEndpoints())
            {
                if (endPoint->isBus() && endPoint->name() == itemName)
                {
                    return endPoint;
                }
            }
        }

        return 0;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::getEndPointForTopComponentItem()
    //-----------------------------------------------------------------------------
    ConnectionEndpoint* HWDesignDiagram::getEndPointForTopComponentItem(AutoConnectorItem* connectorItem)
    {
        QString itemName = connectorItem->getName();
        if (connectorItem->getItemType() == AutoConnectorItem::PORT)
        {
            HWConnectionEndpoint* portEndPoint = getDiagramAdHocPort(itemName);
            if (!portEndPoint && getEditedComponent()->hasPort(itemName))
            {
                TopAdHocVisibilityChangeCommand* adHocCommand =
                    new TopAdHocVisibilityChangeCommand(this, itemName, true);
                adHocCommand->redo();
                portEndPoint = getDiagramAdHocPort(itemName);
            }

            return portEndPoint;
        }
        else
        {
            return findOrCreateHierarchicalInterface(itemName);
        }

        return 0;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::createConnectionBetweenEndPoints()
    //-----------------------------------------------------------------------------
    void HWDesignDiagram::createConnectionBetweenEndPoints(ConnectionEndpoint* startPoint,
        ConnectionEndpoint* endPoint)
    {
        if (startPoint->isAdHoc() || startPoint->isBus())
        {
            GraphicsConnection* newConnection = createConnection(startPoint, endPoint);

            startPoint->onConnect(endPoint);
            startPoint->onConnect(endPoint);

            startPoint->addConnection(newConnection);
            endPoint->addConnection(newConnection);

            if (startPoint->isAdHoc() && endPoint->isAdHoc())
            {
                AdHocConnectionItem* adhocItem = dynamic_cast<AdHocConnectionItem*>(newConnection);
                addItem(adhocItem);

                getDesign()->getAdHocConnections()->append(adhocItem->getAdHocConnection());
                getDesign()->addRoute(adhocItem->getRouteExtension());
            }
            else if (startPoint->isBus() && endPoint->isBus())
            {
                HWConnection* hwConnectionItem = dynamic_cast<HWConnection*>(newConnection);

                addItem(hwConnectionItem);

                getDesign()->getInterconnections()->append(hwConnectionItem->getInterconnection());
                getDesign()->addRoute(hwConnectionItem->getRouteExtension());
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::addAutoConnectorActionToContextMenu()
    //-----------------------------------------------------------------------------
    bool HWDesignDiagram::addAutoConnectorActionToContextMenu() const
    {
        return true;
    }


}; // end of 'namespace AL_UI'
