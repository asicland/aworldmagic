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

#include "AdHocEnabled.h"






#include <UI/Common/ComponentDesignDiagram.h>





namespace AL_UI
{
    class HierarchicalBusInterfaceItem;
    class GenericEditProvider;
    class ActivePortItem;
    class ActiveBusInterfaceItem;
    class GraphicsColumnLayout;
    class GraphicsColumn;
    class HWConnection;
    class DesignDiagramResolver;
    class HierarchicalPortItem;
    class AdHocItem;
    class HWConnectionEndpoint;
    class ComponentItem;
    class GraphicsConnection;
    class ConnectionEndpoint;
    class ComponentItemAutoConnector;
    class HWComponentItem;

    //-----------------------------------------------------------------------------
    //! HWDesignDiagram is a graphical view to a design.
    //-----------------------------------------------------------------------------
    class HWDesignDiagram : public ComponentDesignDiagram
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
            ComponentItem* containingItem;                  //!< The containing component item.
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
        //! Clipboard copy data for a single column.
        //-----------------------------------------------------------------------------
        struct ColumnCopyData
        {
            QSharedPointer<AL_IPXACTModels::ColumnDesc> desc;            //!< Column description.
            ComponentCollectionCopyData components;     //!< Components.
            BusInterfaceCollectionCopyData interfaces;  //!< Top-level bus interfaces.

            /*!
             *  Constructor.
             */
            ColumnCopyData()
                : desc(),
                  components(),
                  interfaces()
            {
            }
        };

        //-----------------------------------------------------------------------------
        //! Clipboard copy data for a collection of columns.
        //-----------------------------------------------------------------------------
        struct ColumnCollectionCopyData
        {
            QList<ColumnCopyData> columns;

            /*!
             *  Constructor.
             */
            ColumnCollectionCopyData()
                : columns()
            {
            }
        };
    
        /*!
         *  The constructor.
         *
         *      @param [in] libraryInterface                                  Enables access to the library.
         *      @param [in] editProvider                        The edit provider.
         *      @param [in] designAndInstancesParameterFinder   Parameter finder for design parameter reference tree.
         *      @param [in] designParameterFinder               Parameter finder for design parameters.
         *      @param [in] parent                              Owner of this diagram.
         */
        HWDesignDiagram(AL_KactusAPI::LibraryInterface *designInterface,
                        AL_KactusAPI::LibraryInterface *libraryInterface,
                        QSharedPointer<IEditProvider> editProvider,
                        QSharedPointer<AL_KactusAPI::MultipleParameterFinder> designAndInstancesParameterFinder,
                        QSharedPointer<AL_KactusAPI::ListParameterFinder> designParameterFinder,
                        DesignWidget* parent = 0);

	    /*!
         *  The destructor.
         */
	    virtual ~HWDesignDiagram();

        /*!
         *  Set the IP-XACT document that is viewed in HWDesignDiagram.
         */
        void loadDesign(QSharedPointer<AL_IPXACTModels::Design> design);

        /*!
         *  Get HWComponentItem that has the given instance name.
         */
        HWComponentItem* getComponentItem(QString const& instanceName);

	    /*!
         *  Reflects the changes in the design to the top-level component.
         */
        virtual void updateHierComponent();

        /*!
         *  Load and insert the selected column to the graphics layout.
         *
         *      @param [in] description     Column description of the selected column.
         */
        void loadColumn(QSharedPointer<AL_IPXACTModels::ColumnDesc> description);

        /*!
         *  Adds a column to the diagram's layout.
         *
         *      @param [in] desc The column description.
         */
        void addColumn(QSharedPointer<AL_IPXACTModels::ColumnDesc> desc);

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
        virtual HWConnectionEndpoint* getDiagramAdHocPort(QString const& portName);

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
         *  Paste hierarchical interfaces.
         *
         *      @param [in] mimeData    The data containing the pasted items.
         */
        void pasteHierarchicalInterfaces(QMimeData const* mimeData);

        /*!
         *  Paste columns.
         */
        void pasteColumns();

        /*!
         *  Paste components to a new column.
         */
        void pasteComponentsToColumn();

        /*!
         *  Paste interfaces to a draft component.
         *
         *      @param [in] targetItem  The component item to paste interfaces into.
         */
        void pasteInterfacesToDraftComponent(HWComponentItem* targetItem);

        /*!
         *  Called when add to library is selected from the context menu.
         */
	    virtual void onAddToLibraryAction();

    protected:

