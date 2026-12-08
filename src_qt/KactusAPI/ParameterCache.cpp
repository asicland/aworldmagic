#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ParameterCache.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 06.09.2016
//
// Description:
// The cached implementation for finding parameters with the correct ID.
//-----------------------------------------------------------------------------

#include "ParameterCache.h"





namespace AL_KactusAPI
{

    //-----------------------------------------------------------------------------
    // Function: ParameterCache::ParameterCache()
    //-----------------------------------------------------------------------------
    ParameterCache::ParameterCache(QSharedPointer<const AL_IPXACTModels::Component> component) : QObject(nullptr),
    ComponentParameterFinder(component)
    {
        resetCache();
    }


    //-----
    // Function: ParameterCache::hasId()
    // Changed: 02.11.2026 — Cache miss uses the base lookup, which resolves a unique
    // parameter name after the id search. Digit-leading tokens stay a hash lookup
    // so expression constants do not scan the component.
    //-----
    //-----------------------------------------------------------------------------
    // Function: ParameterCache::hasId()
    //-----------------------------------------------------------------------------
    bool ParameterCache::hasId(QStringView id) const
    {
        if (availableParameters_.contains(id.toString()))
        {
            return true;
        }

        // Changed: 02.11.2026 — Numeric tokens are not parameter names. Skip the component scan.
        if (id.isEmpty() || id.front().isDigit())
        {
            return false;
        }

        return !ComponentParameterFinder::getParameterWithID(id).isNull();
    }

    //-----------------------------------------------------------------------------
    // Function: ParameterCache::getAllParameterIds()
    //-----------------------------------------------------------------------------
    QStringList ParameterCache::getAllParameterIds() const
    {
        return availableParameters_.keys();
    }

    //-----
    // Function: ParameterCache::getParameterWithID()
    // Changed: 02.11.2026 — Cache miss uses the base lookup so a unique parameter
    // name resolves when the expression token is not the parameterId. Digit-leading
    // tokens do not leave the cache.
    //-----
    //-----------------------------------------------------------------------------
    // Function: ParameterCache::getParameterWithID()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Parameter> ParameterCache::getParameterWithID(QStringView parameterId) const
    {
        // Cache key is parameterId. Added: 02.11.2026
        const QString parameterKey = parameterId.toString();
        if (availableParameters_.contains(parameterKey))
        {
            return availableParameters_.value(parameterKey);
        }

        // Changed: 02.11.2026 — Numeric tokens are not parameter names. Skip the component scan.
        if (parameterId.isEmpty() || parameterId.front().isDigit())
        {
            return QSharedPointer<AL_IPXACTModels::Parameter>();
        }

        return ComponentParameterFinder::getParameterWithID(parameterId);
    }

    //-----------------------------------------------------------------------------
    // Function: ParameterCache::getNumberOfParameters()
    //-----------------------------------------------------------------------------
    int ParameterCache::getNumberOfParameters() const
    {
	    return availableParameters_.count();
    }

    //-----------------------------------------------------------------------------
    // Function: ParameterCache::setComponent()
    //-----------------------------------------------------------------------------
    void ParameterCache::setComponent(QSharedPointer<AL_IPXACTModels::Component const> component)
    {
	    ComponentParameterFinder::setComponent(component);
	
        resetCache();
    }

    //-----------------------------------------------------------------------------
    // Function: ParameterCache::registerParameterModel()
    //-----------------------------------------------------------------------------
    void ParameterCache::registerParameterModel(QAbstractItemModel const* model)
    {
        ComponentParameterFinder::registerParameterModel(model);

        connect(model, SIGNAL(modelReset()), this, SLOT(resetCache()), Qt::UniqueConnection);
        connect(model, SIGNAL(rowsRemoved(QModelIndex const&, int, int)), this, SLOT(resetCache()), Qt::UniqueConnection);
        connect(model, SIGNAL(rowsInserted(QModelIndex const&, int, int)), this, SLOT(resetCache()), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: ParameterCache::resetCache()
    //-----------------------------------------------------------------------------
    void ParameterCache::resetCache()
    {
        availableParameters_.clear();
        for(QString const& id : ComponentParameterFinder::getAllParameterIds())
        {
            availableParameters_.insert(id, ComponentParameterFinder::getParameterWithID(id));
        }
    }

}; // end of 'namespace AL_KactusAPI'