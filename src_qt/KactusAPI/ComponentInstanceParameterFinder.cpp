#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ComponentInstanceParameterFinder.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 13.01.2017
//
// Description:
// The implementation for finding parameters for component instance.
//-----------------------------------------------------------------------------

#include "ComponentInstanceParameterFinder.h"





namespace AL_KactusAPI
{

    //-----------------------------------------------------------------------------
    // Function: ComponentInstanceParameterFinder::ComponentInstanceParameterFinder()
    //-----------------------------------------------------------------------------
    ComponentInstanceParameterFinder::ComponentInstanceParameterFinder(
        QSharedPointer<const AL_IPXACTModels::ComponentInstance> componentInstance,
        QSharedPointer<const AL_IPXACTModels::Component> component) : 
    ParameterCache(component),
        componentInstance_(componentInstance)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ComponentInstanceParameterFinder::~ComponentInstanceParameterFinder()
    //-----------------------------------------------------------------------------
    ComponentInstanceParameterFinder::~ComponentInstanceParameterFinder()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ComponentInstanceParameterFinder::valueForId()
    //-----------------------------------------------------------------------------
    QString ComponentInstanceParameterFinder::valueForId(QString const& id) const
    {
        foreach (QSharedPointer<AL_IPXACTModels::ConfigurableElementValue> element, *componentInstance_->getConfigurableElementValues())
        {
            if (element->getReferenceId().compare(id) == 0)
            {
                return element->getConfigurableValue();
            }
        }

        return ParameterCache::valueForId(id);
    }

}; // end of 'namespace AL_KactusAPI'