#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: AL_IPXACTModels::DesignConfigurationInstantiationParameterFinder.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Janne Virtanen
// Date: 05.05.2017
//
// Description:
// For finding parameters with the correct ID.
//-----------------------------------------------------------------------------

#include "DesignConfigurationInstantiationParameterFinder.h"


namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: DesignConfigurationInstantiationParameterFinder::DesignConfigurationInstantiationParameterFinder()
    //-----------------------------------------------------------------------------
    DesignConfigurationInstantiationParameterFinder::DesignConfigurationInstantiationParameterFinder
        (QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation const> designConfigurationInstantiation)
        : designConfigurationInstantiation_(designConfigurationInstantiation)
    {
    }

    //-----------------------------------------------------------------------------
    // Function: DesignConfigurationInstantiationParameterFinder::~DesignConfigurationInstantiationParameterFinder()
    //-----------------------------------------------------------------------------
    DesignConfigurationInstantiationParameterFinder::~DesignConfigurationInstantiationParameterFinder()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: DesignConfigurationInstantiationParameterFinder::getParameterWithID()
    // Changed: 07.10.2026 — Override ParameterFinder::getParameterWithID(QStringView).
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Parameter> DesignConfigurationInstantiationParameterFinder::getParameterWithID(QStringView parameterId) const
    {
        // First, search for the parameter corresponding the id.
        QSharedPointer<AL_IPXACTModels::Parameter> parameter = searchParameter(parameterId);

        return parameter;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignConfigurationInstantiationParameterFinder::hasId()
    // Changed: 07.10.2026 — Override ParameterFinder::hasId(QStringView).
    //-----------------------------------------------------------------------------
    bool DesignConfigurationInstantiationParameterFinder::hasId(QStringView id) const
    {
        if (!designConfigurationInstantiation_.isNull() && searchParameter(id))
        {
            return true;
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignConfigurationInstantiationParameterFinder::nameForId()
    // Changed: 07.10.2026 — Override ParameterFinder::nameForId(QStringView).
    //-----------------------------------------------------------------------------
    QString DesignConfigurationInstantiationParameterFinder::nameForId(QStringView id) const
    {
        QSharedPointer <AL_IPXACTModels::Parameter> targetParameter = getParameterWithID(id);

        if (targetParameter)
        {
            return targetParameter->name();
        }

        return "";
    }

    //-----------------------------------------------------------------------------
    // Function: DesignConfigurationInstantiationParameterFinder::valueForId()
    // Changed: 07.10.2026 — Override ParameterFinder::valueForId(QStringView).
    //-----------------------------------------------------------------------------
    QString DesignConfigurationInstantiationParameterFinder::valueForId(QStringView id) const
    {
        QSharedPointer<AL_IPXACTModels::Parameter> targetParameter = getParameterWithID(id);

        if (targetParameter)
        {
            return targetParameter->getValue();
        }

        return "";
    }

    //-----------------------------------------------------------------------------
    // Function: DesignConfigurationInstantiationParameterFinder::getAllParameterIds()
    //-----------------------------------------------------------------------------
    QStringList DesignConfigurationInstantiationParameterFinder::getAllParameterIds() const
    {
        QStringList allParameterIds;

        if (designConfigurationInstantiation_)
        {
            foreach (QSharedPointer<AL_IPXACTModels::Parameter> parameter, *designConfigurationInstantiation_->getParameters())
            {
                allParameterIds.append(parameter->getValueId());
            }
        }

        allParameterIds.removeAll("");
        return allParameterIds;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignConfigurationInstantiationParameterFinder::getNumberOfParameters()
    //-----------------------------------------------------------------------------
    int DesignConfigurationInstantiationParameterFinder::getNumberOfParameters() const
    {
        int parameterCount = 0;
        if (designConfigurationInstantiation_)
        {
            parameterCount += designConfigurationInstantiation_->getParameters()->count();
        }
        return parameterCount;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignConfigurationInstantiationParameterFinder::setDesignConfigurationInstantiation()
    //-----------------------------------------------------------------------------
    void DesignConfigurationInstantiationParameterFinder::setDesignConfigurationInstantiation
        (QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation const> designConfigurationInstantiation)
    {
        designConfigurationInstantiation_ = designConfigurationInstantiation;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignConfigurationInstantiationParameterFinder::registerParameterModel()
    //-----------------------------------------------------------------------------
    void DesignConfigurationInstantiationParameterFinder::registerParameterModel(QAbstractItemModel const* /*model*/)
    {
        // Nothing to do.
    }

    //-----------------------------------------------------------------------------
    // Function: DesignConfigurationInstantiationParameterFinder::searchParameter()
    // Changed: 07.10.2026 — Compare value ids against a QStringView search key.
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Parameter> DesignConfigurationInstantiationParameterFinder::searchParameter(QStringView parameterId) const
    {
        if (designConfigurationInstantiation_)
        {
            foreach (QSharedPointer<AL_IPXACTModels::Parameter> parameter, *designConfigurationInstantiation_->getParameters())
            {
                if (parameter->getValueId() == parameterId)
                {
                    return parameter;
                }
            }
        }    

        return QSharedPointer<AL_IPXACTModels::Parameter>();
    }

}; // end of 'namespace AL_UI'