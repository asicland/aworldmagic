//-----------------------------------------------------------------------------
// File: HWChangeCommandsEx.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Joni-Matti Maatta
// Date: 5.8.2011
//
// Description:
// Undo change commands for the block diagram.
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>

#include <UI/HWDesign/HWChangeCommandsEx.h>

#include <IPXACTModels/Component/BusInterface.h>
#include <IPXACTModels/Component/Component.h>

#include <IPXACTModels/common/ConfigurableVLNVReference.h>
#include <IPXACTModels/common/ConfigurableElementValue.h>

#include <IPXACTModels/Design/Design.h>
#include <IPXACTModels/Design/AdHocConnection.h>
#include <IPXACTModels/Design/PortReference.h>
#include <IPXACTModels/Design/ComponentInstance.h>

#include <IPXACTModels/kactusExtensions/ComInterface.h>

#include <UI/Common/DesignDiagramEx.h>
#include <UI/Common/DesignWidgetEx.h>

#include <UI/Common/graphicsItems/ComponentItemEx.h>
#include <UI/Common/graphicsItems/CommonGraphicsUndoCommandsEx.h>
#include <UI/Common/graphicsItems/ConnectionUndoCommandsEx.h>
#include <UI/Common/graphicsItems/GraphicsColumnLayout.h>

#include <UI/Common/Association/AssociationChangeEndpointCommand.h>

#include <UI/Common/ConfigurationEditor/ActiveViewModel.h>

#include <UI/HWDesign/ActiveBusInterfaceItemEx.h>
#include <UI/HWDesign/ActivePortItemEx.h>
#include <UI/HWDesign/AdHocConnectionItemEx.h>
#include <UI/HWDesign/HWAddCommandsEx.h>
#include <UI/HWDesign/HierarchicalBusInterfaceItemEx.h>
#include <UI/HWDesign/HierarchicalPortItemEx.h>
#include <UI/HWDesign/HWComponentItemEx.h>
#include <UI/HWDesign/HWConnectionEx.h>
#include <UI/HWDesign/HWMoveCommandsEx.h>

#include <UI/HWDesign/columnview/HWColumn.h>

#include <UI/HWDesign/undoCommands/ComponentDeleteCommandEx.h>
#include <UI/HWDesign/undoCommands/ConnectionDeleteCommandEx.h>



namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: ComponentChangeNameCommandEx::ComponentChangeNameCommandEx()
    //-----------------------------------------------------------------------------
    ComponentChangeNameCommandEx::ComponentChangeNameCommandEx(ComponentItemEx* component, QString const& newName,
        QSharedPointer<AL_IPXACTModels::Design> design, QUndoCommand* parent) :
        QUndoCommand(parent),
        component_(component),
        oldName_(component->name()),
        newName_(newName),
        containingDesign_(design)
    {
        Q_ASSERT(design);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentChangeNameCommandEx::~ComponentChangeNameCommandEx()
    //-----------------------------------------------------------------------------
    ComponentChangeNameCommandEx::~ComponentChangeNameCommandEx()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentChangeNameCommandEx::undo()
    //-----------------------------------------------------------------------------
    void ComponentChangeNameCommandEx::undo()
    {
        renameInstanceAndConnections(newName_, oldName_);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentChangeNameCommandEx::redo()
    //-----------------------------------------------------------------------------
    void ComponentChangeNameCommandEx::redo()
    {
        renameInstanceAndConnections(oldName_, newName_);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentChangeNameCommandEx::renameInstanceAndConnections()
    //-----------------------------------------------------------------------------
    void ComponentChangeNameCommandEx::renameInstanceAndConnections(QString const& previousName,
        QString const& newName)
    {
        QList<GraphicsConnectionEx*> allConnections;

        // Update component reference in interconnections and ad-hoc connections.
        foreach(ConnectionEndpointEx * endpoint, component_->getEndpoints())
        {
            allConnections.append(endpoint->getConnections());
            allConnections.append(endpoint->getOffPageConnector()->getConnections());
        }

        foreach(GraphicsConnectionEx * connection, allConnections)
        {
            connection->changeConnectionComponentReference(previousName, newName);
        }

        // Find all connections, including ad-hoc, that are using the default naming and should be renamed.
        QList<GraphicsConnectionEx*> renamedConnections;
        foreach(GraphicsConnectionEx * connection, allConnections)
        {
            if (connection->hasDefaultName())
            {
                renamedConnections.append(connection);
            }
        }

        // Rename component instance.
        component_->setName(newName);

        // Instance must be renamed before renaming the connections with automatic naming.
        foreach(GraphicsConnectionEx * connection, renamedConnections)
        {
            connection->setName(connection->createDefaultName());
        }

        // Rename ad-hoc connections defining tie-offs for the component instance.
        foreach(QSharedPointer<AL_IPXACTModels::AdHocConnection> adhocConnection, *containingDesign_->getAdHocConnections())
        {
            if (!adhocConnection->getTiedValue().isEmpty())
            {
                foreach(QSharedPointer<AL_IPXACTModels::PortReference> internalReference, *adhocConnection->getInternalPortReferences())
                {
                    if (internalReference->getComponentRef().compare(previousName) == 0)
                    {
                        internalReference->setComponentRef(newName);
                        changeAdHocConnectionDefaultName(adhocConnection, internalReference->getPortRef(),
                            previousName, newName);
                    }
                }
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentChangeNameCommandEx::changeAdHocConnectionDefaultName()
    //-----------------------------------------------------------------------------
    void ComponentChangeNameCommandEx::changeAdHocConnectionDefaultName(QSharedPointer<AL_IPXACTModels::AdHocConnection> connection,
        QString const& portReference, QString const& oldReference, QString const& newReference)
    {
        QString defaultName = oldReference + "_" + portReference + "_to_tiedValue";
        if (connection->name().compare(defaultName) == 0)
        {
            QString newName = newReference + "_" + portReference + "_to_tiedValue";
            connection->setName(newName);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentChangeDisplayNameCommandEx::ComponentChangeDisplayNameCommandEx()
    //-----------------------------------------------------------------------------
    ComponentChangeDisplayNameCommandEx::ComponentChangeDisplayNameCommandEx(ComponentItemEx* component,
        QString const& newDisplayName,
        QUndoCommand* parent) :
        QUndoCommand(parent),
        component_(component),
        oldDisplayName_(component->displayName()),
        newDisplayName_(newDisplayName)
    {
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentChangeDisplayNameCommandEx::~ComponentChangeDisplayNameCommandEx()
    //-----------------------------------------------------------------------------
    ComponentChangeDisplayNameCommandEx::~ComponentChangeDisplayNameCommandEx()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentChangeDisplayNameCommandEx::undo()
    //-----------------------------------------------------------------------------
    void ComponentChangeDisplayNameCommandEx::undo()
    {
        component_->setDisplayName(oldDisplayName_);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentChangeDisplayNameCommandEx::redo()
    //-----------------------------------------------------------------------------
    void ComponentChangeDisplayNameCommandEx::redo()
    {
        component_->setDisplayName(newDisplayName_);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentChangeDescriptionNameCommandEx::ComponentChangeDescriptionNameCommandEx()
    //-----------------------------------------------------------------------------
    ComponentChangeDescriptionNameCommandEx::ComponentChangeDescriptionNameCommandEx(ComponentItemEx* component,
        QString const& newDescription,
        QUndoCommand* parent) :
        QUndoCommand(parent),
        component_(component),
        oldDescription_(component->description()),
        newDescription_(newDescription)
    {
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentChangeDescriptionNameCommandEx::~ComponentChangeDescriptionNameCommandEx()
    //-----------------------------------------------------------------------------
    ComponentChangeDescriptionNameCommandEx::~ComponentChangeDescriptionNameCommandEx()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentChangeDescriptionNameCommandEx::undo()
    //-----------------------------------------------------------------------------
    void ComponentChangeDescriptionNameCommandEx::undo()
    {
        component_->setDescription(oldDescription_);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentChangeDescriptionNameCommandEx::redo()
    //-----------------------------------------------------------------------------
    void ComponentChangeDescriptionNameCommandEx::redo()
    {
        component_->setDescription(newDescription_);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentActiveViewChangeCommandEx::ComponentActiveViewChangeCommandEx()
    //-----------------------------------------------------------------------------
    ComponentActiveViewChangeCommandEx::ComponentActiveViewChangeCommandEx(QString const& instanceName,
        QString const& oldActiveView, QString const& newActiveView, ActiveViewModel* activeViewModel,
        QUndoCommand* parent) :
        QUndoCommand(parent),
        instanceName_(instanceName),
        newViewName_(newActiveView),
        oldViewName_(oldActiveView),
        activeViewModel_(activeViewModel)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ComponentActiveViewChangeCommandEx::~ComponentActiveViewChangeCommandEx()
    //-----------------------------------------------------------------------------
    ComponentActiveViewChangeCommandEx::~ComponentActiveViewChangeCommandEx()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ComponentActiveViewChangeCommandEx::undo()
    //-----------------------------------------------------------------------------
    void ComponentActiveViewChangeCommandEx::undo()
    {
        activeViewModel_->setActiveView(instanceName_, oldViewName_);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentActiveViewChangeCommandEx::redo()
    //-----------------------------------------------------------------------------
    void ComponentActiveViewChangeCommandEx::redo()
    {
        activeViewModel_->setActiveView(instanceName_, newViewName_);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentPacketizeCommandEx::ComponentPacketizeCommandEx()
    //-----------------------------------------------------------------------------
    ComponentPacketizeCommandEx::ComponentPacketizeCommandEx(DesignDiagramEx* diagram,
        ComponentItemEx* component,
        VLNV const& vlnv,
        QUndoCommand* parent) : QUndoCommand(parent),
        diagram_(diagram),
        componentItem_(component),
        vlnv_(vlnv)
    {
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentPacketizeCommandEx::~ComponentPacketizeCommandEx()
    //-----------------------------------------------------------------------------
    ComponentPacketizeCommandEx::~ComponentPacketizeCommandEx()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentPacketizeCommandEx::undo()
    //-----------------------------------------------------------------------------
    void ComponentPacketizeCommandEx::undo()
    {
        QUndoCommand::undo();

        diagram_->getParent()->removeRelatedVLNV(vlnv_);

        componentItem_->setDraft();
        componentItem_->getComponentInstance()->getComponentRef()->setVLNV(VLNV());
        componentItem_->componentModel()->setVlnv(VLNV());

        componentItem_->updateComponent();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentPacketizeCommandEx::redo()
    //-----------------------------------------------------------------------------
    void ComponentPacketizeCommandEx::redo()
    {
        QUndoCommand::redo();

        componentItem_->componentModel()->setVlnv(vlnv_);
        componentItem_->getComponentInstance()->getComponentRef()->setVLNV(vlnv_);
        componentItem_->setPackaged();

        diagram_->getParent()->addRelatedVLNV(vlnv_);

        componentItem_->updateComponent();
    }

    //-----------------------------------------------------------------------------
    // Function: EndpointChangeCommandEx::EndpointChangeCommandEx()
    //-----------------------------------------------------------------------------
    EndpointChangeCommandEx::EndpointChangeCommandEx(ConnectionEndpointEx* endpoint,
        General::InterfaceMode newMode,
        QUndoCommand* parent) :
        QUndoCommand(parent),
        endpoint_(endpoint),
        oldMode_(endpoint->getBusInterface()->getInterfaceMode()),
        newMode_(newMode)
    {
    }

    //-----------------------------------------------------------------------------
    // Function: EndpointChangeCommandEx::~EndpointChangeCommandEx()
    //-----------------------------------------------------------------------------
    EndpointChangeCommandEx::~EndpointChangeCommandEx()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: EndpointChangeCommandEx::undo()
    //-----------------------------------------------------------------------------
    void EndpointChangeCommandEx::undo()
    {
        QUndoCommand::undo();

        endpoint_->getBusInterface()->setInterfaceMode(oldMode_);
        endpoint_->revalidateConnections();
        endpoint_->updateInterface();
    }

    //-----------------------------------------------------------------------------
    // Function: EndpointChangeCommandEx::redo()
    //-----------------------------------------------------------------------------
    void EndpointChangeCommandEx::redo()
    {
        QUndoCommand::redo();

        endpoint_->getBusInterface()->setInterfaceMode(newMode_);
        endpoint_->revalidateConnections();
        endpoint_->updateInterface();
    }

    //-----------------------------------------------------------------------------
    // Function: EndpointNameChangeCommandEx::EndpointNameChangeCommandEx()
    //-----------------------------------------------------------------------------
    EndpointNameChangeCommandEx::EndpointNameChangeCommandEx(ConnectionEndpointEx* endpoint,
        QString const& newName,
        QList<QSharedPointer<AL_IPXACTModels::HierInterface> > activeIntefaces,
        QUndoCommand* parent)
        : QUndoCommand(parent),
        endpoint_(endpoint),
        oldName_(endpoint->name()),
        newName_(newName),
        activeIntefaces_(activeIntefaces)
    {
    }

    //-----------------------------------------------------------------------------
    // Function: EndpointNameChangeCommandEx::~EndpointNameChangeCommandEx()
    //-----------------------------------------------------------------------------
    EndpointNameChangeCommandEx::~EndpointNameChangeCommandEx()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: EndpointNameChangeCommandEx::undo()
    //-----------------------------------------------------------------------------
    void EndpointNameChangeCommandEx::undo()
    {
        QUndoCommand::undo();

        endpoint_->setName(oldName_);
        foreach(QSharedPointer<AL_IPXACTModels::HierInterface> interface, activeIntefaces_)
        {
            interface->setBusReference(oldName_);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: EndpointNameChangeCommandEx::redo()
    //-----------------------------------------------------------------------------
    void EndpointNameChangeCommandEx::redo()
    {
        QUndoCommand::redo();

        endpoint_->setName(newName_);
        foreach(QSharedPointer<AL_IPXACTModels::HierInterface> interface, activeIntefaces_)
        {
            interface->setBusReference(newName_);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: EndpointDescChangeCommandEx::EndpointDescChangeCommandEx()
    //-----------------------------------------------------------------------------
    EndpointDescChangeCommandEx::EndpointDescChangeCommandEx(ConnectionEndpointEx* endpoint,
        QString const& newDescription,
        QUndoCommand* parent)
        : QUndoCommand(parent),
        endpoint_(endpoint),
        oldDescription_(endpoint->description()),
        newDescription_(newDescription)
    {
    }

    //-----------------------------------------------------------------------------
    // Function: EndpointDescChangeCommandEx::~EndpointDescChangeCommandEx()
    //-----------------------------------------------------------------------------
    EndpointDescChangeCommandEx::~EndpointDescChangeCommandEx() {
    }

    //-----------------------------------------------------------------------------
    // Function: EndpointDescChangeCommandEx::undo()
    //-----------------------------------------------------------------------------
    void EndpointDescChangeCommandEx::undo()
    {
        endpoint_->setDescription(oldDescription_);
    }

    //-----------------------------------------------------------------------------
    // Function: EndpointDescChangeCommandEx::redo()
    //-----------------------------------------------------------------------------
    void EndpointDescChangeCommandEx::redo()
    {
        endpoint_->setDescription(newDescription_);
    }

    //-----------------------------------------------------------------------------
    // Function: EndpointDependencyDirectionChangeCommandEx::EndpointDependencyDirectionChangeCommandEx()
    //-----------------------------------------------------------------------------
    EndpointDependencyDirectionChangeCommandEx::EndpointDependencyDirectionChangeCommandEx(ConnectionEndpointEx* endpoint,
        AL_IPXACTModels::DependencyDirection newDir,
        QUndoCommand* parent)
        : QUndoCommand(parent),
        endpoint_(endpoint),
        oldDir_(endpoint->getApiInterface()->getDependencyDirection()),
        newDir_(newDir)
    {
    }

    //-----------------------------------------------------------------------------
    // Function: EndpointDependencyDirectionChangeCommandEx::~EndpointDependencyDirectionChangeCommandEx()
    //-----------------------------------------------------------------------------
    EndpointDependencyDirectionChangeCommandEx::~EndpointDependencyDirectionChangeCommandEx()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: EndpointDependencyDirectionChangeCommandEx::undo()
    //-----------------------------------------------------------------------------
    void EndpointDependencyDirectionChangeCommandEx::undo()
    {
        endpoint_->getApiInterface()->setDependencyDirection(oldDir_);
        endpoint_->updateInterface();
        endpoint_->revalidateConnections();
    }

    //-----------------------------------------------------------------------------
    // Function: EndpointDependencyDirectionChangeCommandEx::redo()
    //-----------------------------------------------------------------------------
    void EndpointDependencyDirectionChangeCommandEx::redo()
    {
        endpoint_->getApiInterface()->setDependencyDirection(newDir_);
        endpoint_->updateInterface();
        endpoint_->revalidateConnections();
    }

    //-----------------------------------------------------------------------------
    // Function: EndpointComDirectionChangeCommandEx::EndpointComDirectionChangeCommandEx()
    //-----------------------------------------------------------------------------
    EndpointComDirectionChangeCommandEx::EndpointComDirectionChangeCommandEx(ConnectionEndpointEx* endpoint,
        AL_IPXACTModels::DirectionTypes::Direction newDir,
        QUndoCommand* parent)
        : QUndoCommand(parent),
        endpoint_(endpoint),
        oldDir_(endpoint->getComInterface()->getDirection()),
        newDir_(newDir)
    {
    }

    //-----------------------------------------------------------------------------
    // Function: EndpointComDirectionChangeCommandEx::~EndpointComDirectionChangeCommandEx()
    //-----------------------------------------------------------------------------
    EndpointComDirectionChangeCommandEx::~EndpointComDirectionChangeCommandEx()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: EndpointComDirectionChangeCommandEx::undo()
    //-----------------------------------------------------------------------------
    void EndpointComDirectionChangeCommandEx::undo()
    {
        endpoint_->getComInterface()->setDirection(oldDir_);
        endpoint_->updateInterface();
        endpoint_->revalidateConnections();
    }

    //-----------------------------------------------------------------------------
    // Function: EndpointComDirectionChangeCommandEx::redo()
    //-----------------------------------------------------------------------------
    void EndpointComDirectionChangeCommandEx::redo()
    {
        endpoint_->getComInterface()->setDirection(newDir_);
        endpoint_->updateInterface();
        endpoint_->revalidateConnections();
    }

    //-----------------------------------------------------------------------------
    // Function: EndpointTransferTypeChangeCommandEx::EndpointTransferTypeChangeCommandEx()
    //-----------------------------------------------------------------------------
    EndpointTransferTypeChangeCommandEx::EndpointTransferTypeChangeCommandEx(ConnectionEndpointEx* endpoint,
        QString const& newTransferType,
        QUndoCommand* parent) :
        QUndoCommand(parent),
        endpoint_(endpoint),
        oldTransferType_(endpoint->getComInterface()->getTransferType()),
        newTransferType_(newTransferType)
    {
    }

    //-----------------------------------------------------------------------------
    // Function: EndpointTransferTypeChangeCommandEx::~EndpointTransferTypeChangeCommandEx()
    //-----------------------------------------------------------------------------
    EndpointTransferTypeChangeCommandEx::~EndpointTransferTypeChangeCommandEx()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: EndpointTransferTypeChangeCommandEx::undo()
    //-----------------------------------------------------------------------------
    void EndpointTransferTypeChangeCommandEx::undo()
    {
        endpoint_->getComInterface()->setTransferType(oldTransferType_);
        endpoint_->updateInterface();
        endpoint_->revalidateConnections();
    }

    //-----------------------------------------------------------------------------
    // Function: EndpointTransferTypeChangeCommandEx::redo()
    //-----------------------------------------------------------------------------
    void EndpointTransferTypeChangeCommandEx::redo()
    {
        endpoint_->getComInterface()->setTransferType(newTransferType_);
        endpoint_->updateInterface();
        endpoint_->revalidateConnections();
    }

    //-----------------------------------------------------------------------------
    // Function: EndpointPropertyValuesChangeCommandEx::EndpointPropertyValuesChangeCommandEx()
    //-----------------------------------------------------------------------------
    EndpointPropertyValuesChangeCommandEx::EndpointPropertyValuesChangeCommandEx(ConnectionEndpointEx* endpoint,
        QMap<QString, QString> const& newValues,
        QUndoCommand* parent)
        : QUndoCommand(parent),
        endpoint_(endpoint),
        oldValues_(endpoint->getComInterface()->getPropertyValues()),
        newValues_(newValues)
    {
    }

    //-----------------------------------------------------------------------------
    // Function: EndpointPropertyValuesChangeCommandEx::~EndpointPropertyValuesChangeCommandEx()
    //-----------------------------------------------------------------------------
    EndpointPropertyValuesChangeCommandEx::~EndpointPropertyValuesChangeCommandEx()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: EndpointPropertyValuesChangeCommandEx::undo()
    //-----------------------------------------------------------------------------
    void EndpointPropertyValuesChangeCommandEx::undo()
    {
        endpoint_->getComInterface()->setPropertyValues(oldValues_);
        endpoint_->updateInterface();
    }

    //-----------------------------------------------------------------------------
    // Function: EndpointPropertyValuesChangeCommandEx::redo()
    //-----------------------------------------------------------------------------
    void EndpointPropertyValuesChangeCommandEx::redo()
    {
        endpoint_->getComInterface()->setPropertyValues(newValues_);
        endpoint_->updateInterface();
    }

    //-----------------------------------------------------------------------------
    // Function: EndPointTypesCommandEx::EndPointTypesCommandEx()
    //-----------------------------------------------------------------------------
    EndPointTypesCommandEx::EndPointTypesCommandEx(ConnectionEndpointEx* endpoint, VLNV const& busType, VLNV const& absType,
        QString const& activeView, QUndoCommand* parent /* = 0 */) :
        QUndoCommand(parent),
        endpoint_(endpoint),
        oldBusType_(),
        oldAbsType_(),
        newBusType_(busType),
        newAbsType_(absType),
        activeView_(activeView)
    {
        if (endpoint_->getBusInterface() != 0)
        {
            oldBusType_ = endpoint_->getBusInterface()->getBusType();

            if (endpoint_->getBusInterface()->getAbstractionTypes())
            {
                QSharedPointer<AL_IPXACTModels::AbstractionType> abstraction =
                    endpoint_->getBusInterface()->getAbstractionContainingView(activeView);
                if (abstraction && abstraction->getAbstractionRef())
                {
                    oldAbsType_ = *abstraction->getAbstractionRef().data();
                }
            }

        }
    }

    //-----------------------------------------------------------------------------
    // Function: EndPointTypesCommandEx::~EndPointTypesCommandEx()
    //-----------------------------------------------------------------------------
    EndPointTypesCommandEx::~EndPointTypesCommandEx()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: EndPointTypesCommandEx::undo()
    //-----------------------------------------------------------------------------
    void EndPointTypesCommandEx::undo()
    {
        QUndoCommand::undo();

        setTypes(oldBusType_, oldAbsType_);

        endpoint_->updateInterface();
    }

    //-----------------------------------------------------------------------------
    // Function: EndPointTypesCommandEx::redo()
    //-----------------------------------------------------------------------------
    void EndPointTypesCommandEx::redo()
    {
        QUndoCommand::redo();

        setTypes(newBusType_, newAbsType_);

        endpoint_->updateInterface();
    }

    //-----------------------------------------------------------------------------
    // Function: EndPointTypesCommandEx::setTypes()
    //-----------------------------------------------------------------------------
    void EndPointTypesCommandEx::setTypes(VLNV const& busType, VLNV const& absType)
    {
        // Disconnect the connections.
        if (endpoint_->getBusInterface()->getInterfaceMode() != General::INTERFACE_MODE_COUNT)
        {
            foreach(GraphicsConnectionEx * conn, endpoint_->getConnections())
            {
                if (conn->endpoint1() != endpoint_)
                {
                    conn->endpoint1()->onDisconnect();
                }
                else
                {
                    conn->endpoint2()->onDisconnect();
                }
            }
        }

        endpoint_->getBusInterface()->setBusType(busType);

        if (endpoint_->getBusInterface())
        {
            QSharedPointer<AL_IPXACTModels::AbstractionType> abstraction =
                endpoint_->getBusInterface()->getAbstractionContainingView(activeView_);
            if (!abstraction)
            {
                QSharedPointer<AL_IPXACTModels::AbstractionType> newAbstraction(new AL_IPXACTModels::AbstractionType());
                endpoint_->getBusInterface()->getAbstractionTypes()->append(newAbstraction);
                abstraction = newAbstraction;
            }

            QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference> newVLNVReference;
            if (abstraction && abstraction->getAbstractionRef())
            {
                newVLNVReference = abstraction->getAbstractionRef();
            }
            else
            {
                newVLNVReference = QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference>(new AL_IPXACTModels::ConfigurableVLNVReference());
                abstraction->setAbstractionRef(newVLNVReference);
            }

            newVLNVReference->setVLNV(absType);
        }

        endpoint_->setTypeLocked(busType.isValid());

        // Undefined end points of the connections can now be defined.
        if (busType.isValid())
        {
            foreach(GraphicsConnectionEx * conn, endpoint_->getConnections())
            {
                if (conn->endpoint1() != endpoint_)
                {
                    conn->endpoint1()->onConnect(endpoint_);
                    conn->endpoint2()->onConnect(conn->endpoint1());
                }
                else
                {
                    conn->endpoint2()->onConnect(endpoint_);
                    conn->endpoint1()->onConnect(conn->endpoint2());
                }
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: EndPointPortMapCommandEx::EndPointPortMapCommandEx()
    //-----------------------------------------------------------------------------
    EndPointPortMapCommandEx::EndPointPortMapCommandEx(ConnectionEndpointEx* endpoint,
        QList< QSharedPointer<AL_IPXACTModels::PortMap> > newPortMaps, QUndoCommand* parent) :
        QUndoCommand(parent),
        endpoint_(endpoint),
        abstraction_(),
        oldPortMaps_(),
        newPortMaps_(newPortMaps)
    {
        QSharedPointer<AL_IPXACTModels::BusInterface> endPointBus = endpoint->getBusInterface();
        if (endPointBus && endPointBus->getAbstractionTypes() && endPointBus->getAbstractionTypes()->size() > 0)
        {
            abstraction_ = endPointBus->getAbstractionTypes()->first();
            if (abstraction_->getPortMaps())
            {
                foreach(QSharedPointer<AL_IPXACTModels::PortMap> oldMap, *abstraction_->getPortMaps())
                {
                    oldPortMaps_.append(oldMap);
                }
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: EndPointPortMapCommandEx::~EndPointPortMapCommandEx()
    //-----------------------------------------------------------------------------
    EndPointPortMapCommandEx::~EndPointPortMapCommandEx()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: EndPointPortMapCommandEx::undo()
    //-----------------------------------------------------------------------------
    void EndPointPortMapCommandEx::undo()
    {
        if (endpoint_->isBus())
        {
            abstraction_->getPortMaps()->clear();
            foreach(QSharedPointer<AL_IPXACTModels::PortMap> oldMap, oldPortMaps_)
            {
                abstraction_->getPortMaps()->append(oldMap);
            }

            endpoint_->updateInterface();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: EndPointPortMapCommandEx::redo()
    //-----------------------------------------------------------------------------
    void EndPointPortMapCommandEx::redo()
    {
        if (endpoint_->isBus())
        {
            abstraction_->getPortMaps()->clear();
            foreach(QSharedPointer<AL_IPXACTModels::PortMap> newMap, newPortMaps_)
            {
                abstraction_->getPortMaps()->append(newMap);
            }

            endpoint_->updateInterface();
        }
    }
}