//-----------------------------------------------------------------------------
// File: HWDesignDiagram.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author:
// Date:
//
// Description:
// HWDesignDiagram is a graphical view to a design.
//-----------------------------------------------------------------------------

#pragma once



#include <UI/BuildOptionsH.h>

#include <IPXACTModels/generaldeclarations.h>

#include <IPXACTModels/Component/BusInterface.h>

#include <UI/Common/ComponentDesignDiagramEx.h>

#include <UI/HWDesign/AdHocEnabledEx.h>

#include <QMap>
#include <QVector>
#include <QSharedPointer>
#include <QUndoCommand>



class AbstractionDefinition;
class AdHocConnection;
class Component;
class ComponentInstance;
class ConnectionRoute;
class Design;
class DesignConfiguration;
//class HierConnection;
class HierInterface;
class Interconnection;
class InterfaceGraphicsData;
class Kactus2Placeholder;
class LibraryInterface;
class ListParameterFinder;
class MultipleParameterFinder;
class PortReference;
class VLNV;



namespace AL_UI
{
    class ActivePortItemEx;
    class ActiveBusInterfaceItemEx;
    class AdHocItemEx;
    class ComponentDesignDiagramEx;
    class ComponentItemEx;
    class ComponentItemAutoConnector;
    class ConnectionEndpointEx;
    class DesignDiagramResolverEx;
    class DesignWidgetEx;
    class GraphicsConnectionEx;
    class GenericEditProvider;
    class HierarchicalBusInterfaceItemEx;
    class HierarchicalPortItemEx;
    class HWComponentItemEx;
    class HWConnectionEx;
    class HWConnectionEndPointEx;
    class TopIoItemEx;

    //-----------------------------------------------------------------------------
    //! HWDesignDiagramEx is a graphical view to a design.
    //-----------------------------------------------------------------------------
    class HWDesignDiagramEx : public ComponentDesignDiagramEx
    {
        Q_OBJECT

    public:

        //-----------------------------------------------------------------------------
        //! Clipboard copy data for a single bus interface instance.
        //-----------------------------------------------------------------------------
        struct BusInterfaceCopyData
        {
            QSharedPointer<AL_IPXACTModels::Component> srcComponent;         //!< The origin component.
            QSharedPointer<AL_IPXACTModels::BusInterface> busInterface;      //!< The bus interface.
            ComponentItemEx* containingItem;                  //!< The containing component item.
            QPointF position;
            bool topLevelIf;                                //!< Top-level or bus port interface.

            /*!
            *  Constructor.
            */
            BusInterfaceCopyData()
                : srcComponent(),
                busInterface(),
                containingItem(),
                position(),
                topLevelIf()
            {
            }
        };

        //-----------------------------------------------------------------------------
        //! Clipboard copy data for a collection of copied bus interface instances.
        //-----------------------------------------------------------------------------
        struct BusInterfaceCollectionCopyData
        {
            QList<BusInterfaceCopyData> instances;

            /*!
            *  Constructor.
            */
            BusInterfaceCollectionCopyData()
                : instances()
            {
            }
        };


        //-----------------------------------------------------------------------------
        //! Clipboard copy data for a single component instance.
        //-----------------------------------------------------------------------------
        struct ComponentInstanceCopyData
        {
            QSharedPointer<AL_IPXACTModels::Component> component;            //!< The referenced component.
            QSharedPointer<AL_IPXACTModels::ComponentInstance> instance;

            ComponentInstanceCopyData()
                : component(),
                instance()
            {
            }
        };

        //-----------------------------------------------------------------------------
        //! Clipboard copy data for a collection of copied component instances.
        //-----------------------------------------------------------------------------
        struct ComponentCollectionCopyData
        {
            QList<ComponentInstanceCopyData> instances;

            /*!
             *  Constructor.
             */
            ComponentCollectionCopyData()
                : instances()
            {
            }
        };

         //-----------------------------------------------------------------------------
        //! Clipboard copy data for Top I/O layout + interfaces.
        //-----------------------------------------------------------------------------
        struct TopIoLayoutCopyData
        {
            QPointF position;
            QSizeF size;
            BusInterfaceCollectionCopyData interfaces;
            bool hasInterfaces;

            TopIoLayoutCopyData()
                : position(),
                  size(),
                  interfaces(),
                  hasInterfaces(false)
            {
            }
        };

        //-----------------------------------------------------------------------------
        //! Clipboard copy data for scene selection snapshot.
        //-----------------------------------------------------------------------------
        struct SceneSelectionSnapshotCopyData
        {
            struct ConnectionCopyData
            {
                QString startComponentRef;
                QString startInterfaceName;
                QString endComponentRef;
                QString endInterfaceName;

                bool startIsTopLevel;
                bool endIsTopLevel;
                bool startIsTopIo;
                bool endIsTopIo;

