//-----------------------------------------------------------------------------
// File: InterfacePortMapModel.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 16.05.2016
//
// Description:
// Table model for visualizing interface port maps.
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>

#include "InterfacePortMapModel.h"
#include <UI/Common/DesignDiagram.h>

#include "InterfacePortMapColumns.h"
















#include <UI/Common/graphicsItems/ComponentItem.h>
#include <UI/Common/graphicsItems/ConnectionEndpoint.h>



namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: InterfacePortMapModel::InterfacePortMapModel()
    // Changed: 10.12.2026 — Initialize _InstanceName for the Port maps sdc button log.
    //-----------------------------------------------------------------------------
    InterfacePortMapModel::InterfacePortMapModel(AL_KactusAPI::LibraryInterface* library, QObject* parent) :
        QAbstractTableModel(parent),
        libraryHandler_(library),
        mappingItems_(),
        componentFinder_(new AL_KactusAPI::ComponentParameterFinder(QSharedPointer<AL_IPXACTModels::Component>())),
        parser_(new AL_KactusAPI::IPXactSystemVerilogParser(componentFinder_)),
        activeInterfaces_(),
        endPoint_(),
        locked_(true),
        _InstanceName(),
        _ComponentInstance(nullptr)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: InterfacePortMapModel::~InterfacePortMapModel()
    //-----------------------------------------------------------------------------
    InterfacePortMapModel::~InterfacePortMapModel()
    {

    }
    //-----------------------------------------------------------------------------
    // Function: InterfacePortMapModel::setLock()
    //-----------------------------------------------------------------------------
    void InterfacePortMapModel::setLock(bool locked)
    {
        locked_ = locked;
    }

    //-----
    // Function: InterfacePortMapModel::DesignComponentInstance()
    // Date: 10.12.2026
    // Returns the design component instance stored for the sdc dialog signal.
    //-----
    AL_IPXACTModels::ComponentInstance* InterfacePortMapModel::DesignComponentInstance() const
    {
        return _ComponentInstance;
    }

    //-----
    // Function: InterfacePortMapModel::Design()
    // Date: 10.12.2026
    // Returns the diagram design that owns this endpoint. Does not copy it.
    //-----
    QSharedPointer<AL_IPXACTModels::Design> InterfacePortMapModel::Design() const
    {
        if (endPoint_ == nullptr)
        {
            return QSharedPointer<AL_IPXACTModels::Design>();
        }

        auto* diagram = dynamic_cast<DesignDiagram*>(endPoint_->scene());
        if (diagram == nullptr)
        {
            return QSharedPointer<AL_IPXACTModels::Design>();
        }

        return diagram->getDesign();
    }

    //-----------------------------------------------------------------------------
    // Function: InterfacePortMapModel::setData()
    //-----------------------------------------------------------------------------
    void InterfacePortMapModel::setInterfaceData(ConnectionEndpoint* busItem, QString const& activeView,
        QList<QSharedPointer<AL_IPXACTModels::ActiveInterface> > activeInterfaces)
    {
        beginResetModel();

        endPoint_ = busItem;
        mappingItems_.clear();
        activeInterfaces_.clear();

        // Changed: 10.12.2026 — Also store the design ComponentInstance pointer for
        // signalWindowDialogSdcPortMap. The design list keeps ownership.
        // Changed: 10.12.2026 — Remember the component instance name so the Port maps
        // sdc button can log it. Hierarchical endpoints have no encompassing component.
        _InstanceName.clear();
        _ComponentInstance = nullptr;
        if (busItem != nullptr && busItem->encompassingComp() != nullptr)
        {
            _InstanceName = busItem->encompassingComp()->name();
            _ComponentInstance = busItem->encompassingComp()->getComponentInstance().data();
        }

        if (busItem->isBus() && !busItem->isHierarchical())
        {
            activeInterfaces_ = activeInterfaces;
        }

        if (busItem && busItem->isBus() && busItem->getOwnerComponent() && busItem->getBusInterface())
        {
            QSharedPointer<AL_IPXACTModels::BusInterface> busInterface = busItem->getBusInterface();
            QList<QSharedPointer<AL_IPXACTModels::PortMap> > portMaps = busInterface->getPortMapsForView(activeView);

            // get the abstraction def for the interface
            VLNV absDefVLNV;
            QSharedPointer<AL_IPXACTModels::AbstractionType> abstraction = busInterface->getAbstractionContainingView(activeView);
            if (abstraction && abstraction->getAbstractionRef())
            {
                absDefVLNV = *abstraction->getAbstractionRef().data();
            }

            QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef;
            if (libraryHandler_->getDocumentType(absDefVLNV) == VLNV::ABSTRACTIONDEFINITION)
            {
                absDef = libraryHandler_->getModel(absDefVLNV).staticCast<AL_IPXACTModels::AbstractionDefinition>();
            }

            // get the component that contains the selected interface
            QSharedPointer<AL_IPXACTModels::Component> component = busItem->getOwnerComponent();
            componentFinder_->setComponent(component);

            foreach(QSharedPointer<AL_IPXACTModels::PortMap> portMap, portMaps)
            {
                if (portMap->getLogicalPort() && portMap->getPhysicalPort())
                {
                    MappingItem newItem;

                    QString logicalPortName = portMap->getLogicalPort()->name_;

                    newItem.logicalIsOk_ = absDef && absDef->hasPort(logicalPortName, busInterface->getInterfaceMode());

                    int logicalSize = 1;
                    // if the logical port is vectored
                    if (portMap->getLogicalPort()->range_)
                    {
                        QString logicalLeft = parser_->parseExpression(portMap->getLogicalPort()->range_->getLeft());
                        QString logicalRight = parser_->parseExpression(portMap->getLogicalPort()->range_->getRight());

                        logicalSize = abs(logicalLeft.toInt() - logicalRight.toInt()) + 1;

                        logicalPortName += "[" + logicalLeft + ".." + logicalRight + "]";
                    }

                    newItem.logicalPort_ = logicalPortName;

                    // display at least the name of physical port
                    QString physicalPortName = portMap->getPhysicalPort()->name_;
                    newItem.physicalPortName_ = physicalPortName;
                    newItem.physicalIsOk_ = (component && component->hasPort(physicalPortName));

                    int physicalSize = 1;

                    int physicalLeft = 0;
                    int physicalRight = 0;
                    QSharedPointer<AL_IPXACTModels::PortMap::PhysicalPort> physicalPort = portMap->getPhysicalPort();
                    if (portMap->getPhysicalPort()->partSelect_)
                    {
                        physicalLeft = parser_->parseExpression(physicalPort->partSelect_->getLeftRange()).toInt();
                        physicalRight = parser_->parseExpression(physicalPort->partSelect_->getRightRange()).toInt();

                        physicalSize = abs(physicalLeft - physicalRight) + 1;
                    }
                    // if port map does not contain physical vector but port is found on the component
                    else if (component->hasPort(physicalPortName))
                    {
                        QSharedPointer<AL_IPXACTModels::Port> componentPort = component->getPort(physicalPortName);

                        physicalLeft = parser_->parseExpression(componentPort->getLeftBound()).toInt();
                        physicalRight = parser_->parseExpression(componentPort->getRightBound()).toInt();

                        physicalSize = abs(physicalLeft - physicalRight) + 1;
                    }

                    physicalPortName += "[" + QString::number(physicalLeft) + ".." + QString::number(physicalRight) + "]";

                    if (logicalSize != physicalSize)
                    {
                        newItem.logicalIsOk_ = false;
                        newItem.physicalIsOk_ = false;
                    }

                    newItem.physicalPort_ = physicalPortName;

                    newItem.isExcluded_ = portIsExcluded(newItem.physicalPortName_);

                    mappingItems_.append(newItem);
                }
            }
        }

        endResetModel();
    }

    //-----------------------------------------------------------------------------
    // Function: InterfacePortMapModel::portIsExcluded()
    //-----------------------------------------------------------------------------
    bool InterfacePortMapModel::portIsExcluded(QString const& portName) const
    {
        foreach(QSharedPointer<AL_IPXACTModels::ActiveInterface> currentInterface, activeInterfaces_)
        {
            if (currentInterface->getExcludePorts()->contains(portName))
            {
                return true;
            }
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: InterfacePortMapModel::rowCount()
    //-----------------------------------------------------------------------------
    int InterfacePortMapModel::rowCount(QModelIndex const&) const
    {
        return mappingItems_.size();
    }

    //-----------------------------------------------------------------------------
    // Function: InterfacePortMapModel::columnCount()
    //-----------------------------------------------------------------------------
    int InterfacePortMapModel::columnCount(QModelIndex const& parent) const
    {
        if (parent.isValid())
        {
            return 0;
        }

        return InterfacePortMapColumns::INTERFACE_COLUMN_COUNT;
    }

    //-----------------------------------------------------------------------------
    // Function: InterfacePortMapModel::data()
    //-----------------------------------------------------------------------------
    QVariant InterfacePortMapModel::data(QModelIndex const& index, int role) const
    {
        if (!index.isValid() || index.row() < 0 || index.row() >= mappingItems_.size())
        {
            return QVariant();
        }

        if (role == Qt::DisplayRole)
        {
            if (index.column() == InterfacePortMapColumns::INTERFACE_LOGICAL_NAME)
            {
                return mappingItems_.at(index.row()).logicalPort_;
            }
            else if (index.column() == InterfacePortMapColumns::INTERFACE_PHYSICAL_NAME)
            {
                return mappingItems_.at(index.row()).physicalPort_;
            }
        }
        else if (role == Qt::CheckStateRole && index.column() == InterfacePortMapColumns::INTERFACE_EXCLUDE)
        {
            if (mappingItems_.at(index.row()).isExcluded_)
            {
                return Qt::Checked;
            }
            else
            {
                return Qt::Unchecked;
            }
        }
        else if (role == Qt::ForegroundRole)
        {
            if ((index.column() == InterfacePortMapColumns::INTERFACE_LOGICAL_NAME &&
                !mappingItems_.at(index.row()).logicalIsOk_) ||
                (index.column() == InterfacePortMapColumns::INTERFACE_PHYSICAL_NAME &&
                    !mappingItems_.at(index.row()).physicalIsOk_))
            {
                return KactusColors::ERROR;
            }
        }
        else if (role == Qt::BackgroundRole)
        {
            if (index.column() == InterfacePortMapColumns::INTERFACE_EXCLUDE &&
                (endPoint_->isHierarchical() || activeInterfaces_.isEmpty()))
            {
                return KactusColors::DISABLED_FIELD;
            }
            else
            {
                return KactusColors::REGULAR_FIELD;
            }
        }
        else if (role == Qt::ToolTipRole)
        {
            if (index.column() == InterfacePortMapColumns::INTERFACE_LOGICAL_NAME)
            {
                return mappingItems_.at(index.row()).logicalPort_;
            }
            else if (index.column() == InterfacePortMapColumns::INTERFACE_PHYSICAL_NAME)
            {
                return mappingItems_.at(index.row()).physicalPort_;
            }
            else
            {
                return QString("");
            }
        }
        // Changed: 10.12.2026 — Property column exposes the component instance name
        // for the sdc button click log.
        else if (role == Qt::UserRole && index.column() == InterfacePortMapColumns::INTERFACE_PROPERTY)
        {
            return _InstanceName;
        }

        return QVariant();
    }

    //-----------------------------------------------------------------------------
    // Function: InterfacePortMapModel::headerData()
    //-----------------------------------------------------------------------------
    QVariant InterfacePortMapModel::headerData(int section, Qt::Orientation orientation, int role) const
    {
        if (orientation == Qt::Horizontal && role == Qt::DisplayRole)
        {
            if (section == InterfacePortMapColumns::INTERFACE_LOGICAL_NAME)
            {
                return tr("Logical name");
            }
            else if (section == InterfacePortMapColumns::INTERFACE_PHYSICAL_NAME)
            {
                return tr("Physical name");
            }
            // Changed: 10.12.2026 — Header for the sdc button column.
            else if (section == InterfacePortMapColumns::INTERFACE_PROPERTY)
            {
                return tr("Property");
            }
            else if (section == InterfacePortMapColumns::INTERFACE_EXCLUDE)
            {
                return tr("Exclude");
            }
        }

        return QVariant();
    }

    //-----------------------------------------------------------------------------
    // Function: InterfacePortMapModel::setData()
    //-----------------------------------------------------------------------------
    bool InterfacePortMapModel::setData(const QModelIndex& index, const QVariant& value, int role)
    {
        if (locked_ || !index.isValid() || index.row() < 0 || index.row() >= mappingItems_.size())
        {
            return false;
        }

        if (role == Qt::CheckStateRole)
        {
            bool excludeValue = (value == Qt::Checked);

            mappingItems_[index.row()].isExcluded_ = excludeValue;

            foreach(QSharedPointer<AL_IPXACTModels::ActiveInterface> currentInterface, activeInterfaces_)
            {
                currentInterface->getExcludePorts()->removeAll(mappingItems_.at(index.row()).physicalPortName_);

                if (mappingItems_.at(index.row()).isExcluded_)
                {
                    currentInterface->getExcludePorts()->append(mappingItems_.at(index.row()).physicalPortName_);
                }
            }

            emit dataChanged(index, index);
            emit contentChanged();

            return true;
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: InterfacePortMapModel::flags()
    //-----------------------------------------------------------------------------
    Qt::ItemFlags InterfacePortMapModel::flags(const QModelIndex& index) const
    {
        if (!index.isValid())
        {
            return Qt::NoItemFlags;
        }

        Qt::ItemFlags itemFlags = Qt::NoItemFlags;

        // Changed: 10.12.2026 — Property column stays enabled while locked because the
        // sdc button only logs and does not edit the port map.
        if (index.column() == InterfacePortMapColumns::INTERFACE_PROPERTY)
        {
            itemFlags |= Qt::ItemIsEnabled;
        }
        else if (index.column() == InterfacePortMapColumns::INTERFACE_EXCLUDE)
        {
            if (endPoint_->isHierarchical() || activeInterfaces_.isEmpty())
            {
                itemFlags = Qt::NoItemFlags;
            }
            else
            {
                itemFlags |= Qt::ItemIsUserCheckable;

                if (!locked_)
                {
                    itemFlags |= Qt::ItemIsEnabled;
                }
            }
        }

        return itemFlags;
    }
};