        /*!
         *  Opens a design for a given component.
         *
         *      @param [in] component   The component whose design to open.
         *      @param [in] viewName    The name of the view to open.
         */
        virtual void openDesignForComponent(ComponentItem* component, QString const& viewName) override;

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
        HWComponentItem* createComponentItem(QSharedPointer<AL_IPXACTModels::Component> comp, QString const& instanceName,
            QPointF position, QUndoCommand* parentCommand);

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
        void openComponentByActiveView(ComponentItem * comp);

       /*!
        *  Gets the names of hierarchical views of a component.
        *
        *      @param [in] component   The component whose hierarchical views to get.
        *
        *      @return The names of the hierarchical views.
        */
        virtual QStringList hierarchicalViewsOf(ComponentItem* component) const override;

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
        virtual AdHocItem* createAdhocItem(QString const& portName) override;

    private:
        VLNV designVLNV;

        // Disable copying.
        HWDesignDiagram(HWDesignDiagram const& rhs);
        HWDesignDiagram& operator=(HWDesignDiagram const& rhs);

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
        virtual GraphicsConnection* createConnection(ConnectionEndpoint* startPoint, ConnectionEndpoint* endPoint);

        /*!
         *  Creates a connection between the given endpoint and a coordinate point.
         *
         *      @param [in] startPoint  The starting connection end point.
         *      @param [in] endPoint    The ending coordinate point.
         *
         *      @return The created connection.
         */
        virtual GraphicsConnection* createConnection(ConnectionEndpoint* startPoint, QPointF const& endPoint);

        /*!
         *  Creates an add command for a given connection.
         *
         *      @param [in] connection  The connection to create a command for.     
         *
         *      @return The created add command.
         */
        virtual QSharedPointer<QUndoCommand> createAddCommandForConnection(GraphicsConnection* connection);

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
        bool copyDefinitions(ConnectionEndpoint* definedPoint, ConnectionEndpoint* undefinedPoint,
            HWConnection* definingConnection, QUndoCommand* parentCommand);

        /*!
         *  Checks if the given bus interface item has a default name.
         *
         *      @param [in] connectionPoint   The bus interface item to check.
         *
         *      @return True, if the name is default pattern, otherwise false.
         */
        bool hasDefaultName(ConnectionEndpoint const* undefinedPoint) const;
    
        /*!
         *  Copies the interface name to hierarchical interface from a defined interface.
         *
         *      @param [in] sourceInterface     The interface item to copy name from.
         *      @param [in] targetInterface     The interface item to copy the name into.
         *      @param [in] definingConnection  The connection between the points initiating the copy.
         *      @param [in] parentCommand       The parent undo command.
         */
        void copyInterfaceName(ConnectionEndpoint* sourceInterface, ConnectionEndpoint* targetInterface,
            HWConnection* definingConnection, QUndoCommand* parentCommand);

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
        void copyMode(ConnectionEndpoint* sourceInterface, ConnectionEndpoint* targetInterface,
            QUndoCommand* parentCommand);

        /*!
         *  Copies the interface type to hierarchical interface from a defined interface.
         *
         *      @param [in] definedPoint        The interface item to copy type from.
         *      @param [in] draftPoint          The interface item to copy type into.
         *      @param [in] parentCommand       The parent undo command.
         */
        void copyType(ConnectionEndpoint* definedPoint, ConnectionEndpoint* draftPoint, QUndoCommand* parentCommand);

        /*!
         *  Copies the port maps and ports into a hierarchical bus interface.
         *
         *      @param [in] sourcePoint         The interface item to copy from.
         *      @param [in] targetPoint         The interface item to copy into.
         *      @param [in] parentCommand       The parent undo command.
         *
         *      @return True, if the copy was accepted by the user, otherwise false.
         */
        bool copyPortsAndMapsForHierarchicalPoint(ConnectionEndpoint* sourcePoint, ConnectionEndpoint* targetPoint,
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
            QSharedPointer<AL_IPXACTModels::BusInterface> sourceInterface, ComponentItem* sourceInstanceItem,
            ConnectionEndpoint* target, QUndoCommand* parentCommand);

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
        bool createPortMapsManually(ConnectionEndpoint* sourcePoint, ConnectionEndpoint* targetPoint,
            QUndoCommand* parentCommand);

        /*!
         *  Adds a new interface to the given diagram column.
         *
         *      @param [in] column The column where to add the interface.
         *      @param [in] pos    The interface position.
         */
        virtual void addTopLevelInterface(GraphicsColumn* column, QPointF const& pos);

