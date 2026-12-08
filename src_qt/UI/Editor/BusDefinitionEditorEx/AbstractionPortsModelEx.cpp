#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: AbstractionPortsModelEx.cpp
//-----------------------------------------------------------------------------
// Project: AWM
// Author: P.H.G
// Date: 19.06.2024
//
// Description:
// Data model for the signals within abstraction definition.
//-----------------------------------------------------------------------------





















#include "LogicalPortColumns.h"
#include "AbstractionPortsModelEx.h"
#include <IPXACTModels/generaldeclarations.h>

namespace AL_UI
{


    namespace {

        const QList<LogicalPortColumns::Columns> extendLockedColumns({
            LogicalPortColumns::NAME,
            LogicalPortColumns::MODE,
            LogicalPortColumns::QUALIFIER,
            LogicalPortColumns::DIRECTION,
            LogicalPortColumns::INITIATIVE,
            LogicalPortColumns::KIND,
            LogicalPortColumns::BUSWIDTH,
            LogicalPortColumns::PROTOCOLTYPE,
            LogicalPortColumns::PAYLOADNAME,
            LogicalPortColumns::PAYLOADTYPE,
            LogicalPortColumns::PAYLOADEXTENSION
            });
    };

    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsModelEx::AbstractionPortsModelEx()
    //-----------------------------------------------------------------------------
    AbstractionPortsModelEx::AbstractionPortsModelEx(AL_KactusAPI::LibraryInterface* libraryAccess,
        AL_KactusAPI::PortAbstractionInterface* portInterface, 
        AL_KactusAPI::PortAbstractionInterface* extendInterface,
        QObject *parent):
    QAbstractTableModel(parent),
    busDefinition_(),
    libraryAccess_(libraryAccess),
    portInterface_(portInterface),
    extendInterface_(extendInterface)
    {

    }
    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsModelEx::rowCount()
    //-----------------------------------------------------------------------------
    int AbstractionPortsModelEx::rowCount(QModelIndex const& parent) const
    {
        if (parent.isValid())
        {
            return 0;
        }

        return portInterface_->itemCount();
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsModelEx::columnCount()
    //-----------------------------------------------------------------------------
    int AbstractionPortsModelEx::columnCount(QModelIndex const& parent) const
    {
	    if (parent.isValid())
        {
		    return 0;
        }

	    return LogicalPortColumns::COLUMN_COUNT;
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsModelEx::flags()
    //-----------------------------------------------------------------------------
    Qt::ItemFlags AbstractionPortsModelEx::flags(const QModelIndex& index) const
    {
        if (!index.isValid())
        {
            return Qt::NoItemFlags;
        }

        // Do not allow setting system groups for other than system mode.
        if (index.column() == LogicalPortColumns::SYSTEM_GROUP &&
            portInterface_->getMode(index.row()) != General::SYSTEM &&
            portInterface_->getSystemGroup(index.row()).empty())
        {
            return Qt::ItemIsEnabled | Qt::ItemIsSelectable;
        }

        // Do not allow setting data defined in extended abstraction definition.
        if (isLocked(index))
        {
            return Qt::ItemIsEnabled | Qt::ItemIsSelectable;
        }
    
        return Qt::ItemIsEditable | Qt::ItemIsEnabled | Qt::ItemIsSelectable;
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionWirePortsModel::headerData()
    //-----------------------------------------------------------------------------
    QVariant AbstractionPortsModelEx::headerData(int section, Qt::Orientation orientation, int role) const
    {
        if (role != Qt::DisplayRole && orientation == Qt::Horizontal)
        {
            return QVariant();
        }

        if (section == LogicalPortColumns::NAME)
        {		   
            return tr("Name");
        }
        else if (section == LogicalPortColumns::QUALIFIER)
        {
            return tr("Qualifier");
        }
        else if (section == LogicalPortColumns::WIDTH)
        {
            return tr("Width");
        }
        else if (section == LogicalPortColumns::DIRECTION)
        {
            return tr("Direction");
        }
        else if (section == LogicalPortColumns::MODE)
        {
            return tr("Mode");
        }
        else if (section == LogicalPortColumns::SYSTEM_GROUP)
        {
            return tr("System group");
        }
        else if (section == LogicalPortColumns::PRESENCE)
        {
            return tr("Presence");
        }
        else if (section == LogicalPortColumns::DEFAULT_VALUE)
        {
            return tr("Default value");
        }
        else if (section == LogicalPortColumns::DRIVER)
        {
            return tr("Driver");
        }
        else if (section == LogicalPortColumns::DESCRIPTION)
        {
            return tr("Description");
        }
        else if (section == LogicalPortColumns::INITIATIVE)
        {
            return tr("Initiative");
        }
        else if (section == LogicalPortColumns::KIND)
        {
            return tr("Kind");
        }
        else if (section == LogicalPortColumns::BUSWIDTH)
        {
            return tr("Bus width");
        }
        else if (section == LogicalPortColumns::PROTOCOLTYPE)
        {
            return tr("Protocol\ntype");
        }
        else if (section == LogicalPortColumns::PAYLOADNAME)
        {
            return tr("Payload\nname");
        }
        else if (section == LogicalPortColumns::PAYLOADTYPE)
        {
            return tr("Payload\ntype");
        }
        else if (section == LogicalPortColumns::PAYLOADEXTENSION)
        {
            return tr("Payload\nextension");
        }
        else
        {
            return QVariant();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsModelEx::data()
    //-----------------------------------------------------------------------------
    QVariant AbstractionPortsModelEx::data(QModelIndex const& index, int role) const
    {
        if (!index.isValid() || index.row() < 0 || index.row() >= portInterface_->itemCount())
        {
		    return QVariant();
        }
            
	    if (role == Qt::DisplayRole || role == Qt::ToolTipRole)
        {
            if (index.column() == LogicalPortColumns::NAME) 
            {
                QString logicalName = QString::fromStdString(portInterface_->getIndexedItemName(index.row()));
                if (logicalName.isEmpty())
                {
                    return "unnamed";
                }
                else
                {
                    return logicalName;
                }
            }
            else if (index.column() == LogicalPortColumns::QUALIFIER)
            {
                std::string portName = portInterface_->getIndexedItemName(index.row());
                return QString::fromStdString(portInterface_->GetPortQualifierString(portName));
            }
            else if (index.column() == LogicalPortColumns::WIDTH)
            {
                return QString::fromStdString(portInterface_->getWidth(index.row()));
            }
            else if (index.column() == LogicalPortColumns::DIRECTION)
            {
                return QString::fromStdString(portInterface_->getDirectionString(index.row()));
            }
            else if (index.column() == LogicalPortColumns::MODE)
            {
                return QString::fromStdString(portInterface_->getModeString(index.row()));
            }
            else if (index.column() == LogicalPortColumns::SYSTEM_GROUP)
            {
                return QString::fromStdString(portInterface_->getSystemGroup(index.row()));
            }
            else if (index.column() == LogicalPortColumns::PRESENCE)
            {
                return QString::fromStdString(portInterface_->getPresenceString(index.row()));
            }
            else if (index.column() == LogicalPortColumns::KIND)
            {
                return QString::fromStdString(portInterface_->getKind(index.row()));
            }
            else if (index.column() == LogicalPortColumns::INITIATIVE)
            {
                return QString::fromStdString(portInterface_->getInitiative(index.row()));
            }
            else if (index.column() == LogicalPortColumns::BUSWIDTH)
            {
                return QString::fromStdString(portInterface_->getBusWidthValue(index.row()));
            }
            else if (index.column() == LogicalPortColumns::DEFAULT_VALUE)
            {
                return QString::fromStdString(portInterface_->getDefaultValue(index.row()));
            }
            else if (index.column() == LogicalPortColumns::DRIVER)
            {
                return QString::fromStdString(portInterface_->getDriverString(index.row()));
            }
            else if (index.column() == LogicalPortColumns::DESCRIPTION)
            {
                std::string portName = portInterface_->getIndexedItemName(index.row());
                return QString::fromStdString(portInterface_->getDescription(portName));
            }
            else if ((index.column() == LogicalPortColumns::PROTOCOLTYPE ||
                index.column() == LogicalPortColumns::PAYLOADNAME ||
                index.column() == LogicalPortColumns::PAYLOADTYPE ||
                index.column() == LogicalPortColumns::PAYLOADEXTENSION) &&
                portInterface_->hasProtocol(index.row()))
            {
                if (index.column() == LogicalPortColumns::PROTOCOLTYPE)
                {
                    return QString::fromStdString(portInterface_->getProtocolType(index.row()));
                }
                else if (index.column() == LogicalPortColumns::PAYLOADNAME)
                {
                    return QString::fromStdString(portInterface_->getPayloadName(index.row()));
                }
                else if (index.column() == LogicalPortColumns::PAYLOADTYPE)
                {
                    return QString::fromStdString(portInterface_->getPayloadType(index.row()));
                }
                else if (index.column() == LogicalPortColumns::PAYLOADEXTENSION)
                {
                    return QString::fromStdString(portInterface_->getPayloadExtension(index.row()));
                }
            }
        }
        else if (role == Qt::ForegroundRole)
        {
            std::string portName = portInterface_->getIndexedItemName(index.row());
            General::InterfaceMode portMode = portInterface_->getMode(index.row());
            std::string portModeString = portInterface_->getModeString(index.row());

            if ((index.column() == LogicalPortColumns::NAME && QString::fromStdString(portName).isEmpty()) ||
                (index.column() == LogicalPortColumns::MODE &&
                (portMode == General::INTERFACE_MODE_COUNT ||
                    portInterface_->portHasMultiplesOfMasterOrSlave(portName, portModeString))))
            {
                return  KactusColors::ERROR;
            }
            else if (index.column() == LogicalPortColumns::SYSTEM_GROUP)
            {
                QString systemGroup = QString::fromStdString(portInterface_->getSystemGroup(index.row()));
                if (!busDefinition_ || (portMode == General::SYSTEM &&
                    !_CachedSystemGroups.contains(systemGroup)))
                {
                    return  KactusColors::ERROR;
                }
            }
            else if (index.column() == LogicalPortColumns::QUALIFIER &&
                hasExtendQualifierMismatch(portName))
            {
                return KactusColors::ERROR;
            }
            else if (isLocked(index))
            {
                return  KactusColors::DISABLED_TEXT;
            }
        }
        else if (role == Qt::DecorationRole && 
                 (index.column() == LogicalPortColumns::DIRECTION || index.column() == LogicalPortColumns::INITIATIVE))
        {
            std::string iconPath = portInterface_->getIconPathForSignal(index.row());
            if (!iconPath.empty())
            {
                return QIcon(QString::fromStdString(iconPath));
            }
        }
 

        return QVariant();
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsModelEx::setData()
    //-----------------------------------------------------------------------------
    bool AbstractionPortsModelEx::setData(QModelIndex const& index, QVariant const& value, int role)
    {
        QString newData = value.toString();
        QString oldData = data(index, Qt::DisplayRole).toString();

        if (!index.isValid() || index.row() < 0 || index.row() >= portInterface_->itemCount() || !(flags(index) & Qt::ItemIsEditable) || role != Qt::EditRole)
        {
            return false;
        }

        std::string portName = portInterface_->getIndexedItemName(index.row());
        if (index.column() == LogicalPortColumns::NAME)
        {
            QString newName = value.toString();

            portInterface_->setName(portName, newName.toStdString());
        }
        else if (index.column() == LogicalPortColumns::QUALIFIER)
        {
            QString newQualifier = value.toString();
            bool qualifierSet = false;
            if (newQualifier == General::WirePortQualifierUiNone)
            {
                qualifierSet = portInterface_->SetPortQualifier(portName, std::string());
            }
            else
            {
                qualifierSet = portInterface_->SetPortQualifier(portName, newQualifier.toStdString());
            }

            if (!qualifierSet)
            {
                return false;
            }
        }
        else if (index.column() == LogicalPortColumns::WIDTH)
        {
            portInterface_->setWidth(index.row(), value.toString().toStdString());
        }
        else if (index.column() == LogicalPortColumns::DEFAULT_VALUE)
        {
            portInterface_->setDefaultValue(index.row(), value.toString().toStdString());
        }
        else if (index.column() == LogicalPortColumns::MODE)
        {
            portInterface_->setMode(index.row(), value.toString().toStdString());
        }
        else if (index.column() == LogicalPortColumns::INITIATIVE)
        {
            portInterface_->setInitiative(index.row(), value.toString().toStdString());
        }
        else if (index.column() == LogicalPortColumns::KIND)
        {
            portInterface_->setKind(index.row(), value.toString().toStdString());
        }
        else if (index.column() == LogicalPortColumns::BUSWIDTH)
        {
            portInterface_->setBusWidth(index.row(), value.toString().toStdString());
        }
        else if (index.column() == LogicalPortColumns::SYSTEM_GROUP)
        {
            portInterface_->setSystemGroup(index.row(), value.toString().toStdString());
        }
        else if (index.column() == LogicalPortColumns::DIRECTION)
        {
            portInterface_->setDirection(index.row(), value.toString().toStdString());
        }
        else if (index.column() == LogicalPortColumns::PRESENCE)
        {
            portInterface_->setPresence(index.row(), value.toString().toStdString());
        }
        else if (index.column() == LogicalPortColumns::DRIVER)
        {
            portInterface_->setDriverType(index.row(), value.toString().toStdString());
        }
        else if (index.column() == LogicalPortColumns::PROTOCOLTYPE)
        {
            portInterface_->setProtocolType(index.row(), value.toString().toStdString());
        }
        else if (index.column() == LogicalPortColumns::PAYLOADNAME)
        {
            portInterface_->setPayloadName(index.row(), value.toString().toStdString());
        }
        else if (index.column() == LogicalPortColumns::PAYLOADTYPE)
        {
            portInterface_->setPayloadType(index.row(), value.toString().toStdString());
        }
        else if (index.column() == LogicalPortColumns::PAYLOADEXTENSION)
        {
            portInterface_->setPayloadExtension(index.row(), value.toString().toStdString());
        }
        else if (index.column() == LogicalPortColumns::DESCRIPTION)
        {
            portInterface_->setDescription(portName, value.toString().toStdString());
        }
        else
        {
            return false;
        }

        //! Indexing doesn't work correctly (select other than first index).
        QModelIndexList indexList;
        indexList.append(index);

        if (index.column() == LogicalPortColumns::NAME || index.column() == LogicalPortColumns::DEFAULT_VALUE ||
            index.column() == LogicalPortColumns::DRIVER || index.column() == LogicalPortColumns::QUALIFIER ||
            index.column() == LogicalPortColumns::DESCRIPTION)
        {
            for (int i = 0; i < portInterface_->itemCount(); ++i)
            {
                std::string comparisonName = portInterface_->getIndexedItemName(i);
                if (index.row() != i && portInterface_->portIsWire(portName) &&
                    portInterface_->portIsWire(comparisonName) &&
                    portName == comparisonName)
                {
                    QModelIndex signalIndex = index.sibling(i, index.column());
                    indexList.append(signalIndex);
                }
            }
        }

        sendDataChangeForAllChangedItems(indexList);
        invalidateDisplayCaches();
        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsModelEx::sendDataChangeForAllChangedItems()
    //-----------------------------------------------------------------------------
    void AbstractionPortsModelEx::sendDataChangeForAllChangedItems(QModelIndexList changedIndexes)
    {
        QModelIndex firstIndex = changedIndexes.first();
        QModelIndex lastIndex = changedIndexes.last();

        for (QModelIndex const& currentIndex : changedIndexes)
        {
            if (currentIndex.row() < firstIndex.row())
            {
                firstIndex = currentIndex;
            }
            else if (currentIndex.row() > lastIndex.row())
            {
                lastIndex = currentIndex;
            }
        }

        emit dataChanged(firstIndex, lastIndex);
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsModelEx::resetPortModel()
    //-----------------------------------------------------------------------------
    void AbstractionPortsModelEx::resetPortModel()
    {
        beginResetModel();
        endResetModel();
        invalidateDisplayCaches();
    }


    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsModelEx::setExtendedPorts()
    //-----------------------------------------------------------------------------
    void AbstractionPortsModelEx::setExtendedPorts()
    {
        beginResetModel();
        for (auto const& port : extendInterface_->getItemNames())
        {
            if (extendInterface_->portIsWire(port))
            {
                extendWireMode(port, General::MASTER);
                extendWireMode(port, General::SLAVE);

                for (auto const& systemGroup : extendInterface_->getSystemGroupsForPort(port))
                {
                    extendWireMode(port, General::SYSTEM, systemGroup);
                }
            }
            else if (extendInterface_->portIsTransactional(port))
            {
                extendTransactionalMode(port, General::MASTER);
                extendTransactionalMode(port, General::SLAVE);

                for (auto const& systemGroup : extendInterface_->getSystemGroupsForPort(port))
                {
                    extendTransactionalMode(port, General::SYSTEM, systemGroup);
                }
            }
        }

        endResetModel();
        invalidateDisplayCaches();
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsModelEx::removeExtendedPorts()
    //-----------------------------------------------------------------------------
    void AbstractionPortsModelEx::removeExtendedPorts()
    {
        for (int i = portInterface_->itemCount() - 1; i >= 0; --i)
        {
            if (isExtendedRow(i))
            {
                portInterface_->removeSignal(i);
            }
        }

        invalidateDisplayCaches();
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsModelEx::onResetExtendPorts()
    //-----------------------------------------------------------------------------
    void AbstractionPortsModelEx::onResetExtendPorts()
    {
        setExtendedPorts();
        emit contentChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsModelEx::setBusDef()
    //-----------------------------------------------------------------------------
    void AbstractionPortsModelEx::setBusDef(QSharedPointer<AL_IPXACTModels::BusDefinition> busDefinition)
    {
        busDefinition_ = busDefinition;
        invalidateDisplayCaches();
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsModelEx::addWireSignal()
    //-----------------------------------------------------------------------------
    void AbstractionPortsModelEx::addWireSignal()
    {
        int itemCount = portInterface_->itemCount();
        beginInsertRows(QModelIndex(), itemCount, itemCount);
        portInterface_->addWirePort();
        endInsertRows();

        invalidateDisplayCaches();
        emit contentChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsModelEx::addTransactionalSignal()
    //-----------------------------------------------------------------------------
    void AbstractionPortsModelEx::addTransactionalSignal()
    {
        int itemCount = portInterface_->itemCount();
        beginInsertRows(QModelIndex(), itemCount, itemCount);
        portInterface_->addTransactionalPort();
        endInsertRows();

        invalidateDisplayCaches();
        emit contentChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsModelEx::addMaster()
    //-----------------------------------------------------------------------------
    void AbstractionPortsModelEx::addMaster(QModelIndexList const& indexes)
    {
        createNewSignal(General::MASTER, indexes);
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsModelEx::addSlave()
    //-----------------------------------------------------------------------------
    void AbstractionPortsModelEx::addSlave(QModelIndexList const& indexes)
    {
        createNewSignal(General::SLAVE, indexes);
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsModelEx::createNewSignal()
    //-----------------------------------------------------------------------------
    void AbstractionPortsModelEx::createNewSignal(General::InterfaceMode newSignalMode,
        QModelIndexList const& selection)
    {
        QVector<int> targetSignals = getSelectedSignalRows(selection);
        QVector<std::string> visitedPorts;

        beginResetModel();

        for (auto signalIndex : targetSignals)
        {
            std::string portName = portInterface_->getIndexedItemName(signalIndex);        
            if (!visitedPorts.contains(portName))
            {
                visitedPorts.append(portName);
                if (portInterface_->portIsWire(portName))
                {
                    portInterface_->addModeSpecificWireSignal(portName, newSignalMode);
                }
                else 
                {
                    portInterface_->addModeSpecificTransactionalSignal(portName, newSignalMode);
                }
            }
        }

        endResetModel();

        invalidateDisplayCaches();
        emit contentChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsModelEx::getSelectedSignalRows()
    //-----------------------------------------------------------------------------
    QVector<int> AbstractionPortsModelEx::getSelectedSignalRows(QModelIndexList const& selection)
    {
        QVector<int> targetSignalRows;

        // Find all ports that match given indexes.
        for(auto const& index : selection)
        {
            int indexRow = index.row();
            if (0 <= indexRow && indexRow <= portInterface_->itemCount())
            {
                if (!targetSignalRows.contains(indexRow))
                {
                    targetSignalRows.append(indexRow);
                }
            }
        }

        return targetSignalRows;
    }


    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsModelEx::addSystem()
    //-----------------------------------------------------------------------------
    void AbstractionPortsModelEx::addSystem(QModelIndexList const& indexes)
    {
        createNewSignal(General::SYSTEM, indexes);
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsModelEx::addAllSystems()
    //-----------------------------------------------------------------------------
    void AbstractionPortsModelEx::addAllSystems(QModelIndexList const& indexes)
    {
        QVector<int> targetSignals = getSelectedSignalRows(indexes);

        beginResetModel();

        for (auto const& signalIndex : targetSignals)
        {
            std::string portName = portInterface_->getIndexedItemName(signalIndex);
            for (auto group : getMissingSystemGroupsForSignal(signalIndex))
            {
                if (portInterface_->portIsWire(portName))
                {
                    portInterface_->addWireSystemSignal(portName, group.toStdString());
                }
                else
                {
                    portInterface_->addTransactionalSystemSignal(portName, group.toStdString());
                }
            }
        }

        endResetModel();
        invalidateDisplayCaches();
        emit contentChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsModelEx::getMissingSystemGroupsForSignal()
    //-----------------------------------------------------------------------------
    QStringList AbstractionPortsModelEx::getMissingSystemGroupsForSignal(int const& signalIndex) const
    {
        QStringList missingSystemGroups = _CachedSystemGroups;

        for (auto currentSystem :
            portInterface_->getSystemGroupsForPort(portInterface_->getIndexedItemName(signalIndex)))
        {
            missingSystemGroups.removeAll(QString::fromStdString(currentSystem));
        }

        return missingSystemGroups;
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionWirePortsModel::onRemoveItem()
    //-----------------------------------------------------------------------------
    void AbstractionPortsModelEx::onRemoveItem(QModelIndex const& index)
    {
        int indexRow = index.row();
        if (0 <= index.row() && index.row() <= portInterface_->itemCount())
        {
            QString removedName = QString::fromStdString(portInterface_->getIndexedItemName(indexRow));
            General::InterfaceMode removedMode = portInterface_->getMode(indexRow);

            beginRemoveRows(QModelIndex(), index.row(), index.row());

            portInterface_->removeSignal(indexRow);

            endRemoveRows();

            invalidateDisplayCaches();
            emit contentChanged();
            emit portRemoved(removedName, removedMode);      
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionWirePortsModel::isLocked()
    //-----------------------------------------------------------------------------
    bool AbstractionPortsModelEx::isLocked(QModelIndex const& index) const
    {
        if (!extendLockedColumns.contains(LogicalPortColumns::Columns(index.column())) ||
            !isExtendedRow(index.row()))
        {
            return false;
        }

        if (index.column() == LogicalPortColumns::QUALIFIER &&
            hasExtendQualifierMismatch(portInterface_->getIndexedItemName(index.row())))
        {
            return false;
        }

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsModelEx::hasMatchingExtendPort()
    //-----------------------------------------------------------------------------
    bool AbstractionPortsModelEx::hasMatchingExtendPort(std::string const& portName) const
    {
        return isExtendInterfaceReady() && extendInterface_->HasPort(portName);
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsModelEx::hasExtendQualifierMismatch()
    //-----------------------------------------------------------------------------
    bool AbstractionPortsModelEx::hasExtendQualifierMismatch(std::string const& portName) const
    {
        if (!isExtendInterfaceReady())
        {
            return false;
        }

        if (_QualifierMismatchByPort.size() != portInterface_->getItemNames().size())
        {
            const_cast<AbstractionPortsModelEx*>(this)->rebuildQualifierMismatchCache();
        }

        auto mismatchEntry = _QualifierMismatchByPort.find(portName);
        if (mismatchEntry == _QualifierMismatchByPort.end())
        {
            return false;
        }

        return mismatchEntry->second;
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionWirePortsModel::isExtended()
    //-----------------------------------------------------------------------------
    bool AbstractionPortsModelEx::isExtendedRow(int row) const
    {
        if (!isExtendInterfaceReady())
        {
            return false;
        }

        if (row < 0 || row >= _IsExtendedRowByIndex.size())
        {
            if (_IsExtendedRowByIndex.size() != portInterface_->itemCount())
            {
                const_cast<AbstractionPortsModelEx*>(this)->rebuildExtendedRowCache();
            }
        }

        if (row < 0 || row >= _IsExtendedRowByIndex.size())
        {
            return false;
        }

        return _IsExtendedRowByIndex.at(row);
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsModelEx::extendWireMode()
    //
    // Merges a single wire-port interface mode from the parent abstraction
    // (extendInterface_) into the child abstraction being edited (portInterface_).
    // Invoked by setExtendedPorts() for each parent port and for master, slave, and
    // onSystem (per system group) modes.
    //
    // A mode row is added to the child only when the parent defines that mode and
    // the child does not already have it (portHasMode). Existing child rows are
    // left untouched so that port-level attributes such as qualifier and direction
    // defined in the child XML are preserved. Parent direction is copied onto newly
    // merged rows; parent qualifier is copied only when the logical port is new
    // (SetPortQualifier), because qualifier is port-wide under wire/transactional.
    //
    // @param port         Logical port name shared by parent and child.
    // @param mode         Bus interface mode to merge (MASTER, SLAVE, or SYSTEM).
    // @param systemGroup  System group name when mode is SYSTEM; empty otherwise.
    //-----------------------------------------------------------------------------
    void AbstractionPortsModelEx::extendWireMode(
        std::string const& port, 
        General::InterfaceMode mode,
        std::string const& systemGroup)
    {
        // Parent must define this port/mode; otherwise there is nothing to inherit.
        int extendIndex = extendInterface_->getItemIndex(port, mode, systemGroup);

        if (extendIndex != -1)
        {
            std::string modeString = General::interfaceMode2Str(mode).toStdString();

#ifdef _DEBUG
            if (port == "AWREGION")
            {
                int childIndex = portInterface_->getItemIndex(port, mode, systemGroup);
                QString childQualifier = portInterface_->HasPort(port)
                    ? QString::fromStdString(portInterface_->GetPortQualifierString(port))
                    : QStringLiteral("<none>");
                QString parentQualifier = extendInterface_->HasPort(port)
                    ? QString::fromStdString(extendInterface_->GetPortQualifierString(port))
                    : QStringLiteral("<none>");

                ALOGD(
                    QStringLiteral(
                        "childVLNV=%1 parentVLNV=%2 mode=%3 port=%4 childIdx=%5 parentIdx=%6 childQual=%7 parentQual=%8")
                    .arg(portInterface_->getVlnv().toString())
                    .arg(extendInterface_->getVlnv().toString())
                    .arg(QString::fromStdString(modeString))
                    .arg(QString::fromStdString(port))
                    .arg(childIndex)
                    .arg(extendIndex)
                    .arg(childQualifier)
                    .arg(parentQualifier));
            }
#endif

            // Skip modes already present in the child; do not overwrite child attributes.
            if (portInterface_->portHasMode(port, modeString, systemGroup) == false)
            {
                bool const portExisted = portInterface_->HasPort(port);

                if (mode == General::SYSTEM)
                {
                    portInterface_->addWireSystemSignal(port, systemGroup);
                }
                else
                {
                    portInterface_->addModeSpecificWireSignal(port, mode);
                }

                portInterface_->setDescription(port, extendInterface_->getDescription(port));

                int index = portInterface_->getItemIndex(port, mode, systemGroup);

                // Apply parent mode-specific wire attributes only to the row just added above.
                portInterface_->setDirection(index, extendInterface_->getDirectionString(extendIndex));

                // Qualifier is port-wide; copy from parent only when the logical port is new.
                if (!portExisted)
                {
                    portInterface_->SetPortQualifier(port, extendInterface_->GetPortQualifierString(port));
                }
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsModelEx::extendTransactionalMode()
    //-----------------------------------------------------------------------------
    void AbstractionPortsModelEx::extendTransactionalMode(std::string const& port, General::InterfaceMode mode,
        std::string const& systemGroup)
    {
        int extendIndex = extendInterface_->getItemIndex(port, mode, systemGroup);

        if (extendIndex != -1)
        {
            std::string modeString = General::interfaceMode2Str(mode).toStdString();

            if (portInterface_->portHasMode(port, modeString, systemGroup) == false)
            {
                bool const portExisted = portInterface_->HasPort(port);

                if (mode == General::SYSTEM)
                {
                    portInterface_->addTransactionalSystemSignal(port, systemGroup);
                }
                else
                {
                    portInterface_->addModeSpecificTransactionalSignal(port, mode);
                }

                portInterface_->setDescription(port, extendInterface_->getDescription(port));

                int index = portInterface_->getItemIndex(port, mode, systemGroup);

                if (!portExisted)
                {
                    portInterface_->SetPortQualifier(port, extendInterface_->GetPortQualifierString(port));
                }

                portInterface_->setInitiative(index, extendInterface_->getInitiative(extendIndex));
                portInterface_->setKind(index, extendInterface_->getKind(extendIndex));
                portInterface_->setBusWidth(index, extendInterface_->getBusWidthValue(extendIndex));

                portInterface_->setProtocolType(index, extendInterface_->getProtocolType(extendIndex));
                portInterface_->setPayloadName(index, extendInterface_->getPayloadName(extendIndex));
                portInterface_->setPayloadType(index, extendInterface_->getPayloadType(extendIndex));
                portInterface_->setPayloadExtension(index, extendInterface_->getPayloadExtension(extendIndex));
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsModelEx::invalidateDisplayCaches()
    //-----------------------------------------------------------------------------
    void AbstractionPortsModelEx::invalidateDisplayCaches()
    {
        rebuildSystemGroupsCache();
        rebuildQualifierMismatchCache();
        rebuildExtendedRowCache();
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsModelEx::rebuildSystemGroupsCache()
    //-----------------------------------------------------------------------------
    void AbstractionPortsModelEx::rebuildSystemGroupsCache()
    {
        _CachedSystemGroups.clear();
        if (busDefinition_)
        {
            _CachedSystemGroups =
                AL_KactusAPI::BusDefinitionUtils::getSystemGroups(busDefinition_, libraryAccess_);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsModelEx::rebuildQualifierMismatchCache()
    //-----------------------------------------------------------------------------
    void AbstractionPortsModelEx::rebuildQualifierMismatchCache()
    {
        _QualifierMismatchByPort.clear();

        if (!isExtendInterfaceReady())
        {
            return;
        }

        for (auto const& portName : portInterface_->getItemNames())
        {
            bool mismatch = false;
            if (hasMatchingExtendPort(portName) && portInterface_->HasPort(portName))
            {
                mismatch = portInterface_->GetPortQualifier(portName) !=
                    extendInterface_->GetPortQualifier(portName);
            }

            _QualifierMismatchByPort.emplace(portName, mismatch);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsModelEx::rebuildExtendedRowCache()
    //-----------------------------------------------------------------------------
    void AbstractionPortsModelEx::rebuildExtendedRowCache()
    {
        _IsExtendedRowByIndex.clear();

        if (!isExtendInterfaceReady())
        {
            return;
        }

        int const itemCount = portInterface_->itemCount();
        _IsExtendedRowByIndex.resize(itemCount);

        for (int row = 0; row < itemCount; ++row)
        {
            _IsExtendedRowByIndex[row] = extendInterface_->portHasMode(
                portInterface_->getIndexedItemName(row),
                portInterface_->getModeString(row),
                portInterface_->getSystemGroup(row));
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsModelEx::updateQualifierMismatchForPort()
    //-----------------------------------------------------------------------------
    void AbstractionPortsModelEx::updateQualifierMismatchForPort(std::string const& portName)
    {
        if (!isExtendInterfaceReady())
        {
            _QualifierMismatchByPort.erase(portName);
            return;
        }

        bool mismatch = false;
        if (hasMatchingExtendPort(portName) && portInterface_->HasPort(portName))
        {
            mismatch = portInterface_->GetPortQualifier(portName) !=
                extendInterface_->GetPortQualifier(portName);
        }

        _QualifierMismatchByPort[portName] = mismatch;
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsModelEx::isExtendInterfaceReady()
    //-----------------------------------------------------------------------------
    bool AbstractionPortsModelEx::isExtendInterfaceReady() const
    {
        return extendInterface_ != nullptr && extendInterface_->getVlnv().isValid();
    }

}; // end of 'namespace AL_UI'