#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: BusInterfaceInterface.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 17.02.2021
//
// Description:
// Interface for accessing bus interfaces.
//-----------------------------------------------------------------------------

#include "BusInterfaceInterface.h"








//#include <TransparentBridgeInterface.h>
//#include <AbstractionTypeInterface.h>
//#include <ParametersInterface.h>
//#include <FileSetInterface.h>
//#include <MemoryMapInterface.h>

#include "TransparentBridgeInterface.h"
#include "AbstractionTypeInterface.h"
#include "ParametersInterface.h"
#include "FileSetInterface.h"
#include "MemoryMapInterface.h"





namespace
{
    QString const DEFAULT_NAME = QLatin1String("bus_interface");
    QString const DEFAULT_FILEGROUP = QLatin1String("default");
};

namespace AL_KactusAPI
{

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::BusInterfaceInterface()
    //-----------------------------------------------------------------------------
    BusInterfaceInterface::BusInterfaceInterface(
        QSharedPointer<AL_KactusAPI::Validator::BusInterfaceValidator> busValidator,
        QSharedPointer<ExpressionParser> expressionParser, QSharedPointer<ExpressionFormatter> expressionFormatter):
    ParameterizableInterface(expressionParser, expressionFormatter),
    NameGroupInterface(),
    busInterfaces_(0),
    busValidator_(busValidator),
    bridgeInterface_(0),
    fileSetInterface_(0),
    mapInterface_(0),
    abstractionTypeInterface_(0),
    parameterInterface_(0)
    {

    }

    
    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::setFileSetInterface()
    //-----------------------------------------------------------------------------
    void BusInterfaceInterface::setFileSetInterface(FileSetInterface* newFileSetInterface)
    {
        fileSetInterface_ = newFileSetInterface;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::setMemoryMapInterface()
    //-----------------------------------------------------------------------------
    void BusInterfaceInterface::setMemoryMapInterface(MemoryMapInterface* newMapInterface)
    {
        mapInterface_ = newMapInterface;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::setAbstractionTypeInterface()
    //-----------------------------------------------------------------------------
    void BusInterfaceInterface::setAbstractionTypeInterface(AbstractionTypeInterface* newAbstractionTypeInterface)
    {
        abstractionTypeInterface_ = newAbstractionTypeInterface;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::setTransparentBridgeInterface()
    //-----------------------------------------------------------------------------
    void BusInterfaceInterface::setTransparentBridgeInterface(TransparentBridgeInterface* newBridgeInterface)
    {
        bridgeInterface_ = newBridgeInterface;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::setParameterInterface()
    //-----------------------------------------------------------------------------
    void BusInterfaceInterface::setParameterInterface(ParametersInterface* newParameterInterface)
    {
        parameterInterface_ = newParameterInterface;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::setBusInterfaces()
    //-----------------------------------------------------------------------------
    void BusInterfaceInterface::setBusInterfaces(QSharedPointer<AL_IPXACTModels::Component> newComponent)
    {
        busInterfaces_ = newComponent->getBusInterfaces();

        if (fileSetInterface_ != NULL)
        {
            fileSetInterface_->setFileSets(newComponent->getFileSets());
        }
        if (mapInterface_ != NULL)
        {
            mapInterface_->setMemoryMaps(newComponent);
        }

        busValidator_->componentChange(newComponent,
            newComponent->getChoices(), 
            newComponent->getViews(), 
            newComponent->getPorts(),
            newComponent->getAddressSpaces(), 
            newComponent->getMemoryMaps(), 
            busInterfaces_,
            newComponent->getFileSets(), 
            newComponent->getRemapStates());
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::setupSubInterfaces()
    //-----------------------------------------------------------------------------
    void BusInterfaceInterface::setupSubInterfaces(std::string const& busName)
    {
        QSharedPointer<AL_IPXACTModels::BusInterface> selectedBus = getBusInterface(busName);
        if (selectedBus)
        {
            // 05.06.2026: Sync PortMapValidator bus name when user selects a bus interface.
            if (busValidator_)
            {
                QSharedPointer<AL_KactusAPI::Validator::PortMapValidator> portMapValidator =
                    busValidator_->getAbstractionValidator()->getPortMapValidator();
                if (portMapValidator)
                {
                    portMapValidator->ContainingBusNameChanged(QString::fromStdString(busName));
                }
            }

            if (selectedBus->getInterfaceMode() == General::SLAVE)
            {
                bridgeInterface_->setBridges(selectedBus->getSlave()->getBridges());
            }
            else
            {
                bridgeInterface_->setBridges(QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::TransparentBridge> > >());
            }

            General::InterfaceMode busMode = getActiveMode(busName);
            QString systemGroup = getActiveSystemGroup(busName);

            abstractionTypeInterface_->setAbstractionTypes(selectedBus->getAbstractionTypes(), busMode, systemGroup);
            parameterInterface_->setParameters(selectedBus->getParameters());
        }
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getActiveMode()
    //-----------------------------------------------------------------------------
    General::InterfaceMode BusInterfaceInterface::getActiveMode(std::string const& busName) const
    {
        General::InterfaceMode busMode = getMode(busName);
        if (busMode == General::MONITOR)
        {
            busMode = getMonitorMode(busName);
        }

        return busMode;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getActiveSystemGroup()
    //-----------------------------------------------------------------------------
    QString BusInterfaceInterface::getActiveSystemGroup(std::string const& busName) const
    {
        std::string systemGroup = getSystemGroup(busName);
        General::InterfaceMode busMode = getMode(busName);
        if (busMode == General::MONITOR)
        {
            systemGroup = getMonitorGroup(busName);
        }

        return QString::fromStdString(systemGroup);
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getBusInterface()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::BusInterface> BusInterfaceInterface::getBusInterface(std::string const& busName) const
    {
        QString busNameQ = QString::fromStdString(busName);
        for (auto bus : *busInterfaces_)
        {
            if (bus->name() == busNameQ)
            {
                return bus;
            }
        }

        return QSharedPointer<AL_IPXACTModels::BusInterface>();
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getMasterInterface()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::MasterInterface> BusInterfaceInterface::getMasterInterface(std::string const& busName) const
    {
        QSharedPointer<AL_IPXACTModels::MasterInterface> selectedMaster;

        QSharedPointer<AL_IPXACTModels::BusInterface> selectedBus = getBusInterface(busName);
        if (selectedBus)
        {
            selectedMaster = selectedBus->getMaster();
        }

        return selectedMaster;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::createMasterForBusInterface()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::MasterInterface> BusInterfaceInterface::createMasterForBusInterface(std::string const& busName)
    {
        QSharedPointer<AL_IPXACTModels::MasterInterface> selectedMaster = getMasterInterface(busName);
        if (!selectedMaster)
        {
            QSharedPointer<AL_IPXACTModels::BusInterface> containingBus = getBusInterface(busName);
            if (containingBus)
            {
                selectedMaster = QSharedPointer<AL_IPXACTModels::MasterInterface>(new AL_IPXACTModels::MasterInterface());
                containingBus->setMaster(selectedMaster);
            }
        }

        return selectedMaster;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getSlaveInterface()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::SlaveInterface> BusInterfaceInterface::getSlaveInterface(std::string const& busName) const
    {
        QSharedPointer<AL_IPXACTModels::SlaveInterface> selectedSlave;

        QSharedPointer<AL_IPXACTModels::BusInterface> selectedBus = getBusInterface(busName);
        if (selectedBus)
        {
            selectedSlave = selectedBus->getSlave();
        }

        return selectedSlave;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::createSlaveForBusInterface()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::SlaveInterface> BusInterfaceInterface::createSlaveForBusInterface(std::string const& busName)
    {
        QSharedPointer<AL_IPXACTModels::SlaveInterface> selectedSlave = getSlaveInterface(busName);
        if (!selectedSlave)
        {
            QSharedPointer<AL_IPXACTModels::BusInterface> containingBus = getBusInterface(busName);
            if (containingBus)
            {
                selectedSlave = QSharedPointer<AL_IPXACTModels::SlaveInterface>(new AL_IPXACTModels::SlaveInterface());
                containingBus->setSlave(selectedSlave);
            }
        }

        return selectedSlave;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getMirroredSlaveInterface()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::MirroredSlaveInterface> BusInterfaceInterface::getMirroredSlaveInterface(std::string const& busName)
    const
    {
        QSharedPointer<AL_IPXACTModels::MirroredSlaveInterface> selectedMirrorSlave;

        QSharedPointer<AL_IPXACTModels::BusInterface> selectedBus = getBusInterface(busName);
        if (selectedBus)
        {
            selectedMirrorSlave = selectedBus->getMirroredSlave();
        }

        return selectedMirrorSlave;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::createMirrorSlaveForBusInterface()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::MirroredSlaveInterface> BusInterfaceInterface::createMirrorSlaveForBusInterface(
        std::string const& busName)
    {
        QSharedPointer<AL_IPXACTModels::MirroredSlaveInterface> mirrorSlave = getMirroredSlaveInterface(busName);
        if (!mirrorSlave)
        {
            QSharedPointer<AL_IPXACTModels::BusInterface> containingBus = getBusInterface(busName);
            if (containingBus)
            {
                mirrorSlave = QSharedPointer<AL_IPXACTModels::MirroredSlaveInterface>(new AL_IPXACTModels::MirroredSlaveInterface());
                containingBus->setMirroredSlave(mirrorSlave);
            }
        }

        return mirrorSlave;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getMonitorInterface()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::BusInterface::MonitorInterface> BusInterfaceInterface::getMonitorInterface(
        std::string const& busName) const
    {
        QSharedPointer<AL_IPXACTModels::BusInterface::MonitorInterface> selectedMonitor;

        QSharedPointer<AL_IPXACTModels::BusInterface> selectedBus = getBusInterface(busName);
        if (selectedBus)
        {
            selectedMonitor = selectedBus->getMonitor();
        }

        return selectedMonitor;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::createMonitorForBusInterface()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::BusInterface::MonitorInterface> BusInterfaceInterface::createMonitorForBusInterface(
        std::string const& busName)
    {
        QSharedPointer<AL_IPXACTModels::BusInterface::MonitorInterface> selectedMonitor = getMonitorInterface(busName);
        if (!selectedMonitor)
        {
            QSharedPointer<AL_IPXACTModels::BusInterface> containingBus = getBusInterface(busName);
            if (containingBus)
            {
                selectedMonitor = QSharedPointer<AL_IPXACTModels::BusInterface::MonitorInterface>(new AL_IPXACTModels::BusInterface::MonitorInterface());
                containingBus->setMonitor(selectedMonitor);
            }
        }

        return selectedMonitor;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getItemIndex()
    //-----------------------------------------------------------------------------
    int BusInterfaceInterface::getItemIndex(std::string const& itemName) const
    {
        QString itemNameQ = QString::fromStdString(itemName);
        for (int i = 0; i < busInterfaces_->size(); ++i)
        {
            if (busInterfaces_->at(i)->name() == itemNameQ)
            {
                return i;
            }
        }

        return -1;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getIndexedItemName()
    //-----------------------------------------------------------------------------
    std::string BusInterfaceInterface::getIndexedItemName(int const& itemIndex) const
    {
        std::string portName = "";
        if (itemIndex >= 0 && itemIndex < itemCount())
        {
            portName = busInterfaces_->at(itemIndex)->name().toStdString();
        }

        return portName;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::itemCount()
    //-----------------------------------------------------------------------------
    int BusInterfaceInterface::itemCount() const
    {
        return busInterfaces_->count();
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getItemNames()
    //-----------------------------------------------------------------------------
    std::vector<std::string> BusInterfaceInterface::getItemNames() const
    {
        QVector<QString> busNamesQ;
        for (auto bus : *busInterfaces_)
        {
            if (!busNamesQ.contains(bus->name()))
            {
                busNamesQ.append(bus->name());
            }
        }

        std::vector<std::string> busNames;
        for (auto busName : busNamesQ)
        {
            busNames.push_back(busName.toStdString());
        }

        return busNames;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::setName()
    //-----------------------------------------------------------------------------
    bool BusInterfaceInterface::setName(std::string const& currentName, std::string const& newName)
    {
        QSharedPointer<AL_IPXACTModels::BusInterface> editedBus = getBusInterface(currentName);
        if (editedBus && nameHasChanged(newName, currentName))
        {
            QString uniqueNewName = getUniqueName(newName, DEFAULT_NAME.toStdString());

            editedBus->setName(uniqueNewName);

            // 05.06.2026: Keep PortMapValidator bus context in sync when the active bus is renamed.
            if (busValidator_)
            {
                QSharedPointer<AL_KactusAPI::Validator::PortMapValidator> portMapValidator =
                    busValidator_->getAbstractionValidator()->getPortMapValidator();
                if (portMapValidator &&
                    portMapValidator->Get_ContainingBusName() == QString::fromStdString(currentName))
                {
                    portMapValidator->ContainingBusNameChanged(uniqueNewName);
                }
            }

            return true;
        }
        else
        {
            return false;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getDescription()
    //-----------------------------------------------------------------------------
    std::string BusInterfaceInterface::getDescription(std::string const& itemName) const
    {
        QSharedPointer<AL_IPXACTModels::BusInterface> editedBus = getBusInterface(itemName);
        if (editedBus)
        {
            return editedBus->description().toStdString();
        }

        return std::string("");
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::setDescription()
    //-----------------------------------------------------------------------------
    bool BusInterfaceInterface::setDescription(std::string const& itemName, std::string const& newDescription)
    {
        QSharedPointer<AL_IPXACTModels::BusInterface> editedBus = getBusInterface(itemName);
        if (!editedBus)
        {
            return false;
        }

        editedBus->setDescription(QString::fromStdString(newDescription));
        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::validateItems()
    //-----------------------------------------------------------------------------
    bool BusInterfaceInterface::validateItems() const
    {
        for (auto bus : *busInterfaces_)
        {
            if (!busValidator_->validate(bus))
            {
                return false;
            }
        }

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::validateBusInterface()
    //-----------------------------------------------------------------------------
    bool BusInterfaceInterface::validateBusInterface(std::string const& busName) const
    {
        QSharedPointer<AL_IPXACTModels::BusInterface> selectedBus = getBusInterface(busName);
        if (!selectedBus)
        {
            return false;
        }

        return busValidator_->validate(selectedBus);
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::itemHasValidName()
    //-----------------------------------------------------------------------------
    bool BusInterfaceInterface::itemHasValidName(std::string const& itemName) const
    {
        QSharedPointer<AL_IPXACTModels::BusInterface> selectedBus = getBusInterface(itemName);
        if (selectedBus)
        {
            return busValidator_->hasValidName(selectedBus);
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::hasValidBusType()
    //-----------------------------------------------------------------------------
    bool BusInterfaceInterface::hasValidBusType(std::string const& busName) const
    {
        QSharedPointer<AL_IPXACTModels::BusInterface> selectedBus = getBusInterface(busName);
        if (selectedBus)
        {
            return busValidator_->hasValidBusType(selectedBus);
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::hasValidAbstractionTypes()
    //-----------------------------------------------------------------------------
    bool BusInterfaceInterface::hasValidAbstractionTypes(std::string const& busName) const
    {
        QSharedPointer<AL_IPXACTModels::BusInterface> selectedBus = getBusInterface(busName);
        if (selectedBus)
        {
            return busValidator_->hasValidAbstractionTypes(selectedBus);
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getMode()
    //-----------------------------------------------------------------------------
    General::InterfaceMode BusInterfaceInterface::getMode(std::string const& busName) const
    {
        QSharedPointer<AL_IPXACTModels::BusInterface> selectedBus = getBusInterface(busName);
        if (!selectedBus)
        {
            return General::INTERFACE_MODE_COUNT;
        }

        return selectedBus->getInterfaceMode();
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getModeString()
    //-----------------------------------------------------------------------------
    std::string BusInterfaceInterface::getModeString(std::string const& busName) const
    {
        QSharedPointer<AL_IPXACTModels::BusInterface> selectedBus = getBusInterface(busName);
        if (!selectedBus)
        {
            return std::string("");
        }

        return General::interfaceMode2Str(selectedBus->getInterfaceMode()).toStdString();
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::setMode()
    //-----------------------------------------------------------------------------
    bool BusInterfaceInterface::setMode(std::string const& busName, std::string const& newMode)
    {
        QSharedPointer<AL_IPXACTModels::BusInterface> selectedBus = getBusInterface(busName);
        if (!selectedBus)
        {
            return false;
        }

        General::InterfaceMode newInterfaceMode =
            General::str2Interfacemode(QString::fromStdString(newMode), General::INTERFACE_MODE_COUNT);
        selectedBus->setInterfaceMode(newInterfaceMode);

        abstractionTypeInterface_->setBusMode(newInterfaceMode);

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getSystemGroup()
    //-----------------------------------------------------------------------------
    std::string BusInterfaceInterface::getSystemGroup(std::string const& busName) const
    {
        std::string systemGroup = "";
        QSharedPointer<AL_IPXACTModels::BusInterface> selectedBus = getBusInterface(busName);
        if (selectedBus)
        {
            systemGroup = selectedBus->getSystem().toStdString();
        }

        return systemGroup;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::setSystemGroup()
    //-----------------------------------------------------------------------------
    bool BusInterfaceInterface::setSystemGroup(std::string const& busName, std::string const& newSystem)
    {
        QSharedPointer<AL_IPXACTModels::BusInterface> selectedBus = getBusInterface(busName);
        if (!selectedBus)
        {
            return false;
        }

        QString newSystemQ = QString::fromStdString(newSystem);

        selectedBus->setSystem(newSystemQ);

        abstractionTypeInterface_->setSystemGroup(newSystemQ);

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::connectionIsRequired()
    //-----------------------------------------------------------------------------
    std::string BusInterfaceInterface::connectionIsRequired(std::string const& busName) const
    {
        std::string requirement = "";

        QSharedPointer<AL_IPXACTModels::BusInterface> selectedBus = getBusInterface(busName);
        if (selectedBus)
        {
            requirement = selectedBus->getConnectionRequired().toStdString();
        }

        return requirement;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::setConnectionIsRequired()
    //-----------------------------------------------------------------------------
    bool BusInterfaceInterface::setConnectionIsRequired(std::string const& busName, bool newValue)
    {
        QSharedPointer<AL_IPXACTModels::BusInterface> selectedBus = getBusInterface(busName);
        if (!selectedBus)
        {
            return false;
        }

        selectedBus->setConnectionRequired(newValue);
        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getBitsInLau()
    //-----------------------------------------------------------------------------
    std::string BusInterfaceInterface::getBitsInLau(std::string const& busName) const
    {
        std::string bitsInLau = "";

        QSharedPointer<AL_IPXACTModels::BusInterface> selectedBus = getBusInterface(busName);
        if (selectedBus)
        {
            bitsInLau = selectedBus->getBitsInLau().toStdString();
        }

        return bitsInLau;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::setBitsInLau()
    //-----------------------------------------------------------------------------
    bool BusInterfaceInterface::setBitsInLau(std::string const& busName, std::string const& newBits)
    {
        QSharedPointer<AL_IPXACTModels::BusInterface> selectedBus = getBusInterface(busName);
        if (!selectedBus)
        {
            return false;
        }

        selectedBus->setBitsInLau(QString::fromStdString(newBits));
        return true;

    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getEndianness()
    //-----------------------------------------------------------------------------
    AL_IPXACTModels::BusInterface::Endianness BusInterfaceInterface::getEndianness(std::string const& busName) const
    {
        AL_IPXACTModels::BusInterface::Endianness endianness = AL_IPXACTModels::BusInterface::ENDIANNESS_UNSPECIFIED;

        QSharedPointer<AL_IPXACTModels::BusInterface> selectedBus = getBusInterface(busName);
        if (selectedBus)
        {
            endianness = selectedBus->getEndianness();
        }

        return endianness;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::setEndianness()
    //-----------------------------------------------------------------------------
    bool BusInterfaceInterface::setEndianness(std::string const& busName, std::string const& newEndianness)
    {
        QSharedPointer<AL_IPXACTModels::BusInterface> selectedBus = getBusInterface(busName);
        if (!selectedBus)
        {
            return false;
        }

        QString newEndiannessQ = QString::fromStdString(newEndianness);
        if (newEndiannessQ == QLatin1String("little"))
        {
            selectedBus->setEndianness(AL_IPXACTModels::BusInterface::LITTLE);
        }
        else if (newEndiannessQ == QLatin1String("big"))
        {
            selectedBus->setEndianness(AL_IPXACTModels::BusInterface::BIG);
        }
        else
        {
            selectedBus->setEndianness(AL_IPXACTModels::BusInterface::ENDIANNESS_UNSPECIFIED);
        }

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getBitSteering()
    //-----------------------------------------------------------------------------
    AL_IPXACTModels::BusInterface::BitSteering BusInterfaceInterface::getBitSteering(std::string const& busName) const
    {
        AL_IPXACTModels::BusInterface::BitSteering bitSteering = AL_IPXACTModels::BusInterface::BITSTEERING_UNSPECIFIED;

        QSharedPointer<AL_IPXACTModels::BusInterface> selectedBus = getBusInterface(busName);
        if (selectedBus)
        {
            bitSteering = selectedBus->getBitSteering();
        }

        return bitSteering;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::setBitSteering()
    //-----------------------------------------------------------------------------
    bool BusInterfaceInterface::setBitSteering(std::string const& busName, std::string const& newBitSteering)
    {
        QSharedPointer<AL_IPXACTModels::BusInterface> selectedBus = getBusInterface(busName);
        if (!selectedBus)
        {
            return false;
        }

        QString newBitsQ = QString::fromStdString(newBitSteering);
        if (newBitsQ == QLatin1String("on"))
        {
            selectedBus->setBitSteering(AL_IPXACTModels::BusInterface::BITSTEERING_ON);
        }
        else if (newBitsQ == QLatin1String("off"))
        {
            selectedBus->setBitSteering(AL_IPXACTModels::BusInterface::BITSTEERING_OFF);
        }
        else
        {
            selectedBus->setBitSteering(AL_IPXACTModels::BusInterface::BITSTEERING_UNSPECIFIED);
        }

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::addBusInterface()
    //-----------------------------------------------------------------------------
    void BusInterfaceInterface::addBusInterface(int const& newBusIndex, std::string const& busName)
    {
        QSharedPointer<AL_IPXACTModels::BusInterface> newBus(new AL_IPXACTModels::BusInterface());
        newBus->setName(getUniqueName(busName, DEFAULT_NAME.toStdString()));

        busInterfaces_->insert(newBusIndex, newBus);
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::removeBusInterface()
    //-----------------------------------------------------------------------------
    bool BusInterfaceInterface::removeBusInterface(std::string const& busName)
    {
        QSharedPointer<AL_IPXACTModels::BusInterface> removedItem = getBusInterface(busName);
        if (!removedItem)
        {
            return false;
        }

        return busInterfaces_->removeOne(removedItem);
    }

    //-----
    // Function: BusInterfaceInterface::removeIndexedBusInterface()
    // Date: 24.10.2026
    // Removes the shared pointer at itemIndex so a duplicate name cannot
    // leave the source row in the component written to XML.
    //-----
    bool BusInterfaceInterface::removeIndexedBusInterface(int itemIndex)
    {
        if (busInterfaces_.isNull() || itemIndex < 0 || itemIndex >= busInterfaces_->size())
        {
            return false;
        }

        QSharedPointer<AL_IPXACTModels::BusInterface> removedItem = busInterfaces_->at(itemIndex);
        if (removedItem.isNull())
        {
            return false;
        }

        return busInterfaces_->removeOne(removedItem);
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::busInterfaceExists()
    //-----------------------------------------------------------------------------
    bool BusInterfaceInterface::busInterfaceExists(std::string const& busName) const
    {
        for (auto name : getItemNames())
        {
            if (name == busName)
            {
                return true;
            }
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::swapBusInterfaces()
    //-----------------------------------------------------------------------------
    void BusInterfaceInterface::swapBusInterfaces(int const& firstIndex, int const& secondIndex)
    {
        if (firstIndex < 0 || firstIndex >= itemCount())
        {
            return;
        }
        if (secondIndex < 0 || secondIndex >= itemCount())
        {
            QSharedPointer<AL_IPXACTModels::BusInterface> selectedBus = busInterfaces_->takeAt(firstIndex);
            busInterfaces_->append(selectedBus);
        }
        else
        {
    #if (QT_VERSION >= QT_VERSION_CHECK(5, 11, 0))
            busInterfaces_->swapItemsAt(firstIndex, secondIndex);
    #else		
            busInterfaces_->swap(firstIndex, secondIndex);     //. not surported Qt5.11. 부터 지원
    #endif		
        }
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getAddressSpaceReference()
    //-----------------------------------------------------------------------------
    std::string BusInterfaceInterface::getAddressSpaceReference(std::string const& busName) const
    {
        std::string spaceReference = "";
        QSharedPointer<AL_IPXACTModels::BusInterface> selectedBus = getBusInterface(busName);
        if (selectedBus)
        {
            spaceReference = selectedBus->getAddressSpaceRef().toStdString();
        }

        return spaceReference;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::setAddressSpaceReferemce()
    //-----------------------------------------------------------------------------
    bool BusInterfaceInterface::setAddressSpaceReference(std::string const& busName, std::string const& newSpace)
    {
        QSharedPointer<AL_IPXACTModels::MasterInterface> master = createMasterForBusInterface(busName);
        if (!master)
        {
            return false;
        }

        master->setAddressSpaceRef(QString::fromStdString(newSpace));
        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getBaseAddressValue()
    //-----------------------------------------------------------------------------
    std::string BusInterfaceInterface::getBaseAddressValue(std::string const& busName, int const& baseNumber) const
    {
        QSharedPointer<AL_IPXACTModels::MasterInterface> selectedMaster = getMasterInterface(busName);
        if (selectedMaster)
        {
            QString baseAddress = selectedMaster->getBaseAddress();
            return parseExpressionToBaseNumber(baseAddress, baseNumber).toStdString();
        }

        return std::string("");
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getBaseAddressFormattedExpression()
    //-----------------------------------------------------------------------------
    std::string BusInterfaceInterface::getBaseAddressFormattedExpression(std::string const& busName) const
    {
        QSharedPointer<AL_IPXACTModels::MasterInterface> selectedMaster = getMasterInterface(busName);
        if (selectedMaster)
        {
            QString baseAddress = selectedMaster->getBaseAddress();
            return formattedValueFor(baseAddress).toStdString();
        }

        return std::string("");
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getBaseAddressExpression()
    //-----------------------------------------------------------------------------
    std::string BusInterfaceInterface::getBaseAddressExpression(std::string const& busName) const
    {
        QSharedPointer<AL_IPXACTModels::MasterInterface> selectedMaster = getMasterInterface(busName);
        if (selectedMaster)
        {
            return selectedMaster->getBaseAddress().toStdString();
        }

        return std::string("");
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::setBaseAddress()
    //-----------------------------------------------------------------------------
    bool BusInterfaceInterface::setBaseAddress(std::string const& busName, std::string const& newBaseAddress)
    {
        QSharedPointer<AL_IPXACTModels::MasterInterface> master = createMasterForBusInterface(busName);
        if (!master)
        {
            return false;
        }

        master->setBaseAddress(QString::fromStdString(newBaseAddress));
        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getMemoryMapReference()
    //-----------------------------------------------------------------------------
    std::string BusInterfaceInterface::getMemoryMapReference(std::string const& busName) const
    {
        QSharedPointer<AL_IPXACTModels::SlaveInterface> slave = getSlaveInterface(busName);
        if (slave)
        {
            return slave->getMemoryMapRef().toStdString();
        }

        return std::string("");
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::setMemoryMapReference()
    //-----------------------------------------------------------------------------
    bool BusInterfaceInterface::setMemoryMapReference(std::string const& busName, std::string const& newMapReference)
    {
        QSharedPointer<AL_IPXACTModels::SlaveInterface> slave = createSlaveForBusInterface(busName);
        if (!slave)
        {
            return false;
        }

        slave->setMemoryMapRef(QString::fromStdString(newMapReference));
        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getFileSetReferences()
    //-----------------------------------------------------------------------------
    std::vector<std::string> BusInterfaceInterface::getFileSetReferences(std::string const& busName) const
    {
        std::vector<std::string> newFileSetItems;

        QSharedPointer<AL_IPXACTModels::SlaveInterface> slave = getSlaveInterface(busName);
        if (slave && slave->getFileSetRefGroup())
        {
            for (auto fileGroup : *slave->getFileSetRefGroup())
            {
                if (fileGroup->group_.compare(DEFAULT_FILEGROUP) == 0)
                {
                    for (auto fileReference : fileGroup->fileSetRefs_)
                    {
                        newFileSetItems.push_back(fileReference.toStdString());
                    }
                }
            }
        }

        return newFileSetItems;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::setFileSetReferences()
    //-----------------------------------------------------------------------------
    bool BusInterfaceInterface::setFileSetReferences(std::string const& busName,
        std::vector<std::string>  const& newFileSetReferences)
    {
        QSharedPointer<AL_IPXACTModels::SlaveInterface> slave = createSlaveForBusInterface(busName);
        if (!slave)
        {
            return false;
        }

        if (slave->getFileSetRefGroup())
        {
            slave->getFileSetRefGroup()->clear();
        }
        else
        {
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::SlaveInterface::FileSetRefGroup> > > newFileSetRefGroup
            (new QList<QSharedPointer<AL_IPXACTModels::SlaveInterface::FileSetRefGroup> >());
            slave->getFileSetRefGroup() = newFileSetRefGroup;
        }

        QStringList newItems;
        for (auto fileSetReference : newFileSetReferences)
        {
            newItems.append(QString::fromStdString(fileSetReference));
        }

        if (!newItems.isEmpty())
        {
            QSharedPointer<AL_IPXACTModels::SlaveInterface::FileSetRefGroup> fileGroup(new AL_IPXACTModels::SlaveInterface::FileSetRefGroup());
            fileGroup->group_ = DEFAULT_FILEGROUP;

            fileGroup->fileSetRefs_ = newItems;
            slave->getFileSetRefGroup()->append(fileGroup);
        }

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getBusType()
    //-----------------------------------------------------------------------------
    AL_IPXACTModels::ConfigurableVLNVReference BusInterfaceInterface::getBusType(std::string const& busName) const
    {
        QSharedPointer<AL_IPXACTModels::BusInterface> selectedBus = getBusInterface(busName);
        if(selectedBus)
        {
            return selectedBus->getBusType();
        }
        else
        {
            return AL_IPXACTModels::ConfigurableVLNVReference();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getBusTypeString()
    //-----------------------------------------------------------------------------
    std::string BusInterfaceInterface::getBusTypeString(std::string const& busName) const
    {
        QSharedPointer<AL_IPXACTModels::BusInterface> selectedBus = getBusInterface(busName);
        if (selectedBus)
        {
            return selectedBus->getBusType().toString().toStdString();
        }

        return "";
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::setBustype()
    //-----------------------------------------------------------------------------
    bool BusInterfaceInterface::setBustype(std::string const& busName, AL_IPXACTModels::ConfigurableVLNVReference const& newVLNV)
    {
        QSharedPointer<AL_IPXACTModels::BusInterface> selectedBus = getBusInterface(busName);
        if (!selectedBus)
        {
            return false;
        }

        selectedBus->setBusType(newVLNV);
        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::setBustype()
    //-----------------------------------------------------------------------------
    bool BusInterfaceInterface::setBustype(std::string const& busName, std::string const& newVendor,
        std::string const& newLibrary, std::string const& newName, std::string const& newVersion) const
    {
        QSharedPointer<AL_IPXACTModels::BusInterface> selectedBus = getBusInterface(busName);
        if (!selectedBus)
        {
            return false;
        }

        AL_IPXACTModels::ConfigurableVLNVReference newAbstractionReference;
        newAbstractionReference.setVendor(QString::fromStdString(newVendor));
        newAbstractionReference.setLibrary(QString::fromStdString(newLibrary));
        newAbstractionReference.setName(QString::fromStdString(newName));
        newAbstractionReference.setVersion(QString::fromStdString(newVersion));

        newAbstractionReference.setType(VLNV::BUSDEFINITION);

        selectedBus->setBusType(newAbstractionReference);
        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getAbstractionReferenceString()
    //-----------------------------------------------------------------------------
    std::string BusInterfaceInterface::getAbstractionReferenceString(std::string const& busName) const
    {
        QSharedPointer<AL_IPXACTModels::BusInterface> busInterface = getBusInterface(busName);
        if (busInterface)
        {
            General::InterfaceMode busMode = getActiveMode(busName);
            QString systemGroup = getActiveSystemGroup(busName);

            abstractionTypeInterface_->setAbstractionTypes(busInterface->getAbstractionTypes(), busMode, systemGroup);
            return abstractionTypeInterface_->getAbstractionReferenceString();
        }

        return std::string("");
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getAbstractionReferences()
    //-----------------------------------------------------------------------------
    std::vector<std::string> BusInterfaceInterface::getAbstractionReferences(std::string const& busName) const
    {
        std::vector<std::string> references;

        QSharedPointer<AL_IPXACTModels::BusInterface> busInterface = getBusInterface(busName);
        if (busInterface)
        {
            General::InterfaceMode busMode = getActiveMode(busName);
            QString systemGroup = getActiveSystemGroup(busName);

            abstractionTypeInterface_->setAbstractionTypes(busInterface->getAbstractionTypes(), busMode, systemGroup);
            references = abstractionTypeInterface_->getAbstractionReferences();
        }

        return references;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::addAbstractionType()
    //-----------------------------------------------------------------------------
    bool BusInterfaceInterface::addAbstractionType(std::string const& busName, std::string const& newVendor,
        std::string const& newLibrary, std::string const& newName, std::string const& newVersion) const
    {
        QSharedPointer<AL_IPXACTModels::BusInterface> busInterface = getBusInterface(busName);
        if (!busInterface)
        {
            return false;
        }

        General::InterfaceMode busMode = getActiveMode(busName);
        QString systemGroup = getActiveSystemGroup(busName);

        abstractionTypeInterface_->setAbstractionTypes(busInterface->getAbstractionTypes(), busMode, systemGroup);
        abstractionTypeInterface_->addAbstractionType(newVendor, newLibrary, newName, newVersion);

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::removeAbstractionTypes()
    //-----------------------------------------------------------------------------
    bool BusInterfaceInterface::removeAbstractionTypes(std::string const& busName)
    {
        QSharedPointer<AL_IPXACTModels::BusInterface> busInterface = getBusInterface(busName);
        if (!busInterface)
        {
            return false;
        }

        General::InterfaceMode busMode = getActiveMode(busName);
        QString systemGroup = getActiveSystemGroup(busName);

        abstractionTypeInterface_->setAbstractionTypes(busInterface->getAbstractionTypes(), busMode, systemGroup);
        for (int i = abstractionTypeInterface_->itemCount(); i >= 0; i--)
        {
            abstractionTypeInterface_->removeAbstraction(i);
        }

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getRangeValue()
    //-----------------------------------------------------------------------------
    std::string BusInterfaceInterface::getRangeValue(std::string const& busName, int const& baseNumber) const
    {
        QSharedPointer<AL_IPXACTModels::MirroredSlaveInterface> selectedMirrorSlave = getMirroredSlaveInterface(busName);
        if (selectedMirrorSlave)
        {
            QString range = selectedMirrorSlave->getRange();
            return parseExpressionToBaseNumber(range, baseNumber).toStdString();
        }

        return std::string("");
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getRangeFormattedExpression()
    //-----------------------------------------------------------------------------
    std::string BusInterfaceInterface::getRangeFormattedExpression(std::string const& busName) const
    {
        QSharedPointer<AL_IPXACTModels::MirroredSlaveInterface> selectedMirrorSlave = getMirroredSlaveInterface(busName);
        if (selectedMirrorSlave)
        {
            QString range = selectedMirrorSlave->getRange();
            return formattedValueFor(range).toStdString();
        }

        return std::string("");
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getRangeExpression()
    //-----------------------------------------------------------------------------
    std::string BusInterfaceInterface::getRangeExpression(std::string const& busName) const
    {
        QSharedPointer<AL_IPXACTModels::MirroredSlaveInterface> selectedMirrorSlave = getMirroredSlaveInterface(busName);
        if (selectedMirrorSlave)
        {
            return selectedMirrorSlave->getRange().toStdString();
        }

        return std::string("");
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::setRange()
    //-----------------------------------------------------------------------------
    bool BusInterfaceInterface::setRange(std::string const& busName, std::string const& newRange)
    {
        QSharedPointer<AL_IPXACTModels::MirroredSlaveInterface> mirrorSlave = createMirrorSlaveForBusInterface(busName);
        if (!mirrorSlave)
        {
            return false;
        }

        mirrorSlave->setRange(QString::fromStdString(newRange));
        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getRemapAddressValue()
    //-----------------------------------------------------------------------------
    std::string BusInterfaceInterface::getRemapAddressValue(std::string const& busName, int const& baseNumber) const
    {
        QSharedPointer<AL_IPXACTModels::MirroredSlaveInterface> selectedMirrorSlave = getMirroredSlaveInterface(busName);
        if (selectedMirrorSlave && !selectedMirrorSlave->getRemapAddresses()->isEmpty())
        {
            QString remapAddress = selectedMirrorSlave->getRemapAddresses()->first()->remapAddress_;
            return parseExpressionToBaseNumber(remapAddress, baseNumber).toStdString();
        }

        return std::string("");
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getRemapAddressFormattedExpression()
    //-----------------------------------------------------------------------------
    std::string BusInterfaceInterface::getRemapAddressFormattedExpression(std::string const& busName) const
    {
        QSharedPointer<AL_IPXACTModels::MirroredSlaveInterface> selectedMirrorSlave = getMirroredSlaveInterface(busName);
        if (selectedMirrorSlave && !selectedMirrorSlave->getRemapAddresses()->isEmpty())
        {
            QString remapAddress = selectedMirrorSlave->getRemapAddresses()->first()->remapAddress_;
            return formattedValueFor(remapAddress).toStdString();
        }

        return std::string("");
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getRemapAddressExpression()
    //-----------------------------------------------------------------------------
    std::string BusInterfaceInterface::getRemapAddressExpression(std::string const& busName) const
    {
        QSharedPointer<AL_IPXACTModels::MirroredSlaveInterface> selectedMirrorSlave = getMirroredSlaveInterface(busName);
        if (selectedMirrorSlave && !selectedMirrorSlave->getRemapAddresses()->isEmpty())
        {
            return selectedMirrorSlave->getRemapAddresses()->first()->remapAddress_.toStdString();
        }

        return std::string("");
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::setRemapAddress()
    //-----------------------------------------------------------------------------
    bool BusInterfaceInterface::setRemapAddress(std::string const& busName, std::string const& newRemapAddress)
    {
        QSharedPointer<AL_IPXACTModels::MirroredSlaveInterface> selectedMirrorSlave = createMirrorSlaveForBusInterface(busName);
        if (!selectedMirrorSlave)
        {
            return false;
        }

        selectedMirrorSlave->setRemapAddress(QString::fromStdString(newRemapAddress));
        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getMonitorMode()
    //-----------------------------------------------------------------------------
    General::InterfaceMode BusInterfaceInterface::getMonitorMode(std::string const& busName) const
    {
        QSharedPointer<AL_IPXACTModels::BusInterface::MonitorInterface> selectedMonitor = getMonitorInterface(busName);
        if (selectedMonitor)
        {
            return selectedMonitor->interfaceMode_;
        }

        return General::INTERFACE_MODE_COUNT;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::setMonitorMode()
    //-----------------------------------------------------------------------------
    bool BusInterfaceInterface::setMonitorMode(std::string const& busName, std::string const& newMode)
    {
        QSharedPointer<AL_IPXACTModels::BusInterface::MonitorInterface> selectedMonitor = createMonitorForBusInterface(busName);
        if (!selectedMonitor)
        {
            return false;
        }

        General::InterfaceMode newInterfaceMode =
            General::str2Interfacemode(QString::fromStdString(newMode), General::INTERFACE_MODE_COUNT);
        selectedMonitor->interfaceMode_ = newInterfaceMode;

        abstractionTypeInterface_->setBusMode(newInterfaceMode);

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getMonitorGroup()
    //-----------------------------------------------------------------------------
    std::string BusInterfaceInterface::getMonitorGroup(std::string const& busName) const
    {
        QSharedPointer<AL_IPXACTModels::BusInterface::MonitorInterface> selectedMonitor = getMonitorInterface(busName);
        if (selectedMonitor)
        {
            return selectedMonitor->group_.toStdString();
        }

        return "";
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::setMonitorGroup()
    //-----------------------------------------------------------------------------
    bool BusInterfaceInterface::setMonitorGroup(std::string const& busName, std::string const& newGroup)
    {
        QSharedPointer<AL_IPXACTModels::BusInterface::MonitorInterface> selectedMonitor = createMonitorForBusInterface(busName);
        if (!selectedMonitor)
        {
            return false;
        }

        QString newGroupQ = QString::fromStdString(newGroup);

        selectedMonitor->group_ = newGroupQ;

        abstractionTypeInterface_->setSystemGroup(newGroupQ);

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getBridgeInterface()
    //-----------------------------------------------------------------------------
    TransparentBridgeInterface* BusInterfaceInterface::getBridgeInterface()
    {
        return bridgeInterface_;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getFileSetInterface()
    //-----------------------------------------------------------------------------
    FileSetInterface* BusInterfaceInterface::getFileSetInterface() const
    {
        return fileSetInterface_;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getMemoryMapInterface()
    //-----------------------------------------------------------------------------
    MemoryMapInterface* BusInterfaceInterface::getMemoryMapInterface() const
    {
        return mapInterface_;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getAbstractionTypeInterface()
    //-----------------------------------------------------------------------------
    AbstractionTypeInterface* BusInterfaceInterface::getAbstractionTypeInterface() const
    {
        return abstractionTypeInterface_;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getValidator()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_KactusAPI::Validator::BusInterfaceValidator> BusInterfaceInterface::getValidator() const
    {
        return busValidator_;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getBridges()
    //-----------------------------------------------------------------------------
    QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::TransparentBridge> > > BusInterfaceInterface::getBridges(
        std::string const& busName) const
    {
        QSharedPointer<AL_IPXACTModels::SlaveInterface> slave = getSlaveInterface(busName);
        if (slave)
        {
            return slave->getBridges();
        }

        return QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::TransparentBridge> > >();
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::createBridges()
    //-----------------------------------------------------------------------------
    QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::TransparentBridge> > > BusInterfaceInterface::createBridges(
        std::string const& busName)
    {
        QSharedPointer<AL_IPXACTModels::SlaveInterface> slave = createSlaveForBusInterface(busName);
        if (slave)
        {
            return slave->getBridges();
        }

        return QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::TransparentBridge> > >();
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getAllReferencesToIdInItem()
    //-----------------------------------------------------------------------------
    int BusInterfaceInterface::getAllReferencesToIdInItem(const std::string& itemName, std::string const& valueID) const
    {
        int totalReferencesToParameter = 0;

        QSharedPointer<AL_IPXACTModels::BusInterface> selectedBus = getBusInterface(itemName);
        if (selectedBus)
        {
            QString idString = QString::fromStdString(valueID);

            QSharedPointer<AL_IPXACTModels::MasterInterface> master = getMasterInterface(itemName);
            if (master)
            {
                totalReferencesToParameter += QString::fromStdString(getBaseAddressExpression(itemName)).count(idString);
            }


            QSharedPointer<AL_IPXACTModels::SlaveInterface> slave = getSlaveInterface(itemName);
            if (slave)
            {
                totalReferencesToParameter += QString::fromStdString(getRangeExpression(itemName)).count(idString);
                totalReferencesToParameter += QString::fromStdString(getRemapAddressExpression(itemName)).count(idString);

                QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::TransparentBridge> > > bridges = slave->getBridges();
                if (bridges)
                {
                    bridgeInterface_->setBridges(bridges);
                    for (auto bridge : *bridges)
                    {
                        totalReferencesToParameter +=
                            bridgeInterface_->getAllReferencesToIdInItem(bridge->getMasterRef().toStdString(), valueID);
                    }
                }
            }

            parameterInterface_->setParameters(selectedBus->getParameters());
            for (auto parameterName : parameterInterface_->getItemNames())
            {
                totalReferencesToParameter += parameterInterface_->getAllReferencesToIdInItem(parameterName, valueID);
            }
        }

        return totalReferencesToParameter;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getAllExpressions()
    //-----------------------------------------------------------------------------
    std::vector<std::string> BusInterfaceInterface::getAllExpressions(std::string const& busName) const
    {
        std::vector<std::string> expressionList;

        QSharedPointer<AL_IPXACTModels::BusInterface> selectedBus = getBusInterface(busName);
        if (selectedBus)
        {
            QString baseAddress = QString::fromStdString(getBaseAddressExpression(busName));

            if (!baseAddress.isEmpty())
            {
                expressionList.push_back(baseAddress.toStdString());
            }

            QSharedPointer<AL_IPXACTModels::SlaveInterface> slave = getSlaveInterface(busName);
            if (slave)
            {
                QString range = QString::fromStdString(getRangeExpression(busName));
                QString remapAddress = QString::fromStdString(getRemapAddressExpression(busName));
                if (!range.isEmpty())
                {
                    expressionList.push_back(range.toStdString());
                }
                if (!remapAddress.isEmpty())
                {
                    expressionList.push_back(remapAddress.toStdString());
                }

                QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::TransparentBridge> > > bridges = slave->getBridges();
                if (bridges)
                {
                    bridgeInterface_->setBridges(bridges);
                    for (auto bridge : *bridges)
                    {
                        for (auto bridgeExpression :
                            bridgeInterface_->getAllExpressions(bridge->getMasterRef().toStdString()))
                        {
                            expressionList.push_back(bridgeExpression);
                        }
                    }
                }
            }

            parameterInterface_->setParameters(selectedBus->getParameters());
            for (auto expression :
                parameterInterface_->getExpressionsInSelectedItems(parameterInterface_->getItemNames()))
            {
                expressionList.push_back(expression);
            }
        }

        return expressionList;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::copyRows()
    //-----------------------------------------------------------------------------
    void BusInterfaceInterface::copyRows(std::vector<int> selectedRows)
    {
        QList<QSharedPointer<AL_IPXACTModels::BusInterface> > copiedBuses;
        for (auto index : selectedRows)
        {
            QSharedPointer<AL_IPXACTModels::BusInterface> currentBus = busInterfaces_->at(index);
            copiedBuses.append(currentBus);
        }

        QVariant registerVariant;
        registerVariant.setValue(copiedBuses);

        QMimeData* newMimeData = new QMimeData();
        newMimeData->setData("text/xml/ipxact:register", QByteArray());
        newMimeData->setImageData(registerVariant);

        QApplication::clipboard()->setMimeData(newMimeData);
    }

#ifdef __AL_AWM_MODIFY__
    bool BusInterfaceInterface::CopyThisBus(std::string const& busName)
    {
        bool bRet = false;
        QSharedPointer<AL_IPXACTModels::BusInterface> srcBusIf = this->getBusInterface(busName);
        if (srcBusIf != nullptr) {

            QString destBusName = this->getUniqueName(srcBusIf->name().toStdString(), DEFAULT_NAME.toStdString());
            QSharedPointer<AL_IPXACTModels::BusInterface> newBus(new AL_IPXACTModels::BusInterface(destBusName , *srcBusIf.data()));
            busInterfaces_->append(newBus);
            bRet = true;
        }
        return bRet;
    }
#endif

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::pasteRows()
    //-----------------------------------------------------------------------------
    std::vector<std::string> BusInterfaceInterface::pasteRows()
    {
        std::vector<std::string> pastedBusNames;

        const QMimeData* pasteData = QApplication::clipboard()->mimeData();

        if (pasteData->hasImage())
        {
            QVariant pasteVariant = pasteData->imageData();
            if (pasteVariant.canConvert<QList<QSharedPointer<AL_IPXACTModels::BusInterface> > >())
            {
                QList<QSharedPointer<AL_IPXACTModels::BusInterface> > copiedBusList =
                    pasteVariant.value<QList<QSharedPointer<AL_IPXACTModels::BusInterface>>>();

                for (auto copiedBus : copiedBusList)
                {
                    QSharedPointer<AL_IPXACTModels::BusInterface> newBus(new AL_IPXACTModels::BusInterface(*copiedBus.data()));
                    newBus->setName(getUniqueName(newBus->name().toStdString(), DEFAULT_NAME.toStdString()));
                    busInterfaces_->append(newBus);

                    pastedBusNames.push_back(newBus->name().toStdString());
                }
            }
        }

        return pastedBusNames;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceInterface::getPasteRowCount()
    //-----------------------------------------------------------------------------
    int BusInterfaceInterface::getPasteRowCount() const
    {
        const QMimeData* pasteData = QApplication::clipboard()->mimeData();
        if (pasteData->hasImage())
        {
            QVariant pasteVariant = pasteData->imageData();
            if (pasteVariant.canConvert<QList<QSharedPointer<AL_IPXACTModels::BusInterface> > >())
            {
                QList<QSharedPointer<AL_IPXACTModels::BusInterface> > newBuses =
                    pasteVariant.value<QList<QSharedPointer<AL_IPXACTModels::BusInterface> > >();
                return newBuses.count();
            }
        }

        return 0;
    }

} // end of 'namespace AL_KactusAPI'