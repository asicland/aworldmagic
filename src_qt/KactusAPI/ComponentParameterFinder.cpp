#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ComponentParameterFinder.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 15.01.2015
//
// Description:
// The implementation for finding parameters with the correct ID.
//-----------------------------------------------------------------------------

#include "ComponentParameterFinder.h"













namespace AL_KactusAPI
{


    //-----------------------------------------------------------------------------
    // Function: ComponentParameterFinder::ComponentParameterFinder()
    //-----------------------------------------------------------------------------
    ComponentParameterFinder::ComponentParameterFinder(QSharedPointer<AL_IPXACTModels::Component const> component) noexcept :
    component_(component)
    {
    }

    //-----
    // Function: ComponentParameterFinder::getParameterWithID()
    // Changed: 02.11.2026 — Id search stays in searchParameter(). A miss then resolves
    // a unique parameter name, except for tokens that start with a digit.
    //-----
    //-----------------------------------------------------------------------------
    // Function: ComponentParameterFinder::getParameterWithID()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Parameter> ComponentParameterFinder::getParameterWithID(QStringView parameterId) const
    {
        if (QSharedPointer<AL_IPXACTModels::Parameter> parameter = searchParameter(parameterId))
        {
            return parameter;
        }

        return findUniqueParameterByName(parameterId);
    }

