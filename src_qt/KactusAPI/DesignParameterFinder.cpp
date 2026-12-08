#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: DesignParameterFinder.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 04.04.2022
//
// Description:
// The implementation for finding parameters for designs.
//-----------------------------------------------------------------------------

#include "DesignParameterFinder.h"

namespace AL_KactusAPI
{

    //-----------------------------------------------------------------------------
    // Function: ComponentInstanceParameterFinder::ComponentInstanceParameterFinder()
    //-----------------------------------------------------------------------------
    DesignParameterFinder::DesignParameterFinder(QSharedPointer<AL_IPXACTModels::DesignInstantiation> designInstantiation):
    ListParameterFinder(),
    configurableElementValues_(0)
    {
        if (designInstantiation && designInstantiation->getDesignReference())
        {
            configurableElementValues_ = designInstantiation->getDesignReference()->getConfigurableElementValues();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: DesignParameterFinder::valueForId()
    //-----------------------------------------------------------------------------
    QString DesignParameterFinder::valueForId(QString const& id) const
    {
        if (configurableElementValues_)
        {
            foreach(QSharedPointer<AL_IPXACTModels::ConfigurableElementValue> element, *configurableElementValues_)
            {
                if (element->getReferenceId().compare(id) == 0)
                {
                    return element->getConfigurableValue();
                }
            }
        }

        return ListParameterFinder::valueForId(id);
    }

}; // end of 'namespace AL_KactusAPI'