        /*!
         *  Handler for draft tool clicks. Creates a draft component instance or a draft interface according to the
         *  clicked position.
         *
         *      @param [in] clickedPosition   The position to create the draft item to.     
         */
        virtual void draftAt(QPointF const& clickedPosition);

        /*!
         *  Finds the item types for the given column. If the types are ambiguous, asks the user for types.
         *
         *      @param [in] column   The column to find the types for.
         *
         *      @return The column types.
         */
        unsigned int findColumnItemType(GraphicsColumn* column) const;

        /*!
         *  Adds a draft component instance to the design.
         *
         *      @param [in] column      The column to add the instance to.
         *      @param [in] position    The initial position to add the instance at.     
         */
        void addDraftComponentInstance(GraphicsColumn* column, QPointF const& position);

        /*!
         *  Adds a draft interface in a draft component instance.
         *
         *      @param [in] targetComponent     The component item to add the interface to.
         *      @param [in] position            The initial position of the interface.     
         */
        void addDraftComponentInterface(HWComponentItem* targetComponent, QPointF const& position);

        /*!
         *  Performs the replacing of destination component with source component.
         *
         *      @param [in] destComp        The component to replace.
         *      @param [in] sourceComp      The replacing component.     
         */
        virtual void replace(ComponentItem* destComp, ComponentItem* sourceComp);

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
        ConnectionEndpoint* findOrCreateMissingInterface(HWComponentItem* componentItem, QString const& componentRef, 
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
        ActiveBusInterfaceItem* createMissingBusInterface(QString const& interfaceName, HWComponentItem* containingComponent,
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
        ConnectionEndpoint* findOrCreateHierarchicalInterface(QString const& busRef);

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
        HierarchicalPortItem* createMissingHierarchicalAdHocPort(QString const& portName,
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
        ActivePortItem* findAdhocPort(QSharedPointer<AL_IPXACTModels::PortReference> portReference);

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
            ConnectionEndpoint* primaryPortItem);
        /*!
         *  Copies component instances in a format which can be saved to clipboard.
         *
         *      @param [in]  items       The top-level bus interface instance items to copy.
         *      @param [out] collection  The resulted collection of bus interface instance copy data.
         */
        void copyInterfaces(QList<QGraphicsItem*> const& items, BusInterfaceCollectionCopyData &collection);

        /*!
         *  Copies component instances in a format which can be saved to clipboard.
         *
         *      @param [in]  items       The component instance items to copy.
         *      @param [out] collection  The resulted collection of component instance copy data.
         */
        void copyInstances(QList<QGraphicsItem*> const& items, ComponentCollectionCopyData &collection);
 
        /*!
         *  Pastes bus port instances from a copy data collection.
         *
         *      @param [in] collection     The collection of bus port instance copy data.
         *      @param [in] component      The component where to place the ports.
         *      @param [in] cmd            The parent undo command for the paste undo commands.
         */
       void pasteInterfaces(BusInterfaceCollectionCopyData const& collection, HWComponentItem* component, 
           QUndoCommand* cmd);

       /*!
         *  Pastes top-level bus interface instances from a copy data collection.
         *
         *      @param [in] collection     The collection of bus interface instance copy data.
         *      @param [in] column         The column where to place the instances.
         *      @param [in] cmd            The parent undo command for the paste undo commands.
         *      @param [in] userCursorPos  If true, the instances are placed close to the cursor position.
         *                                 Otherwise the original positions are used.
         */
        void pasteTopLevelInterfaces(BusInterfaceCollectionCopyData const& collection, GraphicsColumn* column,
            QUndoCommand* cmd, bool useCursorPos);

        /*!
         *  Creates paste command for component instances from a copy data collection.
         *
         *      @param [in] collection     The collection of component instance copy data.
         *      @param [in] column         The column where to place the instances.
         *      @param [in] cmd            The parent undo command for the paste undo commands.
         *      @param [in] userCursorPos  If true, the instances are placed close to the cursor position.
         *                                 Otherwise the original positions are used.
         */
        void createComponentPasteCommand(ComponentCollectionCopyData const& collection, GraphicsColumn* column, 
            QUndoCommand* parentCommand, bool useCursorPos);

        /*!
         *  Show the selected hoc port item.
         *
         *      @param [in] portItem    The selected ad hoc port item.
         */
        virtual void showAdhocPort(AdHocItem* portItem);

        /*!
         *  Hide the selected hoc port item.
         *
         *      @param [in] portItem    The selected ad hoc port item.
         */
        virtual void hideAdhocPort(AdHocItem* portItem);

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
        virtual ComponentItemAutoConnector* createAutoConnector(ComponentItem* firstItem) const;

        virtual ComponentItemAutoConnector* createAutoConnectorDev(ComponentItem* firstItem, QList<ComponentItem*> componentItems) const;

        /*!
         *  Get the connection end point for the selected auto connector item.
         *
         *      @param [in] connectorItem   The selected auto connector item.
         *
         *      @return The end point item for the selected auto connector item.
         */
        virtual ConnectionEndpoint* getEndPointForItem(AutoConnectorItem* connectorItem);

        /*!
         *  Get the component item connection end point for the selected auto connector item.
         *
         *      @param [in] connectorItem   The selected auto connector item.
         *
         *      @return The selected component item connection end point.
         */
        ConnectionEndpoint* getEndPointFromComponentItem(AutoConnectorItem* connectorItem);

        /*!
         *  Get the top component connection end point for the selected auto connector item.
         *
         *      @param [in] connectorItem   The selected auto connector item.
         *
         *      @return The selected top component connection end point.
         */
        ConnectionEndpoint* getEndPointForTopComponentItem(AutoConnectorItem* connectorItem);

        /*!
         *  Create connection between the selected end points.
         *
         *      @param [in] startPoint  Start point for the connection.
         *      @param [in] endPoint    End point for the connection.
         */
        virtual void createConnectionBetweenEndPoints(ConnectionEndpoint* startPoint, ConnectionEndpoint* endPoint);

        /*!
         *  Check if the auto connector should be added to the context menu.
         *
         *      @return True, if the auto connected should be added, false otherwise.
         */
        virtual bool addAutoConnectorActionToContextMenu() const;

        // Changed: 17.12.2026 — Blank-canvas Drawing starts with Refresh, then Enable/Disable All Off-Page.
        // Changed: 27.11.2026 — The blank-canvas Drawing actions also reshape every ad-hoc port wire.
        // Changed: 04.11.2026 — On a blank click, append a Drawing submenu that enables or
        // disables Off-Page on every component-instance bus interconnection in the diagram.
        // Changed: 04.11.2026 — Replace the flat Rearrange Buses item with a Drawing submenu
        // that also enables or disables Off-Page on every bus interconnection of the instance.
        // Changed: 04.11.2026 — Also append Rearrange Buses directly under New Design Wrapper.
        /*!
         * Append New Design Wrapper and the Drawing submenu when one component instance is selected.
         * Added: 27.10.2026
         *
         * New Design Wrapper emits signalWindowDialogProjectNewDesignWrapper with the
         * instance component VLNV. Drawing contains Rearrange Buses, Enable All Bus Off-Page,
         * and Disable All Bus Off-Page. A blank click appends a separate Drawing submenu with
         * Refresh, Enable All Off-Page, and Disable All Off-Page. System Design does not use this override.
         *
         * @param [in] pos Scene position of the context menu.
         * @return The menu, or null when the base menu is not shown.
         */
        QMenu* createContextMenu(QPointF const& pos) override;

        /*!
         * Set Off-Page on every bus interconnection of the single selected component instance.
         * Added: 04.11.2026
         *
         * Wires already in the requested state are skipped. One undo command covers the
         * connections that change. Ad-hoc wires are not included. A bus pin with no wire
         * has no Off-Page state.
         *
         * @param [in] offPage True to enable Off-Page, false to restore normal routing.
         */
        void SetSelectedInstanceBusOffPage(bool offPage);

        // Changed: 27.11.2026 — Also reshape every ad-hoc port wire. Wires that share one route
        // are moved together and the route flag is written once. Buses that do not touch a
        // component instance stay unchanged.
        /*!
         * Set Off-Page on every component-instance bus interconnection and every ad-hoc port wire.
         * Added: 04.11.2026
         *
         * A bus wire that touches two component instances is toggled once. Ad-hoc wires that
         * share one ConnectionRoute are moved together and the route flag is set once.
         * Wires already in the requested state are skipped. One undo command covers the
         * connections that change. Buses that do not touch a component instance are not included.
         * Tie-off values are not wires.
         *
         * @param [in] offPage True to enable Off-Page, false to restore normal routing.
         */
        void SetAllInstancesBusOffPage(bool offPage);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The type of the item being dragged.
        AL_IPXACTModels::ColumnTypes::ColumnItemType dragCompType_;

        //! Flag for indicating that the item being dragged is a bus.
        bool dragBus_;

        //! The possible end point under cursor while performing drag.
        HWConnectionEndpoint* dragEndPoint_;

        //! Handler for design diagram calculation.
        QSharedPointer<DesignDiagramResolver> diagramResolver_;

        //! Parameter finder for design parameter reference tree
        QSharedPointer<AL_KactusAPI::MultipleParameterFinder> designAndInstancesParameterFinder_;

        //! Context menu action that opens Design Wrapper for one component instance. Added: 27.10.2026
        QAction _NewDesignWrapperAction;

        // Changed: 04.11.2026 — Shown under the Drawing submenu instead of as a top-level menu item.
        //! Context menu action that stacks one component's bus and visible ad-hoc pins. Added: 04.11.2026
        QAction _RearrangeBusesAction;

        //! Drawing submenu for one selected component instance. Added: 04.11.2026
        QMenu _DrawingMenu;

        //! Turns Off-Page on for every bus interconnection of the selected instance. Added: 04.11.2026
        QAction _EnableAllBusOffPageAction;

        //! Turns Off-Page off for every bus interconnection of the selected instance. Added: 04.11.2026
        QAction _DisableAllBusOffPageAction;

        //! Drawing submenu for a blank-canvas right-click. Added: 04.11.2026
        QMenu _BlankDrawingMenu;

        //! Reloads the open HW Schematic from the library model. Added: 17.12.2026
        QAction _RefreshAction;

        // Changed: 27.11.2026 — Also turns Off-Page on for every ad-hoc port wire in the diagram.
        //! Turns Off-Page on for every component-instance bus interconnection and every ad-hoc port wire. Added: 04.11.2026
        QAction _EnableAllOffPageAction;

        // Changed: 27.11.2026 — Also turns Off-Page off for every ad-hoc port wire in the diagram.
        //! Turns Off-Page off for every component-instance bus interconnection and every ad-hoc port wire. Added: 04.11.2026
        QAction _DisableAllOffPageAction;

    signals:
        void inputMessage(QString const& message);
        void noticeMessage(QString const& message);
        void errorMessage(QString const& message);
        void undefinedMessage(QString const& message);

    public slots:
        /*!
         * Open Design Wrapper for the single selected component instance.
         * Added: 27.10.2026
         *
         * Emits signalWindowDialogProjectNewDesignWrapper with componentModel()->getVlnv().
         */
        void slotNewDesignWrapper();

        /*!
         * Stack the selected component instance bus and visible ad-hoc pins by interface mode.
         * Added: 04.11.2026
         *
         * One undo command holds a PortMoveCommand for each pin whose position changes.
         * Pins already at the planned point are skipped. Opening a design does not call this.
         */
        void slotRearrangeBuses();

        /*!
         * Turn Off-Page on for every bus interconnection of the selected component instance.
         * Added: 04.11.2026
         *
         * Wires that are already Off-Page are left unchanged. Ad-hoc wires are not included.
         */
        void slotEnableAllBusOffPage();

        /*!
         * Turn Off-Page off for every bus interconnection of the selected component instance.
         * Added: 04.11.2026
         *
         * Wires that are already normally routed are left unchanged. Ad-hoc wires are not included.
         */
        void slotDisableAllBusOffPage();

        // Changed: 27.11.2026 — Also reshape every ad-hoc port wire. Wires already Off-Page stay unchanged.
        /*!
         * Turn Off-Page on for every component-instance bus interconnection and every ad-hoc port wire.
         * Added: 04.11.2026
         *
         * Wires that are already Off-Page are left unchanged.
         */
        void slotEnableAllOffPage();

        // Changed: 27.11.2026 — Also restore every ad-hoc port wire. Wires already normally routed stay unchanged.
        /*!
         * Turn Off-Page off for every component-instance bus interconnection and every ad-hoc port wire.
         * Added: 04.11.2026
         *
         * Wires that are already normally routed are left unchanged.
         */
        void slotDisableAllOffPage();

        /*!
         * Ask, then reload the open HW Schematic and redraw the whole diagram.
         * Added: 17.12.2026
         *
         * No and Esc leave the diagram unchanged. Yes calls DesignWidget::refresh(),
         * which reads the library model again and rebuilds the view.
         */
        void slotRefreshSchematic();
    };

}; // end of 'namespace AL_UI'
