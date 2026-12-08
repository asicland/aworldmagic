#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: TopComponentParameterFinder.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 18.03.2015
//
// Description:
// Parameter finder for design top component.
//-----------------------------------------------------------------------------

#include "TopComponentParameterFinder.h"


namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: TopComponentParameterFinder::TopComponentParameterFinder()
    //-----------------------------------------------------------------------------
    TopComponentParameterFinder::TopComponentParameterFinder(QSharedPointer<AL_IPXACTModels::Component> component):
    component_(component)
    {

    }


    //-----------------------------------------------------------------------------
    // Function: TopComponentParameterFinder::getParameterWithID()
    // Changed: 06.11.2026 — Id search stays first. A miss then resolves a unique
    // parameter name, except for tokens that start with a digit.
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Parameter> TopComponentParameterFinder::getParameterWithID(QStringView parameterId) const
    {
        if (QSharedPointer<AL_IPXACTModels::Parameter> parameter = FindParameterById(parameterId))
        {
            return parameter;
        }

        if (QSharedPointer<AL_IPXACTModels::Parameter> parameter = FindUniqueParameterByName(parameterId))
        {
            return parameter;
        }

        return QSharedPointer<AL_IPXACTModels::Parameter>(new AL_IPXACTModels::Parameter());
    }

    //-----------------------------------------------------------------------------
    // Function: TopComponentParameterFinder::hasId()
    // Changed: 06.11.2026 — A unique parameter name counts as found, matching getParameterWithID().
    //-----------------------------------------------------------------------------
    bool TopComponentParameterFinder::hasId(QStringView id) const
    {
        if (FindParameterById(id))
        {
            return true;
        }

        return !FindUniqueParameterByName(id).isNull();
    }

    //-----------------------------------------------------------------------------
    // Function: TopComponentParameterFinder::nameForId()
    //-----------------------------------------------------------------------------
    QString TopComponentParameterFinder::nameForId(QStringView id) const
    {
        QSharedPointer <AL_IPXACTModels::Parameter> targetParameter = getParameterWithID(id);
        return targetParameter->name();
    }

    //-----------------------------------------------------------------------------
    // Function: TopComponentParameterFinder::valueForId()
    //-----------------------------------------------------------------------------
    QString TopComponentParameterFinder::valueForId(QStringView id) const
    {
        QSharedPointer <AL_IPXACTModels::Parameter> targetParameter = getParameterWithID(id);
        return targetParameter->getValue();
    }

    //-----------------------------------------------------------------------------
    // Function: TopComponentParameterFinder::getAllParameterIds()
    //-----------------------------------------------------------------------------
    QStringList TopComponentParameterFinder::getAllParameterIds() const
    {
        QStringList allParameterIds;

        if (!component_.isNull())
        {
            for (QSharedPointer<AL_IPXACTModels::Parameter> parameter : *component_->getParameters())
            {
                allParameterIds.append(parameter->getValueId());
            }

            for (QSharedPointer<AL_IPXACTModels::Parameter> parameter : activeViewParameters())
            {
                allParameterIds.append(parameter->getValueId());
            }
        }

        return allParameterIds;
    }

    //-----------------------------------------------------------------------------
    // Function: TopComponentParameterFinder::getNumberOfParameters()
    //-----------------------------------------------------------------------------
    int TopComponentParameterFinder::getNumberOfParameters() const
    {
        return getAllParameterIds().size();
    }

    //-----------------------------------------------------------------------------
    // Function: TopComponentParameterFinder::setComponent()
    //-----------------------------------------------------------------------------
    void TopComponentParameterFinder::setComponent(QSharedPointer<AL_IPXACTModels::Component> component)
    {
        component_ = component;
    }

    //-----------------------------------------------------------------------------
    // Function: TopComponentParameterFinder::setActiveView()
    //-----------------------------------------------------------------------------
    void TopComponentParameterFinder::setActiveView(QSharedPointer<AL_IPXACTModels::View> view)
    {
        activeView_ = view;
    }

    //-----------------------------------------------------------------------------
    // Function: TopComponentParameterFinder::registerParameterModel()
    //-----------------------------------------------------------------------------
    void TopComponentParameterFinder::registerParameterModel(QAbstractItemModel const* /*model*/)
    {
        // Nothing to do.
    }

    //-----
    // Function: TopComponentParameterFinder::FindParameterById()
    // Date: 06.11.2026
    // Id search used by getParameterWithID() and hasId() before the unique-name fallback.
    //-----
    QSharedPointer<AL_IPXACTModels::Parameter> TopComponentParameterFinder::FindParameterById(QStringView parameterId) const
    {
        if (component_.isNull())
        {
            return QSharedPointer<AL_IPXACTModels::Parameter>();
        }

        for (QSharedPointer<AL_IPXACTModels::Parameter> parameter : *component_->getParameters())
        {
            if (parameter->getValueId() == parameterId)
            {
                return parameter;
            }
        }

        for (QSharedPointer<AL_IPXACTModels::Parameter> viewParameter : activeViewParameters())
        {
            if (viewParameter->getValueId() == parameterId)
            {
                return viewParameter;
            }
        }

        return QSharedPointer<AL_IPXACTModels::Parameter>();
    }

    //-----
    // Function: TopComponentParameterFinder::FindUniqueParameterByName()
    // Date: 06.11.2026
    // Expression tokens often store the parameter name. Return that parameter only
    // when one component or active-view parameter has the name.
    //-----
    QSharedPointer<AL_IPXACTModels::Parameter> TopComponentParameterFinder::FindUniqueParameterByName(
        QStringView parameterName) const
    {
        if (component_.isNull() || parameterName.isEmpty() || parameterName.front().isDigit())
        {
            return QSharedPointer<AL_IPXACTModels::Parameter>();
        }

        // Parameter whose name equals the token. Kept only while that name is unique. Added: 06.11.2026
        QSharedPointer<AL_IPXACTModels::Parameter> uniqueNameMatch;
        // How many parameters share the token as their name. Added: 06.11.2026
        int nameMatchCount = 0;

        // Count name matches. An id match is handled by FindParameterById() before this runs. Added: 06.11.2026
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

        for (QSharedPointer<AL_IPXACTModels::Parameter> const& parameter : activeViewParameters())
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
    // Function: TopComponentParameterFinder::activeViewParameters()
    //-----------------------------------------------------------------------------
    QList<QSharedPointer<AL_IPXACTModels::Parameter> > TopComponentParameterFinder::activeViewParameters() const
    {
        QList<QSharedPointer<AL_IPXACTModels::Parameter> > viewParameters;

        if (!activeView_)
        {
            return viewParameters;
        }

        QSharedPointer<AL_IPXACTModels::ComponentInstantiation> instantiation = component_->getModel()->
            findComponentInstantiation(activeView_->getComponentInstantiationRef());

        if (!instantiation)
        {
            return viewParameters;
        }

        viewParameters.append(*instantiation->getParameters());

        for (QSharedPointer<AL_IPXACTModels::ModuleParameter> parameter : *instantiation->getModuleParameters())
        {
            viewParameters.append(parameter);
        }

        return viewParameters;
    }

}; // end of 'namespace AL_UI'