                ConnectionCopyData()
                    : startComponentRef(),
                      startInterfaceName(),
                      endComponentRef(),
                      endInterfaceName(),
                      startIsTopLevel(false),
                      endIsTopLevel(false),
                      startIsTopIo(false),
                      endIsTopIo(false)
                {
                }
            };

            ComponentCollectionCopyData components;
            BusInterfaceCollectionCopyData topLevelInterfaces;
            TopIoLayoutCopyData topIo;
            QList<ConnectionCopyData> connections;

            bool hasComponents;
            bool hasTopLevelInterfaces;
            bool hasTopIo;
            bool hasConnections;

            SceneSelectionSnapshotCopyData()
                : components(),
                  topLevelInterfaces(),
                  topIo(),
                  connections(),
                  hasComponents(false),
                  hasTopLevelInterfaces(false),
                  hasTopIo(false),
                  hasConnections(false)
            {
            }
        };

        struct SnapshotPasteContext
        {
            QMap<QString, QString> oldToNewComponentRef;

            SnapshotPasteContext()
                : oldToNewComponentRef()
            {
            }
        };

        //-----------------------------------------------------------------------------
        //! Clipboard copy data for Top I/O layout and contained interfaces.
        //-----------------------------------------------------------------------------
    //    struct TopIoLayoutCopyData
    //    {
    //        QPointF position;
    //        QSizeF size;
    //        BusInterfaceCollectionCopyData interfaces;

    //        TopIoLayoutCopyData()
    //            : position(),
    //              size(),
    //              interfaces()
    //        {
    //        }
    //    };

        //-----------------------------------------------------------------------------
        //! Clipboard copy data for mixed scene selection snapshot.
        //-----------------------------------------------------------------------------
        /*!
         *  The constructor.
         *
         *      @param [in] libraryInterface                                  Enables access to the library.
         *      @param [in] editProvider                        The edit provider.
         *      @param [in] designAndInstancesParameterFinder   Parameter finder for design parameter reference tree.
         *      @param [in] designParameterFinder               Parameter finder for design parameters.
         *      @param [in] parent                              Owner of this diagram.
         */
        HWDesignDiagramEx(AL_KactusAPI::LibraryInterface *designInterface,
                        AL_KactusAPI::LibraryInterface *libraryInterface,
                        QSharedPointer<IEditProvider> editProvider,
                        QSharedPointer<AL_KactusAPI::MultipleParameterFinder> designAndInstancesParameterFinder,
                        QSharedPointer<AL_KactusAPI::ListParameterFinder> designParameterFinder,
                        DesignWidgetEx* parent = 0);

        /*!
         *  The destructor.
         */
        virtual ~HWDesignDiagramEx();

        /*!
         *  Set the IP-XACT document that is viewed in HWDesignDiagramEx.
         */
        void loadDesign(QSharedPointer<AL_IPXACTModels::Design> design);

        /*!
         *  Get HWComponentItemEx that has the given instance name.
         */
        HWComponentItemEx* getComponentItem(QString const& instanceName);

        /*!
         *  Persist Top I/O position and size into Design vendor extension.
         */
        void persistTopIoSchematic();

        /*!
         *  Reflects the changes in the design to the top-level component.
         */
        virtual void updateHierComponent();

        /*!
         *  Instance components whose bus interface names differ from the open snapshot.
         *  Added: 24.10.2026
         *
         *      @return Components whose bus interface name lists changed.
         */
        virtual QList<QSharedPointer<AL_IPXACTModels::Component>> InstanceComponentsWithChangedBusInterfaces() const override;

        /*!
         *  Store the current bus interface names as the unchanged snapshot.
         *  Added: 24.10.2026
         *
         *      @param [in] component   Instance component model.
         */
        virtual void SetInstanceBusInterfaceSnapshot(QSharedPointer<AL_IPXACTModels::Component> const& component) override;

        /*!
         *  Called when a port's ad-hoc visibility has been changed.
         *
         *      @param [in] portName  The name of the port.
         *      @param [in] visible   The new ad-hoc visibility.
         */
        virtual void onAdHocVisibilityChanged(QString const& portName, bool visible);

        /*!
         *  Returns the ad-hoc port with the given name or null if not found.
         */
        virtual HWConnectionEndPointEx* getDiagramAdHocPort(QString const& portName);

    public slots:

        /*!
         *  Called when copy is selected from the context menu.
         */
        virtual void onCopyAction();

        /*!
         *  Called when paste is selected from the context menu.
         */
        virtual void onPasteAction();

        /*!
         *  Called when add to library is selected from the context menu.
         */
        virtual void onAddToLibraryAction();

        /*!
         *  Paste hierarchical interfaces.
         *
         *      @param [in] mimeData    The data containing the pasted items.
         */
        void pasteHierarchicalInterfaces(QMimeData const* mimeData);