    //-----
    // Function: ComponentParameterFinder::hasId()
    // Changed: 02.11.2026 — Follow getParameterWithID() so a unique parameter name counts as found.
    //-----
    //-----------------------------------------------------------------------------
    // Function: ComponentParameterFinder::hasId()
    //-----------------------------------------------------------------------------
    bool ComponentParameterFinder::hasId(QStringView id) const
    {
        return !getParameterWithID(id).isNull();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterFinder::nameForId()
    //-----------------------------------------------------------------------------
    QString ComponentParameterFinder::nameForId(QStringView id) const
    {
       if (QSharedPointer <AL_IPXACTModels::Parameter> targetParameter = getParameterWithID(id);  targetParameter)
       {
           return targetParameter->name();
       }
       return QString();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterFinder::valueForId()
    //-----------------------------------------------------------------------------
    QString ComponentParameterFinder::valueForId(QStringView id) const
    {
        QSharedPointer<AL_IPXACTModels::Parameter> targetParameter = getParameterWithID(id);

        if (targetParameter)
        {
            return targetParameter->getValue();
        }

        return QString();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterFinder::getAllParameterIds()
    //-----------------------------------------------------------------------------
    QStringList ComponentParameterFinder::getAllParameterIds() const
    {
        QStringList allParameterIds;

        if (!component_.isNull())
        {
            for (QSharedPointer<AL_IPXACTModels::Parameter> parameter : *component_->getParameters())
            {
                allParameterIds.append(parameter->getValueId());
            }

            for (QSharedPointer<AL_IPXACTModels::Parameter> cpuParameter : allCpuParameters())
            {
                allParameterIds.append(cpuParameter->getValueId());
            }

            for (QSharedPointer<AL_IPXACTModels::Parameter> generatorParameter : allGeneratorParameters())
            {
                allParameterIds.append(generatorParameter->getValueId());
            }

            for (QSharedPointer<AL_IPXACTModels::Parameter> busInterfaceParameter : allBusInterfaceParameters())
            {
                allParameterIds.append(busInterfaceParameter->getValueId());
            }

            for (QSharedPointer<AL_IPXACTModels::Parameter> addressSpaceParameter : allAddressSpaceParameters())
            {
                allParameterIds.append(addressSpaceParameter->getValueId());
            }

            for (QSharedPointer<AL_IPXACTModels::Parameter> registerParameter : allRegisterParameters())
            {
                allParameterIds.append(registerParameter->getValueId());
            }

            for (auto indirectInterfaceParameter : allIndirectInterfacesParameters())
            {
                allParameterIds.append(indirectInterfaceParameter->getValueId());
            }
        }

        allParameterIds.removeAll(QString());
        return allParameterIds;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterFinder::getNumberOfParameters()
    //-----------------------------------------------------------------------------
    int ComponentParameterFinder::getNumberOfParameters() const
    {
        int parameterCount = 0;
        if (!component_.isNull())
        {
            parameterCount += component_->getParameters()->count();
            parameterCount += allGeneratorParameters().count();
            parameterCount += allCpuParameters().count();
            parameterCount += allAddressSpaceParameters().count();
            parameterCount += busInterfaceParameterCount();
            parameterCount += registerParameterCount();
            parameterCount += allIndirectInterfacesParameters().count();
        }
        return parameterCount;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterFinder::registerParameterModel()
    //-----------------------------------------------------------------------------
    void ComponentParameterFinder::registerParameterModel(QAbstractItemModel const* /*model*/)
    {
        // Nothing to do.
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterFinder::setComponent()
    //-----------------------------------------------------------------------------
    void ComponentParameterFinder::setComponent(QSharedPointer<AL_IPXACTModels::Component const> component)
    {
        component_ = component;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterFinder::searchParameter()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Parameter> ComponentParameterFinder::searchParameter(QStringView parameterId) const
    {
        if (component_)
        {
            foreach (QSharedPointer<AL_IPXACTModels::Parameter> parameter, *component_->getParameters())
            {
                if (parameter->getValueId() == parameterId)
                {
                    return parameter;
                }
            }

            foreach (QSharedPointer<AL_IPXACTModels::Parameter> busInterfaceParameter, allBusInterfaceParameters())
            {
                if (busInterfaceParameter->getValueId() == parameterId)
                {
                    return busInterfaceParameter;
                }
            }

            foreach (QSharedPointer<AL_IPXACTModels::Parameter> cpuParameter, allCpuParameters())
            {
                if (cpuParameter->getValueId() == parameterId)
                {
                    return cpuParameter;
                }
            }

            foreach (QSharedPointer<AL_IPXACTModels::Parameter> generatorParameter, allGeneratorParameters())
            {
                if (generatorParameter->getValueId() == parameterId)
                {
                    return generatorParameter;
                }
            }

            foreach (QSharedPointer<AL_IPXACTModels::Parameter> addressSpaceParameter, allAddressSpaceParameters())
            {
                if (addressSpaceParameter->getValueId() == parameterId)
                {
                    return addressSpaceParameter;
                }
            }

            foreach (QSharedPointer<AL_IPXACTModels::Parameter> registerParameter, allRegisterParameters())
            {
                if (registerParameter->getValueId() == parameterId)
                {
                    return registerParameter;
                }
            }

            for (auto indirectInterfaceParameter : allIndirectInterfacesParameters())
            {
                if (indirectInterfaceParameter->getValueId() == parameterId)
                {
                    return indirectInterfaceParameter;
                }
            }
        }    

        return QSharedPointer<AL_IPXACTModels::Parameter>();
    }

    //-----
    // Function: ComponentParameterFinder::findUniqueParameterByName()
    // Date: 02.11.2026
    // Expression tokens often store the parameter name. Return that parameter only
    // when one parameter has the name, so a duplicated name is left unresolved.
    //-----
    QSharedPointer<AL_IPXACTModels::Parameter> ComponentParameterFinder::findUniqueParameterByName(
        QStringView parameterName) const
    {
        if (!component_ || parameterName.isEmpty() || parameterName.front().isDigit())
        {
            return QSharedPointer<AL_IPXACTModels::Parameter>();
        }

        // Parameter whose name equals the token. Kept only while that name is unique. Added: 02.11.2026
        QSharedPointer<AL_IPXACTModels::Parameter> uniqueNameMatch;
        // How many parameters share the token as their name. Added: 02.11.2026
        int nameMatchCount = 0;

        // Count name matches. An id match is handled by searchParameter() before this runs. Added: 02.11.2026
        auto considerName = [&](QSharedPointer<AL_IPXACTModels::Parameter> const& parameter)
        {
            if (parameter && parameter->name() == parameterName)
            {
                ++nameMatchCount;
                uniqueNameMatch = parameter;
            }
        };

        for (QSharedPointer<AL_IPXACTModels::Parameter> const& parameter : *component_->getParameters())
        {
            considerName(parameter);
        }

        for (QSharedPointer<AL_IPXACTModels::Parameter> const& parameter : allBusInterfaceParameters())
        {
            considerName(parameter);
        }

        for (QSharedPointer<AL_IPXACTModels::Parameter> const& parameter : allCpuParameters())
        {
            considerName(parameter);
        }

        for (QSharedPointer<AL_IPXACTModels::Parameter> const& parameter : allGeneratorParameters())
        {
            considerName(parameter);
        }

        for (QSharedPointer<AL_IPXACTModels::Parameter> const& parameter : allAddressSpaceParameters())
        {
            considerName(parameter);
        }

        for (QSharedPointer<AL_IPXACTModels::Parameter> const& parameter : allRegisterParameters())
        {
            considerName(parameter);
        }

        for (QSharedPointer<AL_IPXACTModels::Parameter> const& parameter : allIndirectInterfacesParameters())
        {
            considerName(parameter);
        }

        if (nameMatchCount == 1)
        {
            return uniqueNameMatch;
        }

        return QSharedPointer<AL_IPXACTModels::Parameter>();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterFinder::allBusInterfaceParameters()
    //-----------------------------------------------------------------------------
    QList<QSharedPointer<AL_IPXACTModels::Parameter> > ComponentParameterFinder::allBusInterfaceParameters() const
    {
        QList<QSharedPointer<AL_IPXACTModels::Parameter> > busInterfaceParameters;
        for (QSharedPointer<AL_IPXACTModels::BusInterface> busInterface : *component_->getBusInterfaces())
        {
            busInterfaceParameters.append(*busInterface->getParameters());
        }

        return busInterfaceParameters;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterFinder::allCpuParameters()
    //-----------------------------------------------------------------------------
    QList<QSharedPointer<AL_IPXACTModels::Parameter> > ComponentParameterFinder::allCpuParameters() const
    {
        QList<QSharedPointer<AL_IPXACTModels::Parameter> > cpuParameters;
        for (QSharedPointer<AL_IPXACTModels::Cpu> cpu : *component_->getCpus())
        {
            cpuParameters.append(*cpu->getParameters());
        }

        return cpuParameters;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterFinder::allGeneratorParameters()
    //-----------------------------------------------------------------------------
    QList<QSharedPointer<AL_IPXACTModels::Parameter> > ComponentParameterFinder::allGeneratorParameters() const
    {
        QList<QSharedPointer<AL_IPXACTModels::Parameter> > generatorParameters;
        for (QSharedPointer<AL_IPXACTModels::ComponentGenerator> generator : *component_->getComponentGenerators())
        {
            generatorParameters.append(*generator->getParameters());
        }

        return generatorParameters;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterFinder::allAddressSpaceParameters()
    //-----------------------------------------------------------------------------
    QList<QSharedPointer<AL_IPXACTModels::Parameter> > ComponentParameterFinder::allAddressSpaceParameters() const
    {
        QList<QSharedPointer<AL_IPXACTModels::Parameter> > parameters;
        for (QSharedPointer<AL_IPXACTModels::AddressSpace> addressSpace : *component_->getAddressSpaces())
        {
            parameters.append(*addressSpace->getParameters());

            if (addressSpace->getLocalMemoryMap())
            {
                for (QSharedPointer<AL_IPXACTModels::MemoryBlockBase> memoryBlock : *addressSpace->getLocalMemoryMap()->getMemoryBlocks())
                {
                    QSharedPointer<AL_IPXACTModels::AddressBlock> addressBlock = memoryBlock.dynamicCast<AL_IPXACTModels::AddressBlock>();
                    if (addressBlock)
                    {
                        for (QSharedPointer<AL_IPXACTModels::RegisterBase> registerBase : *addressBlock->getRegisterData())
                        {
                            parameters.append(*registerBase->getParameters());
                        }
                    }
                }
            }
        }

        return parameters;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterFinder::allRegisterParameters()
    //-----------------------------------------------------------------------------
    QList<QSharedPointer<AL_IPXACTModels::Parameter> > ComponentParameterFinder::allRegisterParameters() const
    {
        QList<QSharedPointer<AL_IPXACTModels::Parameter> > registerParameters;
        for (QSharedPointer<AL_IPXACTModels::MemoryMapBase> memoryMap : *component_->getMemoryMaps())
        {
            for (QSharedPointer<AL_IPXACTModels::MemoryBlockBase> memoryBlock : *memoryMap->getMemoryBlocks())
            {
                QSharedPointer<AL_IPXACTModels::AddressBlock> addressBlock = memoryBlock.dynamicCast<AL_IPXACTModels::AddressBlock>();
                if (addressBlock)
                {
                    for (QSharedPointer<AL_IPXACTModels::RegisterBase> registerBase : *addressBlock->getRegisterData())
                    {
                        registerParameters.append(*registerBase->getParameters());
                    }
                }
            }
        }

        return registerParameters;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterFinder::busInterfaceParameterCount()
    //-----------------------------------------------------------------------------
    int ComponentParameterFinder::busInterfaceParameterCount() const
    {
        int parameterCount = 0;
        for (QSharedPointer<AL_IPXACTModels::BusInterface> busInterface : *component_->getBusInterfaces())
        {
            parameterCount += busInterface->getParameters()->count();
        }

        return parameterCount;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterFinder::registerParameterCount()
    //-----------------------------------------------------------------------------
    int ComponentParameterFinder::registerParameterCount() const
    {
        int parameterCount = 0;

        for (QSharedPointer<AL_IPXACTModels::MemoryMapBase> memoryMap : *component_->getMemoryMaps())
        {
            for (QSharedPointer<AL_IPXACTModels::MemoryBlockBase> memoryBlock : *memoryMap->getMemoryBlocks())
            {
                QSharedPointer<AL_IPXACTModels::AddressBlock> addressBlock = memoryBlock.dynamicCast<AL_IPXACTModels::AddressBlock>();
                if (addressBlock)
                {
                    for (QSharedPointer<AL_IPXACTModels::RegisterBase> registerBase : *addressBlock->getRegisterData())
                    {
                        parameterCount += registerBase->getParameters()->count();
                    }
                }
            }
        }

        return parameterCount;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterFinder::allIndirectInterfacesParameters()
    //-----------------------------------------------------------------------------
    QList<QSharedPointer<AL_IPXACTModels::Parameter> > ComponentParameterFinder::allIndirectInterfacesParameters() const
    {
        QList<QSharedPointer<AL_IPXACTModels::Parameter> > indirectInterfacesParameters;

        for (auto indirectInterface : *component_->getIndirectInterfaces())
        {
            indirectInterfacesParameters.append(*indirectInterface->getParameters());
        }

        return indirectInterfacesParameters;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentParameterFinder::getComponent()
    //-----------------------------------------------------------------------------
    QSharedPointer<const AL_IPXACTModels::Component> ComponentParameterFinder::getComponent() const noexcept
    {
        return component_;
    }

} // end of 'namespace AL_KactusAPI'