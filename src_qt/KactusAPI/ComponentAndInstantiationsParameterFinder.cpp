#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ComponentAndInstantiationsParameterFinder.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 02.04.2020
//
// Description:
// The implementation for finding parameters from the full component with the correct ID.
//-----------------------------------------------------------------------------

#include "ComponentAndInstantiationsParameterFinder.h"


namespace AL_KactusAPI
{

    //-----------------------------------------------------------------------------
    // Function: ComponentAndInstantiationsParameterFinder::ComponentAndInstantiationsParameterFinder()
    //-----------------------------------------------------------------------------
    ComponentAndInstantiationsParameterFinder::ComponentAndInstantiationsParameterFinder(QSharedPointer<AL_IPXACTModels::Component const> component) noexcept :
    ComponentParameterFinder(component)
    {
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentAndInstantiationsParameterFinder::getAllParameterIds()
    //-----------------------------------------------------------------------------
    QStringList ComponentAndInstantiationsParameterFinder::getAllParameterIds() const
    {
        QStringList allParameterIds = ComponentParameterFinder::getAllParameterIds();

        for (auto instantiationParameter : allInstantiationsParameters())
        {
            allParameterIds.append(instantiationParameter->getValueId());
        }

        allParameterIds.removeAll(QString());
        return allParameterIds;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentAndInstantiationsParameterFinder::getNumberOfParameters()
    //-----------------------------------------------------------------------------
    int ComponentAndInstantiationsParameterFinder::getNumberOfParameters() const
    {
        int parameterCount = ComponentParameterFinder::getNumberOfParameters();
        parameterCount += allInstantiationsParameters().count();
    
        return parameterCount;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentAndInstantiationsParameterFinder::searchParameter()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Parameter> ComponentAndInstantiationsParameterFinder::searchParameter(QStringView parameterId)
        const
    {
        QSharedPointer<AL_IPXACTModels::Parameter> parameter = ComponentParameterFinder::searchParameter(parameterId);
        if (parameter)
        {
            return parameter;
        }
        
        for (auto const& instantiationParameter : allInstantiationsParameters())
        {
            if (instantiationParameter->getValueId() == parameterId)
            {
                return instantiationParameter;
            }
        }
        

        return QSharedPointer<AL_IPXACTModels::Parameter>();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentAndInstantiationsParameterFinder::allInstantiationsParameters()
    //-----------------------------------------------------------------------------
    QList<QSharedPointer<AL_IPXACTModels::Parameter> > ComponentAndInstantiationsParameterFinder::allInstantiationsParameters() const
    {
        QList<QSharedPointer<AL_IPXACTModels::Parameter> > instantiationsParameters;
        for (auto instantiation : *getComponent()->getComponentInstantiations())
        {
            instantiationsParameters.append(*instantiation->getParameters());

            for (auto moduleParameter : *instantiation->getModuleParameters())
            {
                instantiationsParameters.append(moduleParameter);
            }
        }

        for (auto instantiation : *getComponent()->getDesignConfigurationInstantiations())
        {
            instantiationsParameters.append(*instantiation->getParameters());
        }

        return instantiationsParameters;
    }

}; // end of 'namespace AL_KactusAPI'