        /*!
         *  Paste interfaces to a draft component.
         *
         *      @param [in] targetItem  The component item to paste interfaces into.
         */
        void pasteInterfacesToDraftComponent(HWComponentItemEx* targetItem);

        /*!
         *  Persist component schematic geometry from a scene item.
         *
         *      @param [in] item    The component item whose geometry is persisted.
         */
        void onComponentGeometryPersistenceRequested(ComponentItemEx* item);

    protected:

        /*!
         *  Opens a design for a given component.
         *
         *      @param [in] component   The component whose design to open.
         *      @param [in] viewName    The name of the view to open.
         */
        virtual void openDesignForComponent(ComponentItemEx* component, QString const& viewName) override;

        //! Handler for mouse double click events.
        void mouseDoubleClickEvent(QGraphicsSceneMouseEvent *mouseEvent);

        //! Handler for drag enter event.
        void dragEnterEvent(QGraphicsSceneDragDropEvent *event);

        //! Handler for drag leave event.
        void dragLeaveEvent(QGraphicsSceneDragDropEvent * event);

        //! Handler for drop event.
        void dropEvent(QGraphicsSceneDragDropEvent *event);

        /*!
         *  Set the interface VLNV at an end point.
         *
         *      @param [in] droppedVLNV     The selected VLNV.
         */
        void setInterfaceVLNVatEndpoint(AL_KactusAPI::LibraryInterface* libraryInterface, VLNV const& droppedVLNV);

        /*!
         *  Replace the component item at the selected position.
         *
         *      @param [in] position    The position of the replaced component item.
         *      @param [in] component   The component to replace the item at position.
         */
        void replaceComponentItemAtPositionWith(QPointF position, QSharedPointer<AL_IPXACTModels::Component> component);

        /*!
         *  Create a new component item.
         *
         *      @param [in] comp            The selected component.
         *      @param [in] instanceName    The name of the instance to create.
         *      @param [in] position        Position of the new component item.
         *      @param [in] parentCommand   Parent undo command for item creation.
         */
        HWComponentItemEx* createComponentItem(QSharedPointer<AL_IPXACTModels::Component> comp, QString const& instanceName,
            QPointF position, QUndoCommand* parentCommand);

        /*!
         *  Persist component position/size to instance-level awm:schematic.
         *
         *      @param [in] item    The component item to persist.
         */
        void persistComponentSchematic(ComponentItemEx* item);

        /*!
         *  Returns true if the given component rect intersects Top I/O area.
         *
         *      @param [in] sceneTopLeft   Proposed component top-left in scene coordinates.
         *      @param [in] itemSize       Component item size.
         */
        bool componentRectIntersectsTopIo(QPointF const& sceneTopLeft, QSizeF const& itemSize) const;

       /*!
        *  Returns a constrained scene position for an item.
        *  Adds HW-specific Top I/O exclusion on top of the base diagram constraint.
       */
        virtual QPointF constrainItemScenePosition(
                QGraphicsItem* item,
                QPointF const& sceneTopLeft,
                QSizeF const& itemSize) const override;

        /*!
         *  Returns the scene rect used as Top I/O placement exclusion zone.
         */
        QRectF topIoConstraintRect() const;

        /*!
         *  Resolve initial component position using schematic-first policy.
         *
         *      @param [in] instance    The component instance.
         *      @param [in] design      The design containing the instance.
         *
         *      @return Initial scene position for the component item.
         */
        QPointF resolveInitialComponentPos(QSharedPointer<AL_IPXACTModels::ComponentInstance> instance,
            QSharedPointer<AL_IPXACTModels::Design> design) const;

        /*!
         *  Resolve initial component size using schematic-first policy.
         *
         *      @param [in] instance    The component instance.
         *      @param [in] design      The design containing the instance.
         *
         *      @return Initial scene size for the component item.
         */
        QSizeF resolveInitialComponentSize(QSharedPointer<AL_IPXACTModels::ComponentInstance> instance,
            QSharedPointer<AL_IPXACTModels::Design> design) const;

        //! Updates the dropAction and highlight according to underlying element.
        virtual void updateDropAction(QGraphicsSceneDragDropEvent* event) override;

        /*!
         *  Checks if open component action should be enabled.
         *
         *      @return True, if action should be enabled, otherwise false.
         */
        virtual bool openComponentActionEnabled() const override;

        /*!
         *  Check if the selected items are of a type used in the HW design.
         *
         *      @return True, if the items are used in HW design, false otherwise.
         */
        virtual bool selectedItemIsCorrectType() const override;

        /*!
         *  Checks if the given item is a hierarchical component.
         *
         *      @param [in] item   The item to check.
         *
         *      @return True, if item is a hierarchical component, otherwise false.
         */
        virtual bool isHierarchicalComponent(QGraphicsItem* item) const override;

