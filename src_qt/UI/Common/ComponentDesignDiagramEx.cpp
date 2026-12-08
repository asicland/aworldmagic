//-----------------------------------------------------------------------------
// File: ComponentDesignDiagramEx.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 23.6.2014
//
// Description:
// Base class for all component designs.
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>

#include <UI/Common/ComponentDesignDiagramEx.h>

//#include <KactusAPI/LibraryHandler.h>
#include <KactusAPI/LibraryInterface.h>

#include <UI/Common/DesignWidgetEx.h>
#include <UI/Common/DiagramUtil.h>
#include <UI/Common/GenericEditProvider.h>

#include <UI/Common/ComponentItemAutoConnector/AutoConnectorItem.h>
#include <UI/Common/ComponentItemAutoConnector/ComponentItemAutoConnector.h>
#include <AL_Comm/AwmSignal.h>
#include <KactusAPI/LibraryInterface.h>

#include <UI/Common/graphicsItems/CommonGraphicsUndoCommandsEx.h>
#include <UI/Common/graphicsItems/ComponentItemEx.h>
#include <UI/Common/graphicsItems/ConnectionEndpointEx.h>
#include <UI/Common/graphicsItems/ConnectionUndoCommandsEx.h>
#include <UI/Common/graphicsItems/GraphicsConnectionEx.h>

#include <UI/HWDesign/ActiveBusInterfaceItemEx.h>
#include <UI/HWDesign/ActivePortItemEx.h>
#include <UI/HWDesign/HierarchicalBusInterfaceItemEx.h>
#include <UI/HWDesign/HierarchicalPortItemEx.h>
#include <UI/HWDesign/TopIoItemEx.h>

#include <QGraphicsItem>
//#include <QSignalBlocker>
//#include <QGraphicsSceneMouseEvent>
//#include <QString>
//#include <QMessageBox>
//#include <QCoreApplication>
//#include <QApplication>
//#include <QMenu>



namespace AL_UI
{
    // Changed: 17.11.2026 — Initialize _EnsuringMovedItemVisibility so the first
    // mouse move is allowed to autoscroll.
    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::ComponentDesignDiagramEx()
    //-----------------------------------------------------------------------------
    ComponentDesignDiagramEx::ComponentDesignDiagramEx(AL_KactusAPI::LibraryInterface *designInterface,
                                                    AL_KactusAPI::LibraryInterface* libraryInterface,
                                                    QSharedPointer<IEditProvider> editProvider,
                                                    DesignWidgetEx* parent):
        DesignDiagramEx(designInterface, libraryInterface, editProvider, parent),
        tempConnection_(0),
        connectionStartPoint_(0),
        tempPotentialEndingEndPoints_(),
        connectionEndPoint_(0),
        sourceComp_(0),
        previouslySelectedItems_(),
        selectAllAction_(tr("Select All"), this),
        copyAction_(tr("Copy"), this),
        pasteAction_(tr("Paste"), this),
        addAction_(tr("Add to Library"), this),
        openComponentAction_(tr("Open Component"), this),
        deleteAction_(tr("Delete"), this),
        openDesignMenu_(tr("Open Design")),
        openAutoConnector_(tr("Connect to ..."), this),
        clickedPosition_(),
        lastMousePress_(Qt::NoButton),
        lastSelectedItemIsAtRightEdge_(false),
        _EnsuringMovedItemVisibility(false),
        previousInteractionItem_(0)
    {
        connect(this, SIGNAL(selectionChanged()), this, SLOT(onSelectionChanged()));
        connect(editProvider.data(), SIGNAL(modified()), this, SIGNAL(contentChanged()));

        setupActions();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::~ComponentDesignDiagramEx()
    //-----------------------------------------------------------------------------
    ComponentDesignDiagramEx::~ComponentDesignDiagramEx()
    {
        disconnect(this, SIGNAL(selectionChanged()), this, SLOT(onSelectionChanged()));
        clearSelection();
        destroyConnections();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::clearScene()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::clearScene()
    {
        previousInteractionItem_ = 0;

        clearSelection();
        destroyConnections();
        DesignDiagramEx::clearScene();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::setMode()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::setMode(DrawMode mode)
    {
        if (getMode() != mode)
        {
            if (getMode() == MODE_CONNECT)
            {
                endConnect();
            }

            if (mode == MODE_SELECT)
            {
                hideOffPageConnections();
            }
        }

        DesignDiagramEx::setMode(mode);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::singleSelection()
    //-----------------------------------------------------------------------------
    bool ComponentDesignDiagramEx::singleSelection() const
    {
        return singleSelectionByAuthority();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::normalizeInteractionSelectionItem()
    //-----------------------------------------------------------------------------
    QGraphicsItem* ComponentDesignDiagramEx::normalizeInteractionSelectionItem(QGraphicsItem* item) const
    {
        QGraphicsItem* authorityItem = normalizeSelectionAuthorityItem(item);

        if (authorityItem == 0)
        {
            return 0;
        }

        bool authorityIsInterfaceRoot =
            dynamic_cast<HierarchicalBusInterfaceItemEx*>(authorityItem) != 0 ||
            dynamic_cast<ActiveBusInterfaceItemEx*>(authorityItem) != 0 ||
            dynamic_cast<HierarchicalPortItemEx*>(authorityItem) != 0 ||
            dynamic_cast<ActivePortItemEx*>(authorityItem) != 0;

        // Interface roots must stay as interface roots.
        if (authorityIsInterfaceRoot)
        {
            return authorityItem;
        }

        if (dynamic_cast<ConnectionEndpointEx*>(authorityItem) != 0)
        {
            return authorityItem;
        }

        if (authorityItem->type() == connectionType())
        {
            return authorityItem;
        }

        return authorityItem;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::clearVisualSelectionForInteractionItem()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::clearVisualSelectionForInteractionItem(QGraphicsItem* item)
    {
        if (item == 0)
        {
            return;
        }

        QSignalBlocker blocker(this);

        bool itemIsInterfaceRoot =
            dynamic_cast<HierarchicalBusInterfaceItemEx*>(item) != 0 ||
            dynamic_cast<ActiveBusInterfaceItemEx*>(item) != 0 ||
            dynamic_cast<HierarchicalPortItemEx*>(item) != 0 ||
            dynamic_cast<ActivePortItemEx*>(item) != 0;

        if (dynamic_cast<ConnectionEndpointEx*>(item) != 0 && !itemIsInterfaceRoot)
        {
            ConnectionEndpointEx* endpoint = dynamic_cast<ConnectionEndpointEx*>(item);
            endpoint->setSelected(false);

            foreach (GraphicsConnectionEx* connection, endpoint->getConnections())
            {
                if (connection != 0)
                {
                    connection->setSelected(false);
                    connection->setZValue(-1000);
                    connection->hide();
                }
            }

            ConnectionEndpointEx* offPage = endpoint->getOffPageConnector();
            if (offPage != 0)
            {
                offPage->setSelected(false);

                foreach (GraphicsConnectionEx* connection, offPage->getConnections())
                {
                    if (connection != 0)
                    {
                        connection->setSelected(false);
                        connection->setZValue(-1000);
                        connection->hide();
                    }
                }
            }
        }
        else if (item->type() == connectionType())
        {
            GraphicsConnectionEx* connection = dynamic_cast<GraphicsConnectionEx*>(item);
            if (connection != 0)
            {
                connection->setSelected(false);
                connection->setZValue(-1000);

                if (connection->endpoint1() != 0)
                {
                    connection->endpoint1()->setSelected(false);
                }

                if (connection->endpoint2() != 0)
                {
                    connection->endpoint2()->setSelected(false);
                }

                if (connection->endpoint1() != 0)
                {
                    bool endpoint1IsInterfaceRoot =
                        dynamic_cast<HierarchicalBusInterfaceItemEx*>(connection->endpoint1()) != 0 ||
                        dynamic_cast<ActiveBusInterfaceItemEx*>(connection->endpoint1()) != 0 ||
                        dynamic_cast<HierarchicalPortItemEx*>(connection->endpoint1()) != 0 ||
                        dynamic_cast<ActivePortItemEx*>(connection->endpoint1()) != 0;

                    if (connection->endpoint1()->type() == offpageConnectorType() && !endpoint1IsInterfaceRoot)
                    {
                        connection->hide();
                    }
                }
            }
        }
        else
        {
            item->setSelected(false);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::applyVisualSelectionForInteractionItem()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::applyVisualSelectionForInteractionItem(QGraphicsItem* item)
    {
        if (item == 0)
        {
            return;
        }

        QSignalBlocker blocker(this);

        bool itemIsInterfaceRoot =
            dynamic_cast<HierarchicalBusInterfaceItemEx*>(item) != 0 ||
            dynamic_cast<ActiveBusInterfaceItemEx*>(item) != 0 ||
            dynamic_cast<HierarchicalPortItemEx*>(item) != 0 ||
            dynamic_cast<ActivePortItemEx*>(item) != 0;

        if (dynamic_cast<ConnectionEndpointEx*>(item) != 0 && !itemIsInterfaceRoot)
        {
            // Raw endpoint helper only.
            ConnectionEndpointEx* endpoint = dynamic_cast<ConnectionEndpointEx*>(item);
            endpoint->setSelected(true);

            foreach (GraphicsConnectionEx* connection, endpoint->getConnections())
            {
                if (connection != 0)
                {
                    connection->show();
                    connection->setSelected(false);
                    connection->setZValue(-1000);
                }
            }

            ConnectionEndpointEx* offPage = endpoint->getOffPageConnector();
            if (offPage != 0)
            {
                offPage->setSelected(false);

                foreach (GraphicsConnectionEx* connection, offPage->getConnections())
                {
                    if (connection != 0)
                    {
                        connection->show();
                        connection->setSelected(false);
                        connection->setZValue(-1000);
                    }
                }
            }
        }
        else if (item->type() == connectionType())
        {
            GraphicsConnectionEx* connection = dynamic_cast<GraphicsConnectionEx*>(item);
            if (connection != 0)
            {
                connection->show();
                connection->setSelected(true);
                connection->setZValue(-900);

                if (connection->endpoint1() != 0)
                {
                    connection->endpoint1()->setSelected(false);
                }

                if (connection->endpoint2() != 0)
                {
                    connection->endpoint2()->setSelected(false);
                }
            }
        }
        else
        {
            // Components / interface roots / top-level items
            item->setSelected(true);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::resolveClickSelectionTarget()
    //-----------------------------------------------------------------------------
    QGraphicsItem* ComponentDesignDiagramEx::resolveClickSelectionTarget(QPointF const& scenePos) const
    {
        QList<QGraphicsItem*> sceneItems = items(scenePos, Qt::IntersectsItemShape, Qt::DescendingOrder, QTransform());

        QGraphicsItem* firstInterface = 0;
        QGraphicsItem* firstComponent = 0;
        QGraphicsItem* firstConnection = 0;
        QGraphicsItem* firstEndpoint = 0;
        QGraphicsItem* firstTopIo = 0;

        foreach (QGraphicsItem* sceneItem, sceneItems)
        {
            QGraphicsItem* authorityItem = normalizeSelectionAuthorityItem(sceneItem);

            if (authorityItem == 0)
            {
                continue;
            }

            if (firstInterface == 0 &&
                (dynamic_cast<HierarchicalBusInterfaceItemEx*>(authorityItem) != 0 ||
                 dynamic_cast<ActiveBusInterfaceItemEx*>(authorityItem) != 0 ||
                 dynamic_cast<HierarchicalPortItemEx*>(authorityItem) != 0 ||
                 dynamic_cast<ActivePortItemEx*>(authorityItem) != 0))
            {
                firstInterface = authorityItem;
                continue;
            }

            if (firstComponent == 0 && dynamic_cast<ComponentItemEx*>(authorityItem) != 0)
            {
                firstComponent = authorityItem;
                continue;
            }

            if (firstConnection == 0 && authorityItem->type() == connectionType())
            {
                firstConnection = authorityItem;
                continue;
            }

            if (firstEndpoint == 0 && dynamic_cast<ConnectionEndpointEx*>(authorityItem) != 0)
            {
                firstEndpoint = authorityItem;
                continue;
            }

            if (firstTopIo == 0 && dynamic_cast<TopIoItemEx*>(authorityItem) != 0)
            {
                firstTopIo = authorityItem;
                continue;
            }
        }

        if (firstInterface != 0)
        {
            return firstInterface;
        }
        else if (firstComponent != 0)
        {
            return firstComponent;
        }
        else if (firstConnection != 0)
        {
            return firstConnection;
        }
        else if (firstEndpoint != 0)
        {
            return firstEndpoint;
        }
        else if (firstTopIo != 0)
        {
            return firstTopIo;
        }

        return 0;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::applyClickSelection()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::applyClickSelection(QGraphicsItem* targetItem)
    {
        if (targetItem != 0)
        {
            setSelectionByAuthority(targetItem);
        }
        else
        {
            clearSelectionByAuthority();
        }

        commitSelection();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::applyAdditiveClickSelection()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::applyAdditiveClickSelection(QGraphicsItem* targetItem)
    {
        QGraphicsItem* authorityTarget = normalizeSelectionAuthorityItem(targetItem);
        QList<QGraphicsItem*> newSelection = selectionItemsByAuthority();

        if (authorityTarget == 0)
        {
            clearSelectionByAuthority();
            commitSelection();
            return;
        }

        if (newSelection.contains(authorityTarget))
        {
            newSelection.removeAll(authorityTarget);
        }
        else
        {
            newSelection.append(authorityTarget);
        }

        newSelection = normalizeBulkSelectionItems(newSelection);

        if (newSelection.isEmpty())
        {
            clearSelectionByAuthority();
        }
        else
        {
            setSelectionByAuthority(newSelection);
        }

        setLastSelectionWasSelectAll(false);
        commitSelection();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::applyClickSelectionIfChanged()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::applyClickSelectionIfChanged(QGraphicsItem* targetItem)
    {
        QGraphicsItem* normalizedTarget = targetItem != 0 ? normalizeSelectionAuthorityItem(targetItem) : 0;
        QGraphicsItem* currentPrimary = primarySelectionItemByAuthority();

        if (normalizedTarget == currentPrimary)
        {
            QList<QGraphicsItem*> authorityItems = selectionItemsByAuthority();

            if ((normalizedTarget == 0 && authorityItems.isEmpty()) ||
                (normalizedTarget != 0 && authorityItems.size() == 1 && authorityItems.first() == normalizedTarget))
            {
                return;
            }
        }

        applyClickSelection(normalizedTarget);

        setLastSelectionWasSelectAll(false);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::commitSelection()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::commitSelection()
    {
        onSelectionChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: onSelectionChanged()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::onSelectionChanged()
    {
        if (selectionAuthoritySyncInProgress())
        {
            return;
        }

        QGraphicsItem* interactionItem = 0;
        QGraphicsItem* authorityPrimary = primarySelectionItemByAuthority();

        bool authorityIsInterfaceRoot =
            dynamic_cast<HierarchicalBusInterfaceItemEx*>(authorityPrimary) != 0 ||
            dynamic_cast<ActiveBusInterfaceItemEx*>(authorityPrimary) != 0 ||
            dynamic_cast<HierarchicalPortItemEx*>(authorityPrimary) != 0 ||
            dynamic_cast<ActivePortItemEx*>(authorityPrimary) != 0;

        bool manualEndpointAuthority =
            dynamic_cast<ConnectionEndpointEx*>(authorityPrimary) != 0 &&
            !authorityIsInterfaceRoot;

        // IMPORTANT:
        // Controlled selection path already fixed authority for:
        // - interface roots
        // - raw endpoint helpers
        // Do NOT let Qt native scene selection overwrite it again.
        bool keepAuthorityAsIs = authorityIsInterfaceRoot || manualEndpointAuthority;

        if (manualEndpointAuthority)
        {
            interactionItem = authorityPrimary;
        }
        else if (!keepAuthorityAsIs)
        {
            syncSelectionAuthorityFromScene();
        }

        if (!lastSelectionWasSelectAll())
        {
            ensureOneTypeSelected(previouslySelectedItems_);
        }

        raiseSelectedConnectionToFront();

        QList<QGraphicsItem*> nowSelectedItems = selectionItemsByAuthority();
        QGraphicsItem* authorityItem = primarySelectionItemByAuthority();

        if (!manualEndpointAuthority)
        {
            if (nowSelectedItems.size() == 1)
            {
                interactionItem = normalizeInteractionSelectionItem(nowSelectedItems.first());
            }
            else
            {
                interactionItem = 0;
            }
        }

        if (authorityItem == 0 && interactionItem != 0)
        {
            authorityItem = interactionItem;
            nowSelectedItems.clear();
            nowSelectedItems.append(interactionItem);
        }

        if (previousInteractionItem_ != 0 &&
            nowSelectedItems.size() <= 1 &&
            (previousInteractionItem_ != interactionItem || interactionItem == 0))
        {
            clearVisualSelectionForInteractionItem(previousInteractionItem_);
        }

        foreach (QGraphicsItem* oldSelection, previouslySelectedItems_)
        {
            if (oldSelection == 0)
            {
                continue;
            }

            bool oldSelectionIsInterfaceRoot =
                dynamic_cast<HierarchicalBusInterfaceItemEx*>(oldSelection) != 0 ||
                dynamic_cast<ActiveBusInterfaceItemEx*>(oldSelection) != 0 ||
                dynamic_cast<HierarchicalPortItemEx*>(oldSelection) != 0 ||
                dynamic_cast<ActivePortItemEx*>(oldSelection) != 0;

            if (oldSelection->type() == offpageConnectorType() && !oldSelectionIsInterfaceRoot)
            {
                ConnectionEndpointEx* connector = dynamic_cast<ConnectionEndpointEx*>(oldSelection);

                if (connector != 0)
                {
                    foreach (GraphicsConnectionEx* connection, connector->getConnections())
                    {
                        if (connection != authorityItem)
                        {
                            connection->hide();
                        }
                    }
                }
            }
            else if (oldSelection->type() == connectionType() && !nowSelectedItems.contains(oldSelection))
            {
                GraphicsConnectionEx* connection = dynamic_cast<GraphicsConnectionEx*>(oldSelection);

                if (connection != 0 && connection->endpoint1() != 0)
                {
                    bool endpoint1IsInterfaceRoot =
                        dynamic_cast<HierarchicalBusInterfaceItemEx*>(connection->endpoint1()) != 0 ||
                        dynamic_cast<ActiveBusInterfaceItemEx*>(connection->endpoint1()) != 0 ||
                        dynamic_cast<HierarchicalPortItemEx*>(connection->endpoint1()) != 0 ||
                        dynamic_cast<ActivePortItemEx*>(connection->endpoint1()) != 0;

                    if (connection->endpoint1()->type() == offpageConnectorType() && !endpoint1IsInterfaceRoot)
                    {
                        oldSelection->hide();
                    }
                    else
                    {
                        oldSelection->setZValue(-1000);
                    }
                }
            }
        }

        if (interactionItem != 0)
        {
            applyVisualSelectionForInteractionItem(interactionItem);
        }

        bool selectedAuthorityIsInterfaceRoot =
            dynamic_cast<HierarchicalBusInterfaceItemEx*>(authorityItem) != 0 ||
            dynamic_cast<ActiveBusInterfaceItemEx*>(authorityItem) != 0 ||
            dynamic_cast<HierarchicalPortItemEx*>(authorityItem) != 0 ||
            dynamic_cast<ActivePortItemEx*>(authorityItem) != 0;

        if (authorityItem != 0 &&
            authorityItem->type() == offpageConnectorType() &&
            !selectedAuthorityIsInterfaceRoot)
        {
            ConnectionEndpointEx* connector = dynamic_cast<ConnectionEndpointEx*>(authorityItem);

            if (connector != 0)
            {
                foreach (GraphicsConnectionEx* connection, connector->getConnections())
                {
                    connection->show();
                }
            }
        }

        previouslySelectedItems_ = nowSelectedItems;
        previousInteractionItem_ = interactionItem;

        onSelected(interactionItem != 0 ? interactionItem : authorityItem);
        prepareContextMenuActions();
    }

    //-----------------------------------------------------------------------------
    // Function: onSelectionChanged()
    //-----------------------------------------------------------------------------
    //void ComponentDesignDiagramEx::onSelectionChanged()
    //{
    //    QList<QGraphicsItem*> rawSelectedItems = QGraphicsScene::selectedItems();
    //    QGraphicsItem* interactionItem = 0;

    //    if (!rawSelectedItems.isEmpty())
    //    {
    //        interactionItem = normalizeInteractionSelectionItem(rawSelectedItems.first());
    //    }

    //    syncSelectionAuthorityFromScene();

    //    ensureOneTypeSelected(previouslySelectedItems_);
    //    raiseSelectedConnectionToFront();

    //    QList<QGraphicsItem*> nowSelectedItems = selectionItemsByAuthority();
    //    QGraphicsItem* authorityItem = primarySelectionItemByAuthority();

    //    // Always clear previous interaction visuals if interaction target changed
    //    // or selection has been cleared by background click.
    //    if (previousInteractionItem_ != 0 &&
    //        (previousInteractionItem_ != interactionItem || interactionItem == 0))
    //    {
    //        clearVisualSelectionForInteractionItem(previousInteractionItem_);
    //    }

    //    foreach (QGraphicsItem* oldSelection, previouslySelectedItems_)
    //    {
    //        if (oldSelection == 0)
    //        {
    //            continue;
    //        }

    //        if (oldSelection->type() == offpageConnectorType())
    //        {
    //            ConnectionEndpointEx* connector = dynamic_cast<ConnectionEndpointEx*>(oldSelection);

    //            if (connector != 0)
    //            {
    //                foreach (GraphicsConnectionEx* connection, connector->getConnections())
    //                {
    //                    if (connection != authorityItem)
    //                    {
    //                        connection->hide();
    //                    }
    //                }
    //            }
    //        }
    //        else if (oldSelection->type() == connectionType() && !nowSelectedItems.contains(oldSelection))
    //        {
    //            GraphicsConnectionEx* connection = dynamic_cast<GraphicsConnectionEx*>(oldSelection);

    //            if (connection != 0 && connection->endpoint1() != 0)
    //            {
    //                if (connection->endpoint1()->type() == offpageConnectorType())
    //                {
    //                    oldSelection->hide();
    //                }
    //                else
    //                {
    //                    oldSelection->setZValue(-1000);
    //                }
    //            }
    //        }
    //    }

    //    // Apply only when there is a real interaction target.
    //    if (interactionItem != 0)
    //    {
    //        applyVisualSelectionForInteractionItem(interactionItem);
    //    }

    //    if (authorityItem != 0 && authorityItem->type() == offpageConnectorType())
    //    {
    //        ConnectionEndpointEx* connector = dynamic_cast<ConnectionEndpointEx*>(authorityItem);

    //        if (connector != 0)
    //        {
    //            foreach (GraphicsConnectionEx* connection, connector->getConnections())
    //            {
    //                connection->show();
    //            }
    //        }
    //    }

    //    previouslySelectedItems_ = nowSelectedItems;
    //    previousInteractionItem_ = interactionItem;

    //    onSelected(interactionItem != 0 ? interactionItem : authorityItem);
    //    prepareContextMenuActions();
    //}

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::selectionToFront()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::raiseSelectedConnectionToFront()
    {
        if (selectedItems().isEmpty())
            return;

        QGraphicsItem* selectedItem = selectedItems().first();
        if (selectedItem->type() == connectionType())
        {
            selectedItem->setZValue(-900);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::onOpenComponentAction()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::onOpenComponentAction()
    {
        if (singleSelection())
        {
            ComponentItemEx* component = dynamic_cast<ComponentItemEx *>(selectedItems().first());
            if (component)
            {
                openInComponentEditor(component);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::onOpenDesignAction()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::onOpenDesignAction(QAction* selectedAction)
    {
        if (singleSelection())
        {
            ComponentItemEx* component = dynamic_cast<ComponentItemEx *>(selectedItems().first());
            if (component)
            {
                QString viewName = selectedAction->data().toString();

                openDesignForComponent(component, viewName);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::onOpenAutoConnector()
    // Changed: 15.09.2026 — Skip pairs already present in design interconnections so
    // Finish/Apply does not recreate wiring for table rows seeded as already connected.
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::onOpenAutoConnector()
    {
        ComponentItemAutoConnector* autoConnector = createAutoConnector(contextMenuItem_);
        if (autoConnector && autoConnector->exec() == QDialog::Accepted)
        {
            QVector<QPair<AutoConnectorItem*, AutoConnectorItem*> > autoConnections =
                autoConnector->getConnectedItems();

            if (!autoConnections.isEmpty())
            {
                QSharedPointer<AL_IPXACTModels::Design> design = getDesign();

                for (auto connectionItem : autoConnections)
                {
                    // Instance+bus pair already in design → skip create. Added: 15.09.2026
                    bool alreadyInDesign = false;
                    if (design && design->getInterconnections() &&
                        connectionItem.first && connectionItem.second)
                    {
                        QString const firstInstance = connectionItem.first->getContainingItem();
                        QString const firstBus = connectionItem.first->getName();
                        QString const secondInstance = connectionItem.second->getContainingItem();
                        QString const secondBus = connectionItem.second->getName();

                        for (auto const& interconnection : *design->getInterconnections())
                        {
                            if (!interconnection || !interconnection->getStartInterface())
                            {
                                continue;
                            }

                            auto startInterface = interconnection->getStartInterface();
                            QString const startComponent = startInterface->getComponentReference();
                            QString const startBus = startInterface->getBusReference();

                            for (auto const& activeInterface : *interconnection->getActiveInterfaces())
                            {
                                if (!activeInterface)
                                {
                                    continue;
                                }

                                QString const activeComponent = activeInterface->getComponentReference();
                                QString const activeBus = activeInterface->getBusReference();

                                if ((startComponent == firstInstance && startBus == firstBus &&
                                        activeComponent == secondInstance && activeBus == secondBus) ||
                                    (startComponent == secondInstance && startBus == secondBus &&
                                        activeComponent == firstInstance && activeBus == firstBus))
                                {
                                    alreadyInDesign = true;
                                    break;
                                }
                            }

                            if (alreadyInDesign)
                            {
                                break;
                            }
                        }
                    }

                    if (alreadyInDesign)
                    {
                        continue;
                    }

                    ConnectionEndpointEx* startPointItem = getEndPointForItem(connectionItem.first);
                    ConnectionEndpointEx* endPointItem = getEndPointForItem(connectionItem.second);

                    if (startPointItem && endPointItem)
                    {
                        createConnectionBetweenEndPoints(startPointItem, endPointItem);
                    }
                }

                emit contentChanged();
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::onSelectAllTriggered()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::onSelectAllTriggered()
    {
        DesignDiagramEx::selectAll();

        // selectAll() runs under selectionAuthoritySyncInProgress_ and suppresses
        // the normal selectionChanged handling path. Finalize selection state here.
        onSelectionChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::getVisibleNameForComponentItem()
    //-----------------------------------------------------------------------------
    QString ComponentDesignDiagramEx::getVisibleNameForComponentItem(ComponentItemEx* item) const
    {
        if (!item->displayName().isEmpty())
        {
            return item->displayName();
        }
        else
        {
            return item->name();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::mousePressEvent()
    //-----------------------------------------------------------------------------
    //void ComponentDesignDiagramEx::mousePressEvent(QGraphicsSceneMouseEvent *mouseEvent)
    //{
    //    lastMousePress_ = mouseEvent->button();

    //    // if other than left button was pressed return the mode back to select
    //    if (mouseEvent->button() != Qt::LeftButton)
    //    {
    //        endInteraction();
    //        if (getMode() == MODE_SELECT && mouseEvent->button() == Qt::RightButton)
    //        {
    //            setInteractionMode(CONTEXT_MENU);
    //        }

    //        setMode(MODE_SELECT);
    //        return;
    //    }

    //    if (getMode() == MODE_SELECT)
    //    {
    //        // Check if the user pressed Alt over a component switch to replace component mode.
    //        if (mouseEvent->modifiers() & Qt::AltModifier)
    //        {
    //            beginComponentReplaceDrag(mouseEvent->scenePos());
    //        }
    //        else
    //        {
    //            // Handle the mouse press and bring the new selection to front.
    //            QGraphicsScene::mousePressEvent(mouseEvent);

    //            if (singleSelection())
    //            {
    //                QGraphicsItem* selectedItem = selectedItems().first();
    //                QGraphicsView* firstView = views().first();
    //                if (selectedItem && firstView)
    //                {
    //                    QRectF itemRectangle = selectedItem->sceneBoundingRect();
    //                    QRectF viewScene = firstView->mapToScene(firstView->rect()).boundingRect();

    //                    if (itemRectangle.right() > viewScene.right())
    //                    {
    //                        lastSelectedItemIsAtRightEdge_ = true;
    //                    }
    //                }
    //            }
    //        }
    //    }
    //    else if (getMode() == MODE_CONNECT)
    //    {
    //        if (mouseEvent->modifiers() & Qt::ShiftModifier)
    //        {
    //            setInteractionMode(OFFPAGE);
    //        }
    //        else
    //        {
    //            setInteractionMode(NORMAL);
    //        }

    //        connectAt(mouseEvent->scenePos());
    //    }
    //    else if (getMode() == MODE_INTERFACE)
    //    {
    //        addInterfaceAt(mouseEvent->scenePos());
    //    }
    //    else if (getMode() == MODE_DRAFT)
    //    {
    //        draftAt(mouseEvent->scenePos());
    //    }
    //    else if (getMode() == MODE_TOGGLE_OFFPAGE)
    //    {
    //        toggleOffPageAt(mouseEvent->scenePos());
    //    }
    //    else if(getMode() == MODE_LABEL)
    //    {
    //         createNoteAt(mouseEvent->scenePos());
    //    }
    //}

    //void ComponentDesignDiagramEx::mousePressEvent(QGraphicsSceneMouseEvent *mouseEvent)
    //{
    //    lastMousePress_ = mouseEvent->button();

    //    if (mouseEvent->button() != Qt::LeftButton)
    //    {
    //        endInteraction();

    //        if (getMode() == MODE_SELECT && mouseEvent->button() == Qt::RightButton)
    //        {
    //            setInteractionMode(CONTEXT_MENU);
    //        }

    //        setMode(MODE_SELECT);
    //        return;
    //    }

    //    if (getMode() == MODE_SELECT)
    //    {
    //        if (mouseEvent->modifiers() & Qt::AltModifier)
    //        {
    //            beginComponentReplaceDrag(mouseEvent->scenePos());
    //            return;
    //        }

    //        QGraphicsItem* clickTarget = resolveClickSelectionTarget(mouseEvent->scenePos());
    //        applyClickSelection(clickTarget);

    //        // Background / endpoint clicks are fully handled here.
    //        if (clickTarget == 0 || dynamic_cast<ConnectionEndpointEx*>(clickTarget) != 0)
    //        {
    //            mouseEvent->accept();
    //            return;
    //        }

    //        // Component / connection still receive default Qt press handling
    //        // for existing drag / move behavior, but controlled selection wins.
    //        QGraphicsScene::mousePressEvent(mouseEvent);
    //        applyClickSelection(clickTarget);

    //        if (singleSelection())
    //        {
    //            QGraphicsItem* selectedItem = selectedItems().first();
    //            QGraphicsView* firstView = views().isEmpty() ? 0 : views().first();

    //            if (selectedItem != 0 && firstView != 0)
    //            {
    //                QRectF itemRectangle = selectedItem->sceneBoundingRect();
    //                QRectF viewScene = firstView->mapToScene(firstView->rect()).boundingRect();

    //                if (itemRectangle.right() > viewScene.right())
    //                {
    //                    lastSelectedItemIsAtRightEdge_ = true;
    //                }
    //            }
    //        }

    //        return;
    //    }
    //    else if (getMode() == MODE_CONNECT)
    //    {
    //        if (mouseEvent->modifiers() & Qt::ShiftModifier)
    //        {
    //            setInteractionMode(OFFPAGE);
    //        }
    //        else
    //        {
    //            setInteractionMode(NORMAL);
    //        }

    //        connectAt(mouseEvent->scenePos());
    //    }
    //    else if (getMode() == MODE_INTERFACE)
    //    {
    //        addInterfaceAt(mouseEvent->scenePos());
    //    }
    //    else if (getMode() == MODE_DRAFT)
    //    {
    //        draftAt(mouseEvent->scenePos());
    //    }
    //    else if (getMode() == MODE_TOGGLE_OFFPAGE)
    //    {
    //        toggleOffPageAt(mouseEvent->scenePos());
    //    }
    //    else if (getMode() == MODE_LABEL)
    //    {
    //        createNoteAt(mouseEvent->scenePos());
    //    }
    //}
    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::mousePressEvent()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::mousePressEvent(QGraphicsSceneMouseEvent *mouseEvent)
    {
        lastMousePress_ = mouseEvent->button();

        if (mouseEvent->button() != Qt::LeftButton)
        {
            endInteraction();

            if (getMode() == MODE_SELECT && mouseEvent->button() == Qt::RightButton)
            {
                setInteractionMode(CONTEXT_MENU);
            }

            setMode(MODE_SELECT);
            return;
        }

        if (getMode() == MODE_SELECT)
        {
            if (mouseEvent->modifiers() & Qt::AltModifier)
            {
                beginComponentReplaceDrag(mouseEvent->scenePos());
                return;
            }

            QGraphicsItem* clickTarget = resolveClickSelectionTarget(mouseEvent->scenePos());
            bool additiveSelection = mouseEvent->modifiers().testFlag(Qt::ControlModifier);

            if (additiveSelection)
            {
                // Controlled additive selection path. Qt implicit multi-selection is not relied on.
                applyAdditiveClickSelection(clickTarget);
                mouseEvent->accept();
                return;
            }

            // Raw endpoint helper selection is fully controlled here.
            // Interface roots must stay on the normal item-selection path.
            bool clickTargetIsInterfaceRoot =
                dynamic_cast<HierarchicalBusInterfaceItemEx*>(clickTarget) != 0 ||
                dynamic_cast<ActiveBusInterfaceItemEx*>(clickTarget) != 0 ||
                dynamic_cast<HierarchicalPortItemEx*>(clickTarget) != 0 ||
                dynamic_cast<ActivePortItemEx*>(clickTarget) != 0;

            // Raw endpoint helper AND interface-root selection are fully controlled here.
            // Qt native selection path must not be used for interface roots, otherwise
            // offpage/counterpart selection may win.
            if ((dynamic_cast<ConnectionEndpointEx*>(clickTarget) != 0 && !clickTargetIsInterfaceRoot) ||
                clickTargetIsInterfaceRoot)
            {
                applyClickSelectionIfChanged(clickTarget);
                mouseEvent->accept();
                return;
            }

            // Empty scene press must go through Qt so that drag-box selection can start.
            if (clickTarget == 0)
            {
                QGraphicsScene::mousePressEvent(mouseEvent);
                return;
            }

            // Component / connection keep existing Qt interaction path first.
            QGraphicsScene::mousePressEvent(mouseEvent);

            // Re-assert controlled single selection only if Qt changed it away
            // or did not produce the locked target.
            applyClickSelectionIfChanged(clickTarget);

            if (singleSelection())
            {
                QGraphicsItem* selectedItem = selectedItems().first();
                QGraphicsView* firstView = views().isEmpty() ? 0 : views().first();

                if (selectedItem != 0 && firstView != 0)
                {
                    QRectF itemRectangle = selectedItem->sceneBoundingRect();
                    QRectF viewScene = firstView->mapToScene(firstView->rect()).boundingRect();

                    if (itemRectangle.right() > viewScene.right())
                    {
                        lastSelectedItemIsAtRightEdge_ = true;
                    }
                }
            }

            return;
        }
        else if (getMode() == MODE_CONNECT)
        {
            if (mouseEvent->modifiers() & Qt::ShiftModifier)
            {
                setInteractionMode(OFFPAGE);
            }
            else
            {
                setInteractionMode(NORMAL);
            }

            connectAt(mouseEvent->scenePos());
        }
        else if (getMode() == MODE_INTERFACE)
        {
            addInterfaceAt(mouseEvent->scenePos());
        }
        else if (getMode() == MODE_DRAFT)
        {
            draftAt(mouseEvent->scenePos());
        }
        else if (getMode() == MODE_TOGGLE_OFFPAGE)
        {
            toggleOffPageAt(mouseEvent->scenePos());
        }
        else if (getMode() == MODE_LABEL)
        {
            createNoteAt(mouseEvent->scenePos());
        }
    }

    // Changed: 17.11.2026 — Do not call ensureMovedItemVisibility from a mouse
    // move that QGraphicsView replayed while ensureVisible was scrolling.
    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::mouseMoveEvent()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::mouseMoveEvent(QGraphicsSceneMouseEvent* mouseEvent)
    {
        clickedPosition_ = QCursor::pos();

        if (getMode() == MODE_CONNECT || getMode() == MODE_TOGGLE_OFFPAGE)
        {
            updateConnectionDisplay(mouseEvent->scenePos());
            return;
        }
        else if (inReplaceMode())
        {
            updateComponentReplaceDragCursor(mouseEvent->scenePos());
            return;
        }
        else if (inAssociationMode())
        {
            updateAssociationCursor(mouseEvent->scenePos());
            updateAssociationLineDraw(mouseEvent->scenePos());
            return;
        }

        if (getMode() == MODE_SELECT)
        {
            QGraphicsItem* authorityPrimary = primarySelectionItemByAuthority();

            bool controlledEndpointSelection =
                dynamic_cast<ConnectionEndpointEx*>(authorityPrimary) != 0;

            bool controlledInterfaceRootSelection =
                dynamic_cast<HierarchicalBusInterfaceItemEx*>(authorityPrimary) != 0 ||
                dynamic_cast<ActiveBusInterfaceItemEx*>(authorityPrimary) != 0 ||
                dynamic_cast<HierarchicalPortItemEx*>(authorityPrimary) != 0 ||
                dynamic_cast<ActivePortItemEx*>(authorityPrimary) != 0;

            // IMPORTANT:
            // Endpoint/helper and interface-root clicks are handled through the
            // controlled selection path. Do not let Qt native move processing
            // re-enter during left-button hold, otherwise connection visual state
            // can drift (wire color flicker / selection-state mutation).
            if (lastMousePress_ == Qt::LeftButton &&
                (controlledEndpointSelection || controlledInterfaceRootSelection))
            {
                return;
            }

            // Changed: 17.11.2026 — Hold _EnsuringMovedItemVisibility across
            // ensureVisible. scrollContentsBy replays this mouse move, and a
            // nested call must still move the item without scrolling again.
            if (singleSelection() && lastMousePress_ == Qt::LeftButton && !_EnsuringMovedItemVisibility)
            {
                _EnsuringMovedItemVisibility = true;
                ensureMovedItemVisibility(mouseEvent);
                _EnsuringMovedItemVisibility = false;
            }

            QGraphicsScene::mouseMoveEvent(mouseEvent);
            return;
        }
    }

    // Changed: 17.11.2026 — Shrink a wide item around the cursor the same way a
    // tall item is already shrunk, so ensureVisible does not scroll both edges.
    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::getMovedItemRectangle()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::ensureMovedItemVisibility(QGraphicsSceneMouseEvent* mouseEvent)
    {
        QGraphicsItem* selectedItem = selectedItems().first();
        QGraphicsView* firstView = views().first();
        if (selectedItem && firstView)
        {
            QRectF itemRectangle = selectedItem->sceneBoundingRect();
            QRectF viewScene = firstView->mapToScene(firstView->rect()).boundingRect();
            if (itemRectangle.height() > viewScene.height())
            {
                QPointF mousePosition = mouseEvent->scenePos();
                qreal newY = mousePosition.y();
                qreal newHeight = viewScene.height() / 2;

                qreal availableAbove = mousePosition.y() - itemRectangle.y();
                if (availableAbove >= newHeight / 2)
                {
                    newY = newY - newHeight / 2;
                }
                else
                {
                    newY = newY - availableAbove;
                }

                itemRectangle.setY(newY);
                itemRectangle.setHeight(newHeight);
            }

            // Changed: 17.11.2026 — A wire wider than the view makes both
            // ensureVisible horizontal branches true. Track half the view
            // around the cursor so the scrollbar can settle.
            if (itemRectangle.width() > viewScene.width())
            {
                QPointF mousePosition = mouseEvent->scenePos();
                qreal newX = mousePosition.x();
                qreal newWidth = viewScene.width() / 2;

                qreal availableLeft = mousePosition.x() - itemRectangle.x();
                if (availableLeft >= newWidth / 2)
                {
                    newX = newX - newWidth / 2;
                }
                else
                {
                    newX = newX - availableLeft;
                }

                itemRectangle.setX(newX);
                itemRectangle.setWidth(newWidth);
            }

            int sideMargin = 50;

            if (lastSelectedItemIsAtRightEdge_)
            {
                sideMargin = -50;
            }

            firstView->ensureVisible(itemRectangle, sideMargin);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::mouseReleaseEvent()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::mouseReleaseEvent(QGraphicsSceneMouseEvent *mouseEvent)
    {
        if (inReplaceMode())
        {
            endComponentReplaceDrag(mouseEvent->scenePos());
        }
        else if (canEndAssociation())
        {
            endAssociation(mouseEvent->scenePos());
            return;
        }

        if (getMode() == MODE_SELECT &&
            lastMousePress_ == Qt::LeftButton &&
            mouseEvent->modifiers().testFlag(Qt::ControlModifier))
        {
            lastMousePress_ = Qt::NoButton;
            lastSelectedItemIsAtRightEdge_ = false;
            return;
        }

        if (getMode() == MODE_SELECT)
        {
            QGraphicsItem* pressTarget =
                resolveClickSelectionTarget(mouseEvent->buttonDownScenePos(Qt::LeftButton));
            QGraphicsItem* releaseTarget =
                resolveClickSelectionTarget(mouseEvent->scenePos());

            bool pressWasControlledEndpoint =
                dynamic_cast<ConnectionEndpointEx*>(pressTarget) != 0;

            bool pressWasControlledInterfaceRoot =
                dynamic_cast<HierarchicalBusInterfaceItemEx*>(pressTarget) != 0 ||
                dynamic_cast<ActiveBusInterfaceItemEx*>(pressTarget) != 0 ||
                dynamic_cast<HierarchicalPortItemEx*>(pressTarget) != 0 ||
                dynamic_cast<ActivePortItemEx*>(pressTarget) != 0;

            bool releaseStillSameControlledTarget =
                pressTarget != 0 &&
                pressTarget == releaseTarget &&
                (pressWasControlledEndpoint || pressWasControlledInterfaceRoot);

            if (lastMousePress_ == Qt::LeftButton && releaseStillSameControlledTarget)
            {
                setLastSelectionWasSelectAll(false);
                commitSelection();

                lastMousePress_ = Qt::NoButton;
                lastSelectedItemIsAtRightEdge_ = false;
                return;
            }
        }

        QGraphicsScene::mouseReleaseEvent(mouseEvent);

        if (getMode() == MODE_SELECT)
        {
            QGraphicsItem* pressTarget =
                resolveClickSelectionTarget(mouseEvent->buttonDownScenePos(Qt::LeftButton));
            QGraphicsItem* releaseTarget =
                resolveClickSelectionTarget(mouseEvent->scenePos());

            QList<QGraphicsItem*> normalized =
                normalizeBulkSelectionItems(QGraphicsScene::selectedItems());

            bool emptyClick =
                (pressTarget == 0 && releaseTarget == 0);

            // IMPORTANT:
            // Empty-scene click must clear selection BEFORE reusing Qt selectedItems().
            // Otherwise previous controlled interface/endpoint selection gets resurrected.
            if (emptyClick)
            {
                QRectF dragRect(mouseEvent->buttonDownScenePos(Qt::LeftButton), mouseEvent->scenePos());
                dragRect = dragRect.normalized();

                bool looksLikeRubberBand =
                    dragRect.width() > 3.0 || dragRect.height() > 3.0;

                if (!looksLikeRubberBand)
                {
                    clearSelectionByAuthority();
                    setLastSelectionWasSelectAll(false);
                    commitSelection();

                    lastMousePress_ = Qt::NoButton;
                    lastSelectedItemIsAtRightEdge_ = false;
                    return;
                }
            }

            if (!normalized.isEmpty())
            {
                setSelectionByAuthority(normalized);
                setLastSelectionWasSelectAll(false);
                commitSelection();
            }
            else
            {
                if (releaseTarget != 0)
                {
                    setSelectionByAuthority(releaseTarget);
                }
                else
                {
                    clearSelectionByAuthority();
                }

                setLastSelectionWasSelectAll(false);
                commitSelection();
            }

            lastMousePress_ = Qt::NoButton;
            lastSelectedItemIsAtRightEdge_ = false;
            return;
        }

        lastMousePress_ = Qt::NoButton;
        lastSelectedItemIsAtRightEdge_ = false;
    }

    //-----------------------------------------------------------------------------
    // Function: keyReleaseEvent()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::keyReleaseEvent(QKeyEvent *event)
    {
        // Check if the user ended the off-page connection mode.
        if ((event->key() == Qt::Key_Shift) && inOffPageMode())
        {
            if (hasConnectionStartingPoint() &&
                connectionStartPoint_->getConnections().size() == 0 &&
                connectionStartPoint_->type() == offpageConnectorType())
            {
                connectionStartPoint_->hide();
            }

            endConnect();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::endConnect()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::endConnect()
    {
        // Discard the connection that was being drawn.
        discardConnection();

        // Disable highlights from all end points.
        disableHighlights();

        // Disable off-page mode.
        setInteractionMode(NORMAL);
    }

    //-----------------------------------------------------------------------------
    // Function: dragMoveEvent()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::dragMoveEvent(QGraphicsSceneDragDropEvent * event)
    {
        updateDropAction(event);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::createContextMenu()
    //-----------------------------------------------------------------------------
    QMenu* ComponentDesignDiagramEx::createContextMenu(QPointF const& pos)
    {
        QMenu* menu = 0;

        if (contextMenuEnabled())
        {
            QGraphicsItem* clickedItem = getBaseItemOf(itemAt(pos, QTransform()));
            QGraphicsItem* authorityItem = normalizeSelectionAuthorityItem(clickedItem);

            bool selectionChanged = false;

            if (authorityItem != 0)
            {
                if (!isSelectedByAuthority(authorityItem))
                {
                    setSelectionByAuthority(authorityItem);
                    selectionChanged = true;
                }
            }
            else if (hasSelectionByAuthority())
            {
                clearSelectionByAuthority();
                selectionChanged = true;
            }

            if (selectionChanged)
            {
                commitSelection();
            }
            else
            {
                prepareContextMenuActions();
            }

            menu = new QMenu(getParent());
            menu->addAction(&selectAllAction_);
            menu->addSeparator();
            menu->addAction(&addAction_);
            menu->addAction(&openComponentAction_);
            menu->addMenu(&openDesignMenu_);
            menu->addSeparator();

            if (addAutoConnectorActionToContextMenu())
            {
                menu->addAction(&openAutoConnector_);
            }

            menu->addSeparator();
            menu->addAction(&copyAction_);
            menu->addAction(&pasteAction_);
            menu->addAction(&deleteAction_);

            openAutoConnector_.setText("Connect to ...");
        }

        return menu;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::addAutoConnectorActionToContextMenu()
    //-----------------------------------------------------------------------------
    bool ComponentDesignDiagramEx::addAutoConnectorActionToContextMenu() const
    {
        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::updateOpenDesignMenuFor()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::updateOpenDesignMenuFor(ComponentItemEx* compItem)
    {
        QString activeViewName = getActiveViewOf(compItem);
        QStringList views = hierarchicalViewsOf(compItem);

        foreach(QString viewName, views)
        {
            QString actionText = viewName;
            if (viewName == activeViewName)
            {
                actionText.append(" ");
                actionText.append(tr("(active)"));
            }
            QAction* action = openDesignMenu_.addAction(actionText);
            action->setData(viewName);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::setupAutoconnectText()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::setupAutoconnectText(ComponentItemEx* componentItem)
    {
        if (openAutoConnector_.isEnabled())
        {
            QString targetName = "";
            QList<QGraphicsItem*> authoritySelection = selectionItemsByAuthority();

            if (authoritySelection.count() == 1)
            {
                targetName = getEditedComponent()->getVlnv().getName();
            }
            else
            {
                ComponentItemEx* connectionTarget = 0;

                if (authoritySelection.first() == componentItem)
                {
                    connectionTarget = dynamic_cast<ComponentItemEx*>(authoritySelection.last());
                }
                else
                {
                    connectionTarget = dynamic_cast<ComponentItemEx*>(authoritySelection.first());
                }

                if (connectionTarget)
                {
                    targetName = connectionTarget->displayName();
                    if (targetName.isEmpty())
                    {
                        targetName = connectionTarget->name();
                    }
                }
            }

            QString actionText = openAutoConnector_.text();
            actionText.replace("...", targetName);
            openAutoConnector_.setText(actionText);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::prepareContextMenuActions()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::prepareContextMenuActions()
    {
        addAction_.setEnabled(addToLibraryActionEnabled());
        openComponentAction_.setEnabled(openComponentActionEnabled());

        openDesignMenu_.clear();
        openDesignMenu_.setEnabled(openDesignEnabled());
        openAutoConnector_.setEnabled(autoConnectorEnabled());
        copyAction_.setEnabled(copyActionEnabled());
        pasteAction_.setEnabled(pasteActionEnabled());
        deleteAction_.setEnabled(deleteActionEnabled());
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::addToLibraryActionEnabled()
    //-----------------------------------------------------------------------------
    bool ComponentDesignDiagramEx::addToLibraryActionEnabled() const
    {
        return singleSelectionByAuthority() && draftSelected();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::deleteActionEnabled()
    //-----------------------------------------------------------------------------
    bool ComponentDesignDiagramEx::deleteActionEnabled() const
    {
        return hasSelectionByAuthority() && selectedItemIsCorrectType();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::openDesignEnabled()
    //-----------------------------------------------------------------------------
    bool ComponentDesignDiagramEx::openDesignEnabled() const
    {
        QList<QGraphicsItem*> authoritySelection = selectionItemsByAuthority();

        return authoritySelection.count() == 1 &&
            !draftSelected() &&
            isHierarchicalComponent(authoritySelection.first());
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::autoConnectorEnabled()
    //-----------------------------------------------------------------------------
    bool ComponentDesignDiagramEx::autoConnectorEnabled() const
    {
        QList<QGraphicsItem*> authoritySelection = selectionItemsByAuthority();
        int itemCount = authoritySelection.count();

        return (itemCount == 1 || itemCount == 2) &&
            authoritySelection.first()->type() == componentType() &&
            authoritySelection.last()->type() == componentType();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::draftSelected()
    //-----------------------------------------------------------------------------
    bool ComponentDesignDiagramEx::draftSelected() const
    {
        QList<QGraphicsItem*> authoritySelection = selectionItemsByAuthority();

        return !authoritySelection.isEmpty() &&
            authoritySelection.first()->type() == componentType() &&
            !dynamic_cast<ComponentItemEx*>(authoritySelection.first())->componentModel()->getVlnv().isValid();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::openComponentItem()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::openComponentItem(ComponentItemEx* comp)
    {
        QStringList hierViews = hierarchicalViewsOf(comp);

        // if configuration is used and it contains an active view for the instance

        if (!getActiveViewOf(comp).isEmpty())
        {
            openComponentByActiveView(comp);
        }
        // If the component does not contain any hierarchical views, open the component editor.
        else if (hierViews.size() == 0)
        {
            if (comp->componentModel()->hasViews())
            {
                emit noticeMessage(tr("No active view was selected for instance %1, "
                    "opening component editor.").arg(comp->name()));
            }

            openInComponentEditor(comp);
        }
        // Open the first design if there is one or multiple hierarchical view.
        else
        {
            emit noticeMessage(tr("No active view was selected for instance %1, "
                "opening the only hierarchical view of the component.").arg(comp->name()));

            openDesignForComponent(comp, hierViews.first());
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::openInComponentEditor()
    // Changed: 12.10.2026 — Project Design ownership emits signalOpenComponent_ProjectDesign.
    // The other project handler emits signalOpenComponent_ProjectLibrary.
    // Changed: 12.10.2026 — Global Library emits AwmSignal::signalOpenComponent_GlobalLibrary.
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::openInComponentEditor(ComponentItemEx* comp)
    {
        const VLNV vlnv = comp->componentModel()->getVlnv();
        AL_KactusAPI::LibraryInterface* owner = getInterface(vlnv);

        if (owner != nullptr
            && owner->contains(vlnv)
            && owner->getDocumentType(vlnv) == VLNV::COMPONENT
            && owner->getType() != QStringLiteral("Library"))
        {
            if (owner == getDesignInterface())
            {
                emit AwmSignal::GetInst()->signalOpenComponent_ProjectDesign(vlnv);
            }
            else
            {
                emit AwmSignal::GetInst()->signalOpenComponent_ProjectLibrary(vlnv);
            }
            return;
        }

        emit AwmSignal::GetInst()->signalOpenComponent_GlobalLibrary(vlnv);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::getActiveViewOf()
    //-----------------------------------------------------------------------------
    QString ComponentDesignDiagramEx::getActiveViewOf(ComponentItemEx* compItem) const
    {
        QString activeViewName;

        QSharedPointer <AL_IPXACTModels::DesignConfiguration > designConf = getDesignConfiguration();
        if (designConf && designConf->hasActiveView(compItem->name()))
        {
            activeViewName = designConf->getActiveView(compItem->name());
        }

        return activeViewName;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::getActiveViewForEndPoint()
    //-----------------------------------------------------------------------------
    QString ComponentDesignDiagramEx::getActiveViewForEndPoint(ConnectionEndpointEx* endPoint) const
    {
        if (endPoint->isHierarchical())
        {
            return getTopView();
        }
        else
        {
            return getActiveViewOf(endPoint->encompassingComp());
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::contextMenuPosition()
    //-----------------------------------------------------------------------------
    QPoint ComponentDesignDiagramEx::contextMenuPosition() const
    {
        return getParent()->mapFromGlobal(clickedPosition_);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::findSceneMappedCursorPosition()
    //-----------------------------------------------------------------------------
    QPointF ComponentDesignDiagramEx::findCursorPositionMappedToScene()
    {
        return views().first()->mapToScene(contextMenuPosition());
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::setupActions()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::setupActions()
    {
        getParent()->addAction(&selectAllAction_);
        selectAllAction_.setShortcut(QKeySequence::SelectAll);
        selectAllAction_.setShortcutContext(Qt::WidgetWithChildrenShortcut);
        // connect(&selectAllAction_, SIGNAL(triggered()),this, SLOT(selectAll()), Qt::UniqueConnection);
        connect(&selectAllAction_, SIGNAL(triggered()), this, SLOT(onSelectAllTriggered()), Qt::UniqueConnection);

        getParent()->addAction(&copyAction_);
        copyAction_.setShortcut(QKeySequence::Copy);
        copyAction_.setShortcutContext(Qt::WidgetWithChildrenShortcut);
        connect(&copyAction_, SIGNAL(triggered()),this, SLOT(onCopyAction()), Qt::UniqueConnection);

        getParent()->addAction(&pasteAction_);
        pasteAction_.setShortcut(QKeySequence::Paste);
        pasteAction_.setShortcutContext(Qt::WidgetWithChildrenShortcut);
        connect(&pasteAction_, SIGNAL(triggered()),this, SLOT(onPasteAction()), Qt::UniqueConnection);

        getParent()->addAction(&addAction_);
        connect(&addAction_, SIGNAL(triggered()), this, SLOT(onAddToLibraryAction()), Qt::UniqueConnection);

        getParent()->addAction(&openComponentAction_);
        connect(&openComponentAction_, SIGNAL(triggered()), this, SLOT(onOpenComponentAction()), Qt::UniqueConnection);

        getParent()->addAction(&deleteAction_);
        deleteAction_.setShortcut(QKeySequence::Delete);
        deleteAction_.setShortcutContext(Qt::WidgetWithChildrenShortcut);
        connect(&deleteAction_, SIGNAL(triggered()), this, SIGNAL(deleteSelectedItems()), Qt::UniqueConnection);

        connect(&openDesignMenu_, SIGNAL(triggered(QAction*)),
            this, SLOT(onOpenDesignAction(QAction*)), Qt::UniqueConnection);

        connect(&openAutoConnector_, SIGNAL(triggered()), this, SLOT(onOpenAutoConnector()), Qt::AutoConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: destroyConnections()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::destroyConnections()
    {
        QList<GraphicsConnectionEx*> connectionList;
        foreach (QGraphicsItem* item, items())
        {
            if (item)
            {
                GraphicsConnectionEx* graphicsConnection = dynamic_cast<GraphicsConnectionEx*>(item);
                if (graphicsConnection)
                {
                    connectionList.append(graphicsConnection);
                }
            }
        }

        if (!connectionList.isEmpty())
        {
            foreach (GraphicsConnectionEx* graphicsConnection, connectionList)
            {
                removeItem(graphicsConnection);
                delete graphicsConnection;
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::connectAt()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::connectAt(QPointF const& cursorPosition)
    {
        // No items are selected in connect mode. Commit the empty selection state
        // immediately so selection authority, interaction visuals and action
        // enablement are kept in sync.
        clearSelection();
        commitSelection();

        if (!creatingConnection())
        {
            setConnectionStartingPoint(cursorPosition);

            if (hasConnectionStartingPoint())
            {
                beginCreateConnection(cursorPosition);
            }
        }
        else
        {
            endConnectionTo(cursorPosition);

            // In off page mode immediately continue with a new connection.
            if (inOffPageMode() && hasConnectionStartingPoint())
            {
                beginCreateConnection(cursorPosition);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::creatingConnection()
    //-----------------------------------------------------------------------------
    bool ComponentDesignDiagramEx::creatingConnection() const
    {
        return tempConnection_ != 0;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::setConnectionStartingPoint()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::setConnectionStartingPoint(QPointF const& cursorPosition)
    {
        // No need to change the starting point in off page mode.
        if (inOffPageMode() && connectionStartPoint_ != 0)
        {
            return;
        }

        // Try to snap to a connection end point.
        ConnectionEndpointEx* endpoint = DiagramUtil::snapToItem<ConnectionEndpointEx>(cursorPosition, this, GridSize);

        if (endpoint == 0 || !endpoint->isVisible())
        {
            connectionStartPoint_ = 0;
            return;
        }

        if (inOffPageMode())
        {
            clearHighlightedEndpoint();

            if (endpoint->type() != offpageConnectorType())
            {
                endpoint = endpoint->getOffPageConnector();
                endpoint->show();
            }
        }

        connectionStartPoint_ = endpoint;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::hasConnectionStartingPoint()
    //-----------------------------------------------------------------------------
    bool ComponentDesignDiagramEx::hasConnectionStartingPoint() const
    {
        return connectionStartPoint_ != 0;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::beginCreateConnection()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::beginCreateConnection(QPointF const& startingPoint)
    {
        Q_ASSERT(connectionStartPoint_ != 0);

        // Create the connection.
        tempConnection_ = createConnection(connectionStartPoint_, snapPointToGrid(startingPoint));

        addItem(tempConnection_);

        // Determine all potential end points to which the starting end point could be connected
        // and highlight them.
        highlightConnectableEndpoints();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::highlightConnectableEndpoints()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::highlightConnectableEndpoints()
    {
        foreach(QGraphicsItem* item, items())
        {
            ConnectionEndpointEx* endpoint = dynamic_cast<ConnectionEndpointEx*>(item);

            if (isPossibleEndpointForCurrentConnection(endpoint))
            {
                endpoint->setHighlight(ConnectionEndpointEx::HIGHLIGHT_ALLOWED);
                tempPotentialEndingEndPoints_.append(endpoint);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::isPossibleEndpointForCurrentConnection()
    //-----------------------------------------------------------------------------
    bool ComponentDesignDiagramEx::isPossibleEndpointForCurrentConnection(ConnectionEndpointEx* endpoint)
    {
        return endpoint != 0 && endpoint->isVisible() && endpoint != connectionStartPoint_ &&
            endpoint->getOffPageConnector() != connectionStartPoint_ &&
            endpoint->canConnect(connectionStartPoint_) && connectionStartPoint_->canConnect(endpoint);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::endConnectionTo()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::endConnectionTo(QPointF const& point)
    {
        // Disable highlights from all potential end points.
        clearPotentialEndpoints();

        ConnectionEndpointEx* endpoint = DiagramUtil::snapToItem<ConnectionEndpointEx>(point, this, GridSize);

        // Check if there is an end point close enough to the cursor and the
        // end points can be connected together.
        if (isPossibleEndpointForCurrentConnection(endpoint))
        {
            // Check if the connection should be converted to an off-page connection.
            bool firstOffPage = connectionStartPoint_->type() == offpageConnectorType();
            bool secondOffPage = endpoint->type() == offpageConnectorType();

            if (inOffPageMode() ||
                ((firstOffPage || secondOffPage) && connectionStartPoint_->type() != endpoint->type()))
            {
                if (!firstOffPage)
                {
                    connectionStartPoint_ = connectionStartPoint_->getOffPageConnector();
                }

                if (!secondOffPage)
                {
                    endpoint = endpoint->getOffPageConnector();
                }

                discardConnection();

                GraphicsConnectionEx* newTempConnection = createConnection(connectionStartPoint_, endpoint);

                addItem(newTempConnection);
                tempConnection_ = newTempConnection;
            }

            if (tempConnection_->endpoint1()->canConnect(tempConnection_->endpoint2()) &&
                tempConnection_->endpoint2()->canConnect(tempConnection_->endpoint1()))
            {
                QSharedPointer<QUndoCommand> cmd = createAddCommandForConnection(tempConnection_);
                cmd->redo();

                tempConnection_->fixOverlap();
                if (tempConnection_->endpoint1() && tempConnection_->endpoint2())
                {
                    getEditProvider()->addCommand(cmd);
                }
                else
                {
                    discardConnection();
                    connectionStartPoint_ = 0;
                }
                tempConnection_ = 0;
            }
            else
            {
                discardConnection();
                connectionStartPoint_ = 0;
            }

            if (!inOffPageMode())
            {
                connectionStartPoint_ = 0;
            }

        }
        // Delete the temporary connection.
        else
        {
            discardConnection();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::hasConnectionEndingPoint()
    //-----------------------------------------------------------------------------
    bool ComponentDesignDiagramEx::hasConnectionEndingPoint() const
    {
        return connectionEndPoint_ != 0;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::discardConnection()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::discardConnection()
    {
        if (tempConnection_)
        {
            removeItem(tempConnection_);
            delete tempConnection_;
            tempConnection_ = 0;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::disableHighlights()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::disableHighlights()
    {
        // If the starting point is set, disable highlight from it too.
        if (connectionStartPoint_ != 0)
        {
            connectionStartPoint_->setHighlight(ConnectionEndpointEx::HIGHLIGHT_OFF);
            connectionStartPoint_ = 0;
        }

        clearHighlightedEndpoint();

        clearPotentialEndpoints();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::clearHighlightedEndPoint()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::clearHighlightedEndpoint()
    {
        if (hasConnectionEndingPoint())
        {
            connectionEndPoint_->setHighlight(ConnectionEndpointEx::HIGHLIGHT_OFF);
            connectionEndPoint_ = 0;
        }
    }
    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::clearPotentialEndpoints()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::clearPotentialEndpoints()
    {
        foreach (ConnectionEndpointEx* endpoint, tempPotentialEndingEndPoints_)
        {
            endpoint->setHighlight(ConnectionEndpointEx::HIGHLIGHT_OFF);
        }
        tempPotentialEndingEndPoints_.clear();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::addInterfaceAt()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::addInterfaceAt(QPointF const& position)
    {
        addTopLevelInterface(position);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::toggleOffPageAt()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::toggleOffPageAt(QPointF const& position)
    {
        // Try to snap to a connection end point.
        ConnectionEndpointEx* endpoint = DiagramUtil::snapToItem<ConnectionEndpointEx>(position, this, GridSize);

        QSharedPointer<QUndoCommand> cmd(new QUndoCommand());

        if (endpoint != 0 && endpoint->isVisible())
        {
            QList<GraphicsConnectionEx*> connections = endpoint->getConnections();
            if (connections.size() > 0)
            {
                hideOffPageConnections();

                foreach (GraphicsConnectionEx* conn, connections)
                {
                    toggleConnectionStyle(conn, cmd.data());
                }
            }
        }
        else
        {
            QGraphicsItem* item = itemAt(position, QTransform());

            GraphicsConnectionEx* connection = dynamic_cast<GraphicsConnectionEx*>(item);
            if (connection)
            {
                toggleConnectionStyle(connection, cmd.data());
            }
        }

        if (cmd->childCount() > 0)
        {
            getEditProvider()->addCommand(cmd);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: toggleConnectionStyle()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::toggleConnectionStyle(GraphicsConnectionEx* conn, QUndoCommand* parentCmd)
    {
        Q_ASSERT(parentCmd != 0);
        emit clearItemSelection();

        conn->toggleOffPage();

        // TODO New Design widget Command
        new ConnectionToggleOffPageCommandEx(conn, parentCmd);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::hideOffPageConnections()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::hideOffPageConnections()
    {
        foreach (QGraphicsItem* item, items())
        {
            GraphicsConnectionEx* connection = dynamic_cast<GraphicsConnectionEx*>(item);

            if (connection && connection->endpoint1() && connection->endpoint1()->type() == offpageConnectorType())
            {
                connection->hide();
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::beginComponentReplaceDrag()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::beginComponentReplaceDrag(QPointF const& startpoint)
    {
        ComponentItemEx* sourceComp = getTopmostComponent(startpoint);

        if (sourceComp)
        {
            sourceComp_ = sourceComp;
            QApplication::setOverrideCursor(Qt::ForbiddenCursor);
            setInteractionMode(REPLACE);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::updateComponentReplaceDragCursor()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::updateComponentReplaceDragCursor(QPointF const& cursorPosition)
    {
        if (canReplaceComponentAtPosition(cursorPosition))
        {
            QApplication::changeOverrideCursor(Qt::ClosedHandCursor);
        }
        else
        {
            QApplication::changeOverrideCursor(Qt::ForbiddenCursor);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::canReplaceComponentAtPosition()
    //-----------------------------------------------------------------------------
    bool ComponentDesignDiagramEx::canReplaceComponentAtPosition(QPointF const& cursorPosition)
    {
        if (sourceComp_ == 0)
        {
            return false;
        }

        ComponentItemEx* destComp = getTopmostComponent(cursorPosition);

        if (destComp == 0)
        {
            return false;
        }

        if (destComp == sourceComp_)
        {
            return false;
        }

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::endComponentReplaceDrag()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::endComponentReplaceDrag(QPointF const& endpoint)
    {
        setInteractionMode(NORMAL);
        QApplication::restoreOverrideCursor();

        if (canReplaceComponentAtPosition(endpoint))
        {
            ComponentItemEx* destinationComponent = getTopmostComponent(endpoint);
            if (destinationComponent == 0 || destinationComponent == sourceComp_)
            {
                return;
            }

            replace(destinationComponent, sourceComp_);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::updateConnectionDisplay()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::updateConnectionDisplay(QPointF const& cursorPosition)
    {
        if (creatingConnection())
        {
            highlightPotentialEndpointUnderCursor(cursorPosition);
            updateConnectionDraw(cursorPosition);
        }
        else
        {
            highlightEndpointUnderCursor(cursorPosition);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::updateConnectionDraw()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::updateConnectionDraw(QPointF const& cursorPosition)
    {
        Q_ASSERT(tempConnection_->route().size() != 0);

        GraphicsConnectionEx* updatedConnection = 0;

        if (hasConnectionEndingPoint())
        {
            updatedConnection = createConnection(connectionStartPoint_, connectionEndPoint_);
        }
        else
        {
            updatedConnection = createConnection(connectionStartPoint_, snapPointToGrid(cursorPosition));
        }

        discardConnection();

        addItem(updatedConnection);
        tempConnection_ = updatedConnection;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::highlightEndpointUnderCursor()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::highlightEndpointUnderCursor(QPointF const& cursorPosition)
    {
        clearHighlightedEndpoint();

        // Find out if there is an end point currently under the cursor.
        ConnectionEndpointEx* endpoint = DiagramUtil::snapToItem<ConnectionEndpointEx>(cursorPosition, this, GridSize);
        if (endpoint != 0 && endpoint->isVisible())
        {
            connectionEndPoint_ = endpoint;
            connectionEndPoint_->setHighlight(ConnectionEndpointEx::HIGHLIGHT_HOVER);

            if (connectionEndPoint_->type() == offpageConnectorType())
            {
                hideOffPageConnections();

                foreach (GraphicsConnectionEx* conn, connectionEndPoint_->getConnections())
                {
                    conn->show();
                }
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::updateConnectionHighlight()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::highlightPotentialEndpointUnderCursor(QPointF const& cursorPosition)
    {
        disableCurrentHighlight();

        // Find out if there is an end point currently under the cursor.
        ConnectionEndpointEx* endpoint = DiagramUtil::snapToItem<ConnectionEndpointEx>(cursorPosition, this, GridSize);
        if (endpoint != 0 && tempPotentialEndingEndPoints_.contains(endpoint))
        {
            // Highlight the end point.
            connectionEndPoint_ = endpoint;
            connectionEndPoint_->setHighlight(ConnectionEndpointEx::HIGHLIGHT_HOVER);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDesignDiagramEx::disableCurrentHighlight()
    //-----------------------------------------------------------------------------
    void ComponentDesignDiagramEx::disableCurrentHighlight()
    {
        if (hasConnectionEndingPoint())
        {
            if (hasConnectionStartingPoint() && connectionEndPoint_ != connectionStartPoint_ &&
                tempPotentialEndingEndPoints_.contains(connectionEndPoint_))
            {
                connectionEndPoint_->setHighlight(ConnectionEndpointEx::HIGHLIGHT_ALLOWED);
            }
            else
            {
                connectionEndPoint_->setHighlight(ConnectionEndpointEx::HIGHLIGHT_OFF);
            }

            connectionEndPoint_ = 0;
        }
    }
}