#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ComponentParameterReferenceCounter.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 04.10.2017
//
// Description:
// Calculates the amount of references made to component parameters.
//-----------------------------------------------------------------------------

#include "ComponentParameterReferenceCounter.h"


























namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::ComponentParameterReferenceCounter()
    //-----------------------------------------------------------------------------
    ComponentParameterReferenceCounter::ComponentParameterReferenceCounter(
        QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder, QSharedPointer<AL_IPXACTModels::Component> component):
    ParameterReferenceCounter(parameterFinder),
    component_(component)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::setComponent()
    //-----------------------------------------------------------------------------
    void ComponentParameterReferenceCounter::setComponent(QSharedPointer<AL_IPXACTModels::Component> newComponent)
    {
        component_ = newComponent;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::recalculateReferencesToParameters()
    //-----------------------------------------------------------------------------
    void ComponentParameterReferenceCounter::recalculateReferencesToParameters(QVector<QString> const& parameterList,
        AL_KactusAPI::AbstractParameterInterface* parameterInterface)
    {
        for (auto parameterName : parameterList)
        {
            int referenceCount = 0;
            QString parameterID = QString::fromStdString(parameterInterface->getID(parameterName.toStdString()));
            if (!parameterID.isEmpty())
            {
                referenceCount += countReferencesInFileSets(parameterID);
                referenceCount += countReferencesInParameters(parameterID, component_->getParameters());
                referenceCount += countReferencesInMemoryMaps(parameterID);
                referenceCount += countReferencesInAddressSpaces(parameterID);
                referenceCount += countReferencesInInstantiations(parameterID);
                referenceCount += countReferencesInPorts(parameterID);
                referenceCount += countReferencesInBusInterfaces(parameterID);
                referenceCount += countReferencesInRemapStates(parameterID);
                referenceCount += countReferencesInIndirectInterfaces(parameterID);

                parameterInterface->setUsageCount(parameterName.toStdString(), referenceCount);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInFileSets()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInFileSets(QString const& parameterID) const
    {
        int referenceCount = 0;

        foreach (QSharedPointer<AL_IPXACTModels::FileSet> fileSet, *component_->getFileSets())
        {
            referenceCount += countReferencesInSingleFileSet(parameterID, fileSet);
        }

        return referenceCount;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInSingleFileSet()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInSingleFileSet(QString const& parameterID,
        QSharedPointer<AL_IPXACTModels::FileSet> fileSet) const
    {
        int referenceCount = 0;

        referenceCount += countReferencesInFileBuilders(parameterID, fileSet->getDefaultFileBuilders());
        referenceCount += countReferencesInFiles(parameterID, fileSet->getFiles());

        return referenceCount;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInFileBuilders()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInFileBuilders(QString const& parameterID,
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::FileBuilder> > > builders) const
    {
        int referenceCount = 0;

        foreach (QSharedPointer<AL_IPXACTModels::FileBuilder> fileBuilder, *builders)
        {
            referenceCount += countReferencesInSingleFileBuilder(parameterID, fileBuilder);
        }

        return referenceCount;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInSingleFileBuilder()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInSingleFileBuilder(QString const& parameterID,
        QSharedPointer<AL_IPXACTModels::FileBuilder> builder) const
    {
        return countReferencesInExpression(parameterID, builder->getReplaceDefaultFlags());
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInFiles()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInFiles(QString const& parameterID,
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::File> > > files) const
    {
        int referenceCount = 0;

        foreach (QSharedPointer<AL_IPXACTModels::File> singleFile, *files)
        {
            referenceCount += countReferencesInSingleFile(parameterID, singleFile);
        }

        return referenceCount;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInSingleFile()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInSingleFile(QString const& parameterID,
        QSharedPointer<AL_IPXACTModels::File> file) const
    {
        if (file->getBuildCommand())
        {
            return countReferencesInBuildCommand(parameterID, file->getBuildCommand());
        }
        else
        {
            return 0;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInBuildCommand()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInBuildCommand(QString const& parameterID,
        QSharedPointer<AL_IPXACTModels::BuildCommand> buildCommand) const
    {
        return countReferencesInExpression(parameterID, buildCommand->getReplaceDefaultFlags());
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInMemoryMaps()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInMemoryMaps(QString const& parameterID) const
    {
        int referenceCount = 0;

        foreach (QSharedPointer<AL_IPXACTModels::MemoryMap> memoryMap, *component_->getMemoryMaps())
        {
            referenceCount += countReferencesInSingleMemoryMap(parameterID, memoryMap);
        }

        return referenceCount;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInSingleMemoryMap()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInSingleMemoryMap(QString const& parameterID,
        QSharedPointer<AL_IPXACTModels::MemoryMap> memoryMap) const
    {
        int referenceCount = 0;
    
        referenceCount += countReferencesInBaseMemoryMap(parameterID, memoryMap);

        foreach (QSharedPointer<AL_IPXACTModels::MemoryRemap> remap, *memoryMap->getMemoryRemaps())
        {
            referenceCount += countReferencesInBaseMemoryMap(parameterID, remap);
        }

        return referenceCount;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInBaseMemoryMap()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInBaseMemoryMap(QString const& parameterID,
        QSharedPointer<AL_IPXACTModels::MemoryMapBase> memoryMap) const
    {
        int referenceCount = 0;
        referenceCount += countReferencesInMemoryMapValues(parameterID, memoryMap);

        foreach (QSharedPointer<AL_IPXACTModels::MemoryBlockBase> memoryBlock, *memoryMap->getMemoryBlocks())
        {
            QSharedPointer<AL_IPXACTModels::AddressBlock> addressBlock = memoryBlock.dynamicCast<AL_IPXACTModels::AddressBlock>();
            if (addressBlock)
            {
                referenceCount += countReferenceInAddressBlock(parameterID, addressBlock);
            }
        }

        return referenceCount;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInMemoryMapValues()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInMemoryMapValues(QString const& parameterID,
        QSharedPointer<AL_IPXACTModels::MemoryMapBase> memoryMap) const
    {
        int referenceCount = 0;

        referenceCount += countReferencesInExpression(parameterID, memoryMap->getIsPresent());

        return referenceCount;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferenceInAddressBlock()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferenceInAddressBlock(QString const& parameterID,
        QSharedPointer<AL_IPXACTModels::AddressBlock> addressBlock) const
    {
        int referenceCount = 0;

        referenceCount += countReferencesInAddressBlockValues(parameterID, addressBlock);
        referenceCount += countReferencesInRegisters(parameterID, addressBlock->getRegisterData());
        referenceCount += countReferencesInRegisterFiles(parameterID, addressBlock->getRegisterData());

        return referenceCount;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInAddressBlockValues()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInAddressBlockValues(QString const& parameterID,
        QSharedPointer<AL_IPXACTModels::AddressBlock> addressBlock) const
    {
        int referenceCount = 0;

        referenceCount += countReferencesInExpression(parameterID, addressBlock->getBaseAddress());
        referenceCount += countReferencesInExpression(parameterID, addressBlock->getRange());
        referenceCount += countReferencesInExpression(parameterID, addressBlock->getWidth());
        referenceCount += countReferencesInExpression(parameterID, addressBlock->getIsPresent());

        return referenceCount;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInRegisters()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInRegisters(QString const& parameterID,
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::RegisterBase>>> registers) const
    {
        int referenceCounter = 0;

        foreach (QSharedPointer<AL_IPXACTModels::RegisterBase> registerItem, *registers)
        {
            QSharedPointer<AL_IPXACTModels::Register> targetRegister = registerItem.dynamicCast<AL_IPXACTModels::Register>();
            if (targetRegister)
            {
                referenceCounter += countReferencesInSingleRegister(parameterID, targetRegister);
            }
        }

        return referenceCounter;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInRegisterFiles()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInRegisterFiles(QString const& parameterID,
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::RegisterBase>>> const& files) const
    {
        int referenceCounter = 0;
        for (auto registerData : *files)
        {
            QSharedPointer<AL_IPXACTModels::RegisterFile> targetFile = registerData.dynamicCast<AL_IPXACTModels::RegisterFile>();
            if (targetFile)
            {
                referenceCounter += countReferencesInSingleRegisterFile(parameterID, targetFile);
            }
        }

        return referenceCounter;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInSingleRegister()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInSingleRegister(QString const& parameterID,
        QSharedPointer<AL_IPXACTModels::Register> targetRegister) const
    {
        int referenceCount = 0;

        referenceCount += countReferencesInSingleBaseRegister(parameterID, targetRegister);
        referenceCount += countReferencesInExpression(parameterID, targetRegister->getSize());
        referenceCount += countReferencesInFields(parameterID, targetRegister->getFields());

        return referenceCount;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInSingleBaseRegister()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInSingleBaseRegister(QString const& parameterID,
        QSharedPointer<AL_IPXACTModels::RegisterBase> baseRegister) const
    {
        int referenceCount = 0;

        referenceCount += countReferencesInExpression(parameterID, baseRegister->getAddressOffset());
        referenceCount += countReferencesInExpression(parameterID, baseRegister->getDimension());
        referenceCount += countReferencesInExpression(parameterID, baseRegister->getIsPresent());

        return referenceCount;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInSingleRegisterFile()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInSingleRegisterFile(QString const& parameterID,
        QSharedPointer<AL_IPXACTModels::RegisterFile> targetFile) const
    {
        int referenceCount = 0;

        referenceCount += countReferencesInSingleBaseRegister(parameterID, targetFile);
        referenceCount += countReferencesInExpression(parameterID, targetFile->getRange());
        referenceCount += countReferencesInRegisters(parameterID, targetFile->getRegisterData());
        referenceCount += countReferencesInRegisterFiles(parameterID, targetFile->getRegisterData());

        return referenceCount;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInFields()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInFields(QString const& parameterID,
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Field> > > fields) const
    {
        int referenceCount = 0;

        foreach (QSharedPointer<AL_IPXACTModels::Field> registerField, *fields)
        {
            referenceCount += countReferencesInSingleField(parameterID, registerField);
        }

        return referenceCount;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInField()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInSingleField(QString const& parameterID,
        QSharedPointer<AL_IPXACTModels::Field> registerField) const
    {
        int referenceCount = 0;

        referenceCount += countReferencesInExpression(parameterID, registerField->getBitOffset());
        referenceCount += countReferencesInExpression(parameterID, registerField->getBitWidth());
        referenceCount += countReferencesInExpression(parameterID, registerField->getIsPresent());
        referenceCount += countReferencesInFieldResets(parameterID, registerField->getResets());
        referenceCount += countReferencesInWriteConstraint(parameterID, registerField->getWriteConstraint());

        return referenceCount;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInFieldResets()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInFieldResets(QString const& parameterID,
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::FieldReset> > > resets) const
    {
        int referenceCount = 0;

        for (auto fieldReset : *resets)
        {
            referenceCount += countReferencesInSingleFieldReset(parameterID, fieldReset);
        }

        return referenceCount;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInSingleFieldReset()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInSingleFieldReset(QString const& parameterID,
        QSharedPointer<AL_IPXACTModels::FieldReset> fieldReset) const
    {
        int referenceCount = 0;

        referenceCount += countReferencesInExpression(parameterID, fieldReset->getResetValue());
        referenceCount += countReferencesInExpression(parameterID, fieldReset->getResetMask());

        return referenceCount;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInWriteConstraint()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInWriteConstraint(QString const& parameterID,
        QSharedPointer<AL_IPXACTModels::WriteValueConstraint> writeConstraint) const
    {
        int referenceCount = 0;

        if (writeConstraint)
        {
            referenceCount += countReferencesInExpression(parameterID, writeConstraint->getMinimum());
            referenceCount += countReferencesInExpression(parameterID, writeConstraint->getMaximum());
        }

        return referenceCount;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInAddressSpaces()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInAddressSpaces(QString const& parameterID) const
    {
        int referenceCount = 0;

        foreach (QSharedPointer<AL_IPXACTModels::AddressSpace> space, *component_->getAddressSpaces())
        {
            referenceCount += countReferencesInSingleAddressSpace(parameterID, space);
        }

        return referenceCount;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInSingleAddressSpace()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInSingleAddressSpace(QString const& parameterID,
        QSharedPointer<AL_IPXACTModels::AddressSpace> space) const
    {
        int referenceCount = 0;

        referenceCount += countReferencesInSingleAddressSpaceItems(parameterID, space);
        if (space->getLocalMemoryMap())
        {
            referenceCount += countReferencesInBaseMemoryMap(parameterID, space->getLocalMemoryMap());
        }

        referenceCount += countReferencesInSegments(parameterID, space->getSegments());

        return referenceCount;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInSingleAddressSpaceItems()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInSingleAddressSpaceItems(QString const& parameterID,
        QSharedPointer<AL_IPXACTModels::AddressSpace> space) const
    {
        int referenceCount = 0;

        referenceCount += countReferencesInExpression(parameterID, space->getWidth());
        referenceCount += countReferencesInExpression(parameterID, space->getRange());

        return referenceCount;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInSegments()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInSegments(QString const& parameterID,
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Segment> > > segments) const
    {
        int referenceCount = 0;

        foreach (QSharedPointer<AL_IPXACTModels::Segment> segment, *segments)
        {
            referenceCount += countReferencesInSingleSegment(parameterID, segment);
        }

        return referenceCount;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInSegment()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInSingleSegment(QString const& parameterID,
        QSharedPointer<AL_IPXACTModels::Segment> segment) const
    {
        int referenceCounter = 0;

        referenceCounter += countReferencesInExpression(parameterID, segment->getAddressOffset());
        referenceCounter += countReferencesInExpression(parameterID, segment->getRange());

        return referenceCounter;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInInstantiations()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInInstantiations(QString const& parameterID) const
    {
        int referenceCounter = 0;

        referenceCounter +=
            countReferencesInComponentInstantiations(parameterID, component_->getComponentInstantiations());
        referenceCounter += countReferencesInDesignConfigurationInstantiations(
            parameterID, component_->getDesignConfigurationInstantiations());
        referenceCounter += countReferencesInDesignInstantiations(parameterID);

        return referenceCounter;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInComponentInstantiations()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInComponentInstantiations(QString const& parameterID,
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ComponentInstantiation> > > instantiations) const
    {
        int referenceCounter = 0;

        foreach (QSharedPointer<AL_IPXACTModels::ComponentInstantiation> singleInstantiation, *instantiations)
        {
            referenceCounter += countReferencesInSingleComponentInstantiation(parameterID, singleInstantiation);
        }

        return referenceCounter;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInSingleComponentInstantiation()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInSingleComponentInstantiation(QString const& parameterID,
        QSharedPointer<AL_IPXACTModels::ComponentInstantiation> instantiation) const
    {
        int referenceCounter = 0;

        referenceCounter += countReferencesInModuleParameters(parameterID, instantiation->getModuleParameters());
        referenceCounter += countReferencesInParameters(parameterID, instantiation->getParameters());
        referenceCounter += countReferencesInFileBuilders(parameterID, instantiation->getDefaultFileBuilders());

        return referenceCounter;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInModuleParameters()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInModuleParameters(QString const& parameterID,
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ModuleParameter> > > moduleParameters) const
    {
        int referenceCounter = 0;

        foreach (QSharedPointer<AL_IPXACTModels::ModuleParameter> parameter, *moduleParameters)
        {
            referenceCounter += countReferencesInSingleParameter(parameterID, parameter);
        }

        return referenceCounter;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInDesignConfigurationInstantiations()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInDesignConfigurationInstantiations(
        QString const& parameterID,
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation> > > instantiations) const
    {
        int referenceCounter = 0;

        foreach (QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation> configurationInstantiation, *instantiations)
        {
            referenceCounter +=
                countReferencesInSingleDesignConfigurationInstantiation(parameterID, configurationInstantiation);
        }

        return referenceCounter;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInDesignConfigurationInstantiation()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInSingleDesignConfigurationInstantiation(
        QString const& parameterID, QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation> instantiation) const
    {
        int refererenceCounter = 0;

        refererenceCounter += countReferencesInParameters(parameterID, instantiation->getParameters());
    
        QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference> configurationReference =
            instantiation->getDesignConfigurationReference();
        if (configurationReference && configurationReference->isValid())
        {
            refererenceCounter += countReferencesInConfigurableElementValues(
                parameterID, configurationReference->getConfigurableElementValues());
        }

        return refererenceCounter;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInDesignInstantiations()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInDesignInstantiations(QString const& parameterID) const
    {
        int referenceCounter = 0;

        foreach (QSharedPointer<AL_IPXACTModels::DesignInstantiation> instantiation, *component_->getDesignInstantiations())
        {
            referenceCounter += countReferencesInSingleDesigninstantiation(parameterID, instantiation);
        }

        return referenceCounter;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInDesigninstantiation()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInSingleDesigninstantiation(QString const& parameterID,
        QSharedPointer<AL_IPXACTModels::DesignInstantiation> instantiation) const
    {
        int referenceCounter = 0;

        QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference> designReference = instantiation->getDesignReference();
        if (designReference && designReference->isValid())
        {
            referenceCounter += countReferencesInConfigurableElementValues(
                parameterID, designReference->getConfigurableElementValues());
        }

        return referenceCounter;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInPorts()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInPorts(QString const& parameterID) const
    {
        int referenceCounter = 0;

        foreach (QSharedPointer<AL_IPXACTModels::Port> port, *component_->getPorts())
        {
            referenceCounter += countReferencesInSinglePort(parameterID, port);
        }

        return referenceCounter;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInSinglePort()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInSinglePort(QString const& parameterID,
        QSharedPointer<AL_IPXACTModels::Port> port) const
    {
        int referenceCounter = 0;

        referenceCounter += countReferencesInExpression(parameterID, port->getLeftBound());
        referenceCounter += countReferencesInExpression(parameterID, port->getRightBound());
        referenceCounter += countReferencesInExpression(parameterID, port->getArrayLeft());
        referenceCounter += countReferencesInExpression(parameterID, port->getArrayRight());
        referenceCounter += countReferencesInExpression(parameterID, port->getDefaultValue());

        return referenceCounter;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInBusInterfaces()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInBusInterfaces(QString const& parameterID) const
    {
        int referenceCounter = 0;

        foreach (QSharedPointer<AL_IPXACTModels::BusInterface> busInterface, *component_->getBusInterfaces())
        {
            referenceCounter += countReferencesInSingleBusInterface(parameterID, busInterface);
        }

        return referenceCounter;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInSingleBusInterface()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInSingleBusInterface(QString const& parameterID,
        QSharedPointer<AL_IPXACTModels::BusInterface> busInterface) const
    {
        int referenceCounter = 0;

        referenceCounter += countReferencesInParameters(parameterID, busInterface->getParameters());

        if (busInterface->getMirroredSlave())
        {
            referenceCounter +=
                countReferencesInMirroredSlaveInterface(parameterID, busInterface->getMirroredSlave());
        }
        if (busInterface->getMaster())
        {
            referenceCounter += countReferencesInMasterInterface(parameterID, busInterface->getMaster());
        }

        return referenceCounter;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInMirroredSlaveInterface()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInMirroredSlaveInterface(QString const& parameterID,
        QSharedPointer<AL_IPXACTModels::MirroredSlaveInterface> mirroredSlave) const
    {
        int referenceCounter = 0;

        referenceCounter += countReferencesInExpression(parameterID, mirroredSlave->getRange());
    
        foreach (QSharedPointer<AL_IPXACTModels::MirroredSlaveInterface::RemapAddress> remapAddress,
            *mirroredSlave->getRemapAddresses())
        {
            referenceCounter += countReferencesInRemapAddress(parameterID, remapAddress);
        }

        return referenceCounter;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInRemapAddress()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInRemapAddress(QString const& parameterID,
        QSharedPointer<AL_IPXACTModels::MirroredSlaveInterface::RemapAddress> remapAddress) const
    {
        return countReferencesInExpression(parameterID, remapAddress->remapAddress_);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInMasterInterface()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInMasterInterface(QString const& parameterID,
        QSharedPointer<AL_IPXACTModels::MasterInterface> master) const
    {
        return countReferencesInExpression(parameterID, master->getBaseAddress());
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInRemapStates()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInRemapStates(QString const& parameterID) const
    {
        int referenceCount = 0;

        foreach (QSharedPointer<AL_IPXACTModels::RemapState> remap, *component_->getRemapStates())
        {
            referenceCount += countReferencesInSingleRemapState(parameterID, remap);
        }

        return referenceCount;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInSingleRemapState()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInSingleRemapState(QString const& parameterID,
        QSharedPointer<AL_IPXACTModels::RemapState> remapState) const
    {
        int referenceCounter = 0;

        foreach (QSharedPointer<AL_IPXACTModels::RemapPort> port, *remapState->getRemapPorts())
        {
            referenceCounter += countReferencesInSingleRemapPort(parameterID, port);
        }

        return referenceCounter;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInSingleRemapPort()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInSingleRemapPort(QString const& parameterID,
        QSharedPointer<AL_IPXACTModels::RemapPort> port) const
    {
        return countReferencesInExpression(parameterID, port->getValue());
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countReferencesInIndirectInterfaces()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countReferencesInIndirectInterfaces(QString const& parameterID) const
    {
        int referenceCounter = 0;

        for (auto singleInterface : *component_->getIndirectInterfaces())
        {
            referenceCounter += countRefrencesInSingleIndirectInterface(parameterID, singleInterface);
        }

        return referenceCounter;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterReferenceCounter::countRefrencesInSingleIndirectInterface()
    //-----------------------------------------------------------------------------
    int ComponentParameterReferenceCounter::countRefrencesInSingleIndirectInterface(QString const& parameterID,
        QSharedPointer<AL_IPXACTModels::IndirectInterface> indirectInterface) const
    {
        return countReferencesInParameters(parameterID, indirectInterface->getParameters());
    }

}; // end of 'namespace AL_UI'