        /*!
         *  Checks if copy action should be enabled.
         *
         *      @return True, if action should be enabled, otherwise false.
         */
        virtual bool copyActionEnabled() const override;

        /*!
         *  Checks if paste action should be enabled.
         *
         *      @return True, if action should be enabled, otherwise false.
         */
        virtual bool pasteActionEnabled() const override;

        /*!
         *  Opens the given component according to the active view of the component.
         *
         *      @param [in] comp   The component to open.
         */
        void openComponentByActiveView(ComponentItemEx * comp);

       /*!
        *  Gets the names of hierarchical views of a component.
        *
        *      @param [in] component   The component whose hierarchical views to get.
        *
        *      @return The names of the hierarchical views.
        */
        virtual QStringList hierarchicalViewsOf(ComponentItemEx* component) const override;

        /*!
         *  Gets the graphics item type of the components in the diagram.
         *
         *      @return The type of the components.
         */
        virtual int componentType() const;

        /*!
         *  Gets the graphics item type of the off page connectors in the diagram.
         *
         *      @return The type of the components.
         */
        virtual int offpageConnectorType() const;

        /*!
         *  Gets the graphics item type of the connections in the diagram.
         *
         *      @return The type of the components.
         */
        virtual int connectionType() const;

        /*!
         *  Create an ad hoc interface item with the selected name.
         *
         *      @param [in] portName    The name of the new ad hoc interface item.
         *
         *      @return The created ad hoc interface item.
         */
        virtual AdHocItemEx* createAdhocItem(QString const& portName) override;

    private:
        VLNV designVLNV;

        // Disable copying.
        HWDesignDiagramEx(HWDesignDiagramEx const& rhs);
        HWDesignDiagramEx& operator=(HWDesignDiagramEx const& rhs);

        /*!
         *  Finds the design extension for a hierarchical bus interface item. If the extension does not exist,
         *  it is created.
         *
         *      @param [in] design              The design to search extensions in.
         *      @param [in] busInterfaceName    The name of the bus interface to search for.
         *
         *      @return The extension for hierarchical bus interface data.
         */
        QSharedPointer<AL_IPXACTModels::InterfaceGraphicsData> findOrCreateInterfaceExtensionGroup(QSharedPointer<AL_IPXACTModels::Design> design,
            QString const& busInterfaceName);

        /*!
         *  Called when an item has been selected in the diagram.
         *
         *      @param [in] newSelection The selected item.
         */
        virtual void onSelected(QGraphicsItem* newSelection);

        /*!
         *  Creates a connection between the given two endpoints.
         *
         *      @param [in] startPoint  The starting connection end point.
         *      @param [in] endPoint    The ending connection end point.
         *
         *      @return The created connection.
         */
        virtual GraphicsConnectionEx* createConnection(ConnectionEndpointEx* startPoint, ConnectionEndpointEx* endPoint);

        /*!
         *  Creates a connection between the given endpoint and a coordinate point.
         *
         *      @param [in] startPoint  The starting connection end point.
         *      @param [in] endPoint    The ending coordinate point.
         *
         *      @return The created connection.
         */
        virtual GraphicsConnectionEx* createConnection(ConnectionEndpointEx* startPoint, QPointF const& endPoint);

        /*!
         *  Creates an add command for a given connection.
         *
         *      @param [in] connection  The connection to create a command for.
         *
         *      @return The created add command.
         */
        virtual QSharedPointer<QUndoCommand> createAddCommandForConnection(GraphicsConnectionEx* connection);

        /*!
         *  Copies the interface definition to hierarchical interface from a defined interface.
         *
         *      @param [in] definedPoint        The interface item to copy definitions from.
         *      @param [in] undefinedPoint      The interface item to copy definitions into.
         *      @param [in] definingConnection  The connection between the points initiating the copy.
         *      @param [in] parentCommand       The parent undo command.
         *
         *      @return True, if the copy was accepted by the user, otherwise false.
         */
        bool copyDefinitions(ConnectionEndpointEx* definedPoint, ConnectionEndpointEx* undefinedPoint,
            HWConnectionEx* definingConnection, QUndoCommand* parentCommand);

        /*!
         *  Checks if the given bus interface item has a default name.
         *
         *      @param [in] connectionPoint   The bus interface item to check.
         *
         *      @return True, if the name is default pattern, otherwise false.
         */
        bool hasDefaultName(ConnectionEndpointEx const* undefinedPoint) const;

        /*!
         *  Copies the interface name to hierarchical interface from a defined interface.
         *
         *      @param [in] sourceInterface     The interface item to copy name from.
         *      @param [in] targetInterface     The interface item to copy the name into.
         *      @param [in] definingConnection  The connection between the points initiating the copy.
         *      @param [in] parentCommand       The parent undo command.
         */
        void copyInterfaceName(ConnectionEndpointEx* sourceInterface, ConnectionEndpointEx* targetInterface,
            HWConnectionEx* definingConnection, QUndoCommand* parentCommand);

        /*!
         *  Finds the hierInterfaces corresponding to the given interface name.
         *
         *      @param [in] previousName    The name to search for.
         *      @param [in] connection      The interconnection to search in.
         *
         *      @return The hierInterfaces with the given name.
         */
        QList<QSharedPointer<AL_IPXACTModels::HierInterface> > findInterfacesByName(QString const& previousName,
            QSharedPointer<AL_IPXACTModels::Interconnection> connection) const;

        /*!
         *  Copies the interface mode to hierarchical interface from a defined interface.
         *
         *      @param [in] sourceInterface     The interface item to copy mode from.
         *      @param [in] targetInterface     The interface item to copy mode into.
         *      @param [in] parentCommand       The parent undo command.
         */
        void copyMode(ConnectionEndpointEx* sourceInterface, ConnectionEndpointEx* targetInterface,
            QUndoCommand* parentCommand);

        /*!
         *  Copies the interface type to hierarchical interface from a defined interface.
         *
         *      @param [in] definedPoint        The interface item to copy type from.
         *      @param [in] draftPoint          The interface item to copy type into.
         *      @param [in] parentCommand       The parent undo command.
         */
        void copyType(ConnectionEndpointEx* definedPoint, ConnectionEndpointEx* draftPoint, QUndoCommand* parentCommand);

        /*!
         *  Copies the port maps and ports into a hierarchical bus interface.
         *
         *      @param [in] sourcePoint         The interface item to copy from.
         *      @param [in] targetPoint         The interface item to copy into.
         *      @param [in] parentCommand       The parent undo command.
         *
         *      @return True, if the copy was accepted by the user, otherwise false.
         */
        bool copyPortsAndMapsForHierarchicalPoint(ConnectionEndpointEx* sourcePoint, ConnectionEndpointEx* targetPoint,
            QUndoCommand* parentCommand);

        /*!
         *  Copies port and port maps from the given bus interface into a bus interface item.
         *
         *      @param [in] sourceComponent     The component containing the bus interface to copy from.
         *      @param [in] sourceInterface     The bus interface to copy from.
         *      @param [in] sourceInstanceItem  The item containing the copied end point.
         *      @param [in] target              The bus interface item to copy into.
         *      @param [in] parentCommand       The parent undo command.
         */
        void copyPortMapsAndPhysicalPorts(QSharedPointer<AL_IPXACTModels::Component> sourceComponent,
            QSharedPointer<AL_IPXACTModels::BusInterface> sourceInterface, ComponentItemEx* sourceInstanceItem,
            ConnectionEndpointEx* target, QUndoCommand* parentCommand);


        void copyTopIoItem(TopIoItemEx* item, TopIoLayoutCopyData& copyData);
        void pasteTopIoItem(TopIoLayoutCopyData const& copyData, QUndoCommand* parentCommand, bool useCursorPos);

        bool isCopySelectionRootAllowed(QGraphicsItem* item) const;

        QList<QGraphicsItem*> normalizeCopySelectionItems(
            QList<QGraphicsItem*> const& items) const;

        QList<QGraphicsItem*> currentSceneSelectedItemsByFlag() const;

        QList<QGraphicsItem*> resolveCurrentCopySelection() const;

        void copySceneSelectionSnapshot(QList<QGraphicsItem*> const& items,
            SceneSelectionSnapshotCopyData& snapshot);

        void pasteSceneSelectionSnapshot(SceneSelectionSnapshotCopyData const& snapshot);

        void copySnapshotConnections(QList<QGraphicsItem*> const& selectedRoots,
            SceneSelectionSnapshotCopyData& snapshot);

        bool resolveConnectionEndpointReference(ConnectionEndpointEx* endpoint,
            SceneSelectionSnapshotCopyData::ConnectionCopyData& out,
            bool isStart);

        void pasteSnapshotConnections(SceneSelectionSnapshotCopyData const& snapshot,
            SnapshotPasteContext const& context,
            QUndoCommand* parentCommand);

        ConnectionEndpointEx* findSnapshotEndpoint(QString const& componentRef,
            QString const& interfaceName,
            bool isTopLevel,
            bool isTopIo,
            SnapshotPasteContext const& context) const;

        /*!
         *  Creates a connecting port for opposing the given port.
         *
         *      @param [in] sourcePort      The port whose opposing port to create.
         *      @param [in] portDirection   The port direction for the created port.
         *      @param [in] reservedNames   The names of existing ports in the target component.
         *
         *      @return The newly created port matching the source port in size and type.
         */
        QSharedPointer<AL_IPXACTModels::Port> createConnectingPhysicalPort(QSharedPointer<AL_IPXACTModels::Port> sourcePort,
            AL_IPXACTModels::DirectionTypes::Direction portDirection, QStringList const& reservedNames);

        /*!
         *  Creates the port maps for hierarchical interface by user selection.
         *
         *      @param [in] sourcePoint     The bus interface whose mode and definitions to use as a starting point.
         *      @param [in] targetPoint     The interface whose port maps to create.
         *      @param [in] parentCommand   The parent undo command.
         *
         *      @return True, if the selection was accepted by the user, otherwise false.
         */
        bool createPortMapsManually(ConnectionEndpointEx* sourcePoint, ConnectionEndpointEx* targetPoint,
            QUndoCommand* parentCommand);

        /*!
         *  Adds a new interface to the given diagram column.
         *
         *      @param [in] pos    The interface position.
         */
        virtual void addTopLevelInterface(QPointF const& pos);

        /*!
         *  Handler for draft tool clicks. Creates a draft component instance or a draft interface according to the
         *  clicked position.
         *
         *      @param [in] clickedPosition   The position to create the draft item to.
         */
        virtual void draftAt(QPointF const& clickedPosition);

        /*!
         *  Adds a draft component instance to the design.
         *
         *      @param [in] position    The initial position to add the instance at.
         */
        void addDraftComponentInstance(QPointF const& position);

        /*!
         *  Adds a draft interface in a draft component instance.
         *
         *      @param [in] targetComponent     The component item to add the interface to.
         *      @param [in] position            The initial position of the interface.
         */
        void addDraftComponentInterface(HWComponentItemEx* targetComponent, QPointF const& position);

        /*!
         *  Performs the replacing of destination component with source component.
         *
         *      @param [in] destComp        The component to replace.
         *      @param [in] sourceComp      The replacing component.
         */
        virtual void replace(ComponentItemEx* destComp, ComponentItemEx* sourceComp);

        /*!
         *  Creates a graphics item for component instance and adds it to the diagram.
         *
         *      @param [in] instance    The instance to create item for.
         *      @param [in] design      The design containing the instance.
         */
        void createComponentItem(QSharedPointer<AL_IPXACTModels::ComponentInstance> instance, QSharedPointer<AL_IPXACTModels::Design> design);

        /*!
         *  Finds a port item on a component item or creates one if not found.
         *
         *      @param [in] componentItem   The component graphic item containing the port.
         *      @param [in] componentRef    The reference name for the component.
         *      @param [in] busRef          The reference name for the bus interface.
         *      @param [in] design          The design containing the component instance.
         *
         *      @return The port item on the component.
         */
        ConnectionEndpointEx* findOrCreateMissingInterface(HWComponentItemEx* componentItem, QString const& componentRef,
            QString const& busRef, QSharedPointer<AL_IPXACTModels::Design> design);

        /*!
         *  Creates a missing port to the given component item.
         *
         *      @param [in] portName   The name of the port to create.
         *      @param [in] component  The parent component.
         *      @param [in] design     The design containing related information.
         *
         *      @return A port item for a missing port.
         */
        ActiveBusInterfaceItemEx* createMissingBusInterface(QString const& interfaceName, HWComponentItemEx* containingComponent,
            QSharedPointer<AL_IPXACTModels::Design> design);

        /*!
         *  Creates a graphics item for interconnection and adds it to the diagram.
         *
         *      @param [in] interconnection     The interconnection to create item for.
         *      @param [in] design              The design containing the interconnection.
         */
        void createInterconnection(QSharedPointer<AL_IPXACTModels::Interconnection> interconnection, QSharedPointer<AL_IPXACTModels::Design> design);

        /*!
         *  Create an interconnection between components.
         *
         *      @param [in] interconnection     The selected interconnection.
         *      @param [in] design              The design in which to create the interconnection.
         */
        void createInterconnectionBetweenComponents(QSharedPointer<AL_IPXACTModels::Interconnection> interconnection, QSharedPointer<AL_IPXACTModels::Design> design);

        /*!
         *  Find or create a route for the interconnection.
         *
         *      @param [in] interconnectionName     The name of the interconnection.
         */
        QSharedPointer<AL_IPXACTModels::ConnectionRoute> findOrCreateRouteForInterconnection(QString const& interconnectionName);

        /*!
         *  Creates a graphics item for hierarchical interconnection and adds it to the diagram.
         *
         *      @param [in] hierConn    The hierarchical interconnection to create item for.
         *      @param [in] design      The design containing the interconnection.
         */
        void createHierarchicalConnection(QSharedPointer<AL_IPXACTModels::Interconnection> connection,
              QSharedPointer<AL_IPXACTModels::Design> design);

        /*!
         *  Find or create a hierarchical interface.
         *
         *      @param [in] busRef  The name of the interface.
         */
        ConnectionEndpointEx* findOrCreateHierarchicalInterface(QString const& busRef);

        /*!
         *  Creates the hierarchical ad-hoc port items in the diagram.
         *
         *      @param [in] design   The design containing the ad-hoc ports.
         */
        void createHierachicalAdHocPorts(QSharedPointer<AL_IPXACTModels::Design> design);

        /*!
         *  Create a missing hierarchical ad hoc port.
         *
         *      @param [in] portName        The name of the missing port.
         *      @param [in] adHocExtension  The extension containing information of the port.
         *      @param [in] parentItem      The parent item of the missing ad hoc port.
         *
         *      @return The interface item for the missing interface.
         */
        HierarchicalPortItemEx* createMissingHierarchicalAdHocPort(QString const& portName,
            QSharedPointer<AL_IPXACTModels::Kactus2Placeholder> adHocExtension, QGraphicsItem* parentItem = (QGraphicsItem*)0);

        /*!
         *  Creates a graphics item for an ad-hoc interconnection and adds it to the diagram.
         *
         *      @param [in] adHocConn   The ad-hoc connection to create the item for.
         */
        void createAdHocConnection(QSharedPointer<AL_IPXACTModels::AdHocConnection> adHocConnection);

        /*!
         *  Finds the graphical item for the given port reference.
         *
         *      @param [in] portReference   The port reference whose graphical item to find.
         *
         *      @return The port item or 0 if port cannot be found.
         */
        ActivePortItemEx* findAdhocPort(QSharedPointer<AL_IPXACTModels::PortReference> portReference);

        /*!
         *  Create a symbol for an ad hoc tie off value.
         *
         *      @param [in] connection  The selected ad hoc connection.
         */
        void createAdHocTieOffConnection(QSharedPointer<AL_IPXACTModels::AdHocConnection> connection);

        /*!
         *  Creates a graphics item for an ad-hoc interconnection between two ports and adds it to the diagram.
         *
         *      @param [in] adHocConnection     The ad-hoc connection containing the ports.
         *      @param [in] secondaryPort       The connected internal/hierarchical port.
         *      @param [in] primaryPortItem     The port item for the primary port.
         */
        void createConnectionForAdHocPorts(QSharedPointer<AL_IPXACTModels::AdHocConnection> adHocConnection,
            QSharedPointer<AL_IPXACTModels::PortReference> secondaryPort,
            ConnectionEndpointEx* primaryPortItem);
        /*!
         *  Copies component instances in a format which can be saved to clipboard.
         *
         *      @param [in]  items       The top-level bus interface instance items to copy.
         *      @param [out] collection  The resulted collection of bus interface instance copy data.
         */
        void copyInterfaces(QList<QGraphicsItem*> const& items, BusInterfaceCollectionCopyData &collection) const;

        /*!
         *  Copies component instances in a format which can be saved to clipboard.
         *
         *      @param [in]  items       The component instance items to copy.
         *      @param [out] collection  The resulted collection of component instance copy data.
         */
        void copyInstances(QList<QGraphicsItem*> const& items, ComponentCollectionCopyData &collection) const;

        /*!
         *  Pastes bus port instances from a copy data collection.
         *
         *      @param [in] collection     The collection of bus port instance copy data.
         *      @param [in] component      The component where to place the ports.
         *      @param [in] cmd            The parent undo command for the paste undo commands.
         */
       void pasteInterfaces(BusInterfaceCollectionCopyData const& collection, HWComponentItemEx* component,
           QUndoCommand* cmd);

       /*!
         *  Pastes top-level bus interface instances from a copy data collection.
         *
         *      @param [in] collection     The collection of bus interface instance copy data.
         *      @param [in] cmd            The parent undo command for the paste undo commands.
         *      @param [in] userCursorPos  If true, the instances are placed close to the cursor position.
         *                                 Otherwise the original positions are used.
         */
       void pasteTopLevelInterfaces(BusInterfaceCollectionCopyData const& collection,
                                    QUndoCommand* cmd,
                                    bool useCursorPos);

        /*!
         *  Creates paste command for component instances from a copy data collection.
         *
         *      @param [in] collection     The collection of component instance copy data.
         *      @param [in] cmd            The parent undo command for the paste undo commands.
         *      @param [in] userCursorPos  If true, the instances are placed close to the cursor position.
         *                                 Otherwise the original positions are used.
         */
        void createComponentPasteCommand(ComponentCollectionCopyData const& collection,
                                         QUndoCommand* parentCommand,
                                         bool useCursorPos);

        /*!
         *  Copies Top I/O layout and contained hierarchical interfaces.
         *
         *      @param [in] item        The Top I/O item to copy.
         *      @param [out] copyData   The resulting copy data.
         */
    //    void copyTopIoItem(TopIoItemEx* item, TopIoLayoutCopyData& copyData) const;

        /*!
         *  Pastes Top I/O layout and contained hierarchical interfaces.
         *
         *      @param [in] copyData   The copied Top I/O data.
         */
    //    void pasteTopIoItem(TopIoLayoutCopyData const& copyData);

        /*!
         *  Copies a mixed authority selection snapshot.
         *
         *      @param [in] items       The selected authority items.
         *      @param [out] copyData   The resulting mixed copy data.
         */
    //    void copyMixedSelection(QList<QGraphicsItem*> const& items, MixedSelectionCopyData& copyData) const;

        /*!
         *  Pastes a mixed authority selection snapshot.
         *
         *      @param [in] copyData   The copied mixed selection data.
         */
    //    void pasteMixedSelection(MixedSelectionCopyData const& copyData);

        /*!
         *  Show the selected hoc port item.
         *
         *      @param [in] portItem    The selected ad hoc port item.
         */
        virtual void showAdhocPort(AdHocItemEx* portItem);

        /*!
         *  Hide the selected hoc port item.
         *
         *      @param [in] portItem    The selected ad hoc port item.
         */
        virtual void hideAdhocPort(AdHocItemEx* portItem);

        /*!
         *  Generates a unique name.
         *
         *      @param [in] name            The base for the name.
         *      @param [in] reservedNames   The existing names that should not be generated.
         *
         *      @return A unique name.
         */
        QString generateUniqueName(QString const& name, QStringList const& reservedNames) const;

        /*!
         *  Finds the name of hierarchical interfaces in the design.
         *
         *      @return The names of the hierarchical interfaces.
         */
        QStringList getTopLevelInterfaceNames() const;

        /*!
         *  Check if the design parameter reference finder contains a component finder for the selected component.
         *
         *      @param [in] component   The selected component.
         *
         *      @return True, if the design parameter reference finder contains the selected component, otherwise
         *              false.
         */
        bool referenceFinderContainsComponent(QSharedPointer<AL_IPXACTModels::Component> component);

        /*!
         *  Create auto connection dialog.
         *
         *      @param [in] firstItem   The first item for the auto connector.
         *
         *      @return The auto connector dialog.
         */
        virtual ComponentItemAutoConnector* createAutoConnector(ComponentItemEx* firstItem) const;

        /*!
         *  Get the connection end point for the selected auto connector item.
         *
         *      @param [in] connectorItem   The selected auto connector item.
         *
         *      @return The end point item for the selected auto connector item.
         */
        virtual ConnectionEndpointEx* getEndPointForItem(AutoConnectorItem* connectorItem);

        /*!
         *  Get the component item connection end point for the selected auto connector item.
         *
         *      @param [in] connectorItem   The selected auto connector item.
         *
         *      @return The selected component item connection end point.
         */
        ConnectionEndpointEx* getEndPointFromComponentItem(AutoConnectorItem* connectorItem);

        /*!
         *  Get the top component connection end point for the selected auto connector item.
         *
         *      @param [in] connectorItem   The selected auto connector item.
         *
         *      @return The selected top component connection end point.
         */
        ConnectionEndpointEx* getEndPointForTopComponentItem(AutoConnectorItem* connectorItem);

        // ADD 20260317
        void createTopIoItem(QSharedPointer<AL_IPXACTModels::Design> design);

        /*!
         *  Create connection between the selected end points.
         *
         *      @param [in] startPoint  Start point for the connection.
         *      @param [in] endPoint    End point for the connection.
         */
        virtual void createConnectionBetweenEndPoints(ConnectionEndpointEx* startPoint, ConnectionEndpointEx* endPoint);

        /*!
         *  Check if the auto connector should be added to the context menu.
         *
         *      @return True, if the auto connected should be added, false otherwise.
         */
        virtual bool addAutoConnectorActionToContextMenu() const;

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The type of the item being dragged.
        enum DragComponentType
        {
            DRAG_COMPONENT_NONE = 0,
            DRAG_COMPONENT_NORMAL,
            DRAG_COMPONENT_BRIDGE,
            DRAG_COMPONENT_CHANNEL
        };

        DragComponentType dragCompType_;

        //! Flag for indicating that the item being dragged is a bus.
        bool dragBus_;

        //! The possible end point under cursor while performing drag.
        HWConnectionEndPointEx* dragEndPoint_;

        //! Handler for design diagram calculation.
        QSharedPointer<DesignDiagramResolverEx> diagramResolver_;

        //! Parameter finder for design parameter reference tree
        QSharedPointer<AL_KactusAPI::MultipleParameterFinder> designAndInstancesParameterFinder_;

        // ADD 20260317
        TopIoItemEx* topIoItem_;

        //! Sorted bus interface names captured when each instance component was placed. Added: 24.10.2026
        QMap<AL_IPXACTModels::Component*, QStringList> _BusInterfaceNamesAtOpen;

    signals:
        void inputMessage(QString const& message);
        void noticeMessage(QString const& message);
        void errorMessage(QString const& message);
        void undefinedMessage(QString const& message);
    };
}
