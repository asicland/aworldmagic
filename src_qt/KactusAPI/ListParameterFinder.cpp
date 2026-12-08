#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ListParameterFinder.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 24.03.2015
//
// Description:
// The implementation for finding parameters from a list with the correct ID.
//-----------------------------------------------------------------------------

#include "ListParameterFinder.h"

namespace AL_KactusAPI
{

    //-----------------------------------------------------------------------------
    // Function: ListParameterFinder::ListParameterFinder()
    //-----------------------------------------------------------------------------
    ListParameterFinder::ListParameterFinder():
    ParameterFinder()
    {

    }


    //-----------------------------------------------------------------------------
    // Function: ListParameterFinder::getParameterWithID()
    // Changed: 06.11.2026 — Id search stays first. A miss then resolves a unique
    // parameter name, except for tokens that start with a digit.
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Parameter> ListParameterFinder::getParameterWithID(QStringView parameterId) const
    {
        if (parameterList_)
        {
            for (QSharedPointer<AL_IPXACTModels::Parameter> parameter : *parameterList_)
            {
                if (parameter->getValueId().compare(parameterId) == 0)
                {
                    return parameter;
                }
            }
        }

        return FindUniqueParameterByName(parameterId);
    }

    //-----------------------------------------------------------------------------
    // Function: ListParameterFinder::hasId()
    // Changed: 06.11.2026 — A unique parameter name counts as found, matching getParameterWithID().
    //-----------------------------------------------------------------------------
    bool ListParameterFinder::hasId(QStringView id) const
    {
        return !getParameterWithID(id).isNull();
    }

    //-----------------------------------------------------------------------------
    // Function: ListParameterFinder::nameForId()
    //-----------------------------------------------------------------------------
    QString ListParameterFinder::nameForId(QStringView id) const
    {
        QSharedPointer<AL_IPXACTModels::Parameter> targetParameter = getParameterWithID(id);
        if (targetParameter)
        {
            return targetParameter->name();
        }
        else
        {
            return QString();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ListParameterFinder::valueForId()
    //-----------------------------------------------------------------------------
    QString ListParameterFinder::valueForId(QStringView id) const
    {
        QSharedPointer<AL_IPXACTModels::Parameter> targetParameter = getParameterWithID(id);
        if (targetParameter)
        {
            return targetParameter->getValue();
        }
        else
        {
            return QString();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ListParameterFinder::getAllParameterIds()
    //-----------------------------------------------------------------------------
    QStringList ListParameterFinder::getAllParameterIds() const
    {
        QStringList allParameterIds;

        if (parameterList_)
        {
            for (QSharedPointer<AL_IPXACTModels::Parameter> parameter : *parameterList_)
            {
                allParameterIds.append(parameter->getValueId());
            }
        }

        allParameterIds.removeAll(QString());
        return allParameterIds;
    }

    //-----------------------------------------------------------------------------
    // Function: ListParameterFinder::getNumberOfParameters()
    //-----------------------------------------------------------------------------
    int ListParameterFinder::getNumberOfParameters() const noexcept
    {
        return parameterList_->size();
    }

    //-----------------------------------------------------------------------------
    // Function: ListParameterFinder::setParameterList()
    //-----------------------------------------------------------------------------
    void ListParameterFinder::setParameterList(QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter> > > parameterList) noexcept
    {
        parameterList_ = parameterList;
    }

    //-----
    // Function: ListParameterFinder::FindUniqueParameterByName()
    // Date: 06.11.2026
    // Expression tokens often store the parameter name. Return that parameter only
    // when one parameter in the list has the name.
    //-----
    QSharedPointer<AL_IPXACTModels::Parameter> ListParameterFinder::FindUniqueParameterByName(
        QStringView parameterName) const
    {
        if (!parameterList_ || parameterName.isEmpty() || parameterName.front().isDigit())
        {
            return QSharedPointer<AL_IPXACTModels::Parameter>();
        }

        // Parameter whose name equals the token. Kept only while that name is unique. Added: 06.11.2026
        QSharedPointer<AL_IPXACTModels::Parameter> uniqueNameMatch;
        // How many parameters share the token as their name. Added: 06.11.2026
        int nameMatchCount = 0;

        for (QSharedPointer<AL_IPXACTModels::Parameter> const& parameter : *parameterList_)
        {
            // An id match is handled by getParameterWithID() before this runs. Added: 06.11.2026
            if (parameter && parameter->name() == parameterName)
            {
                ++nameMatchCount;
                uniqueNameMatch = parameter;
            }
        }

        if (nameMatchCount == 1)
        {
            return uniqueNameMatch;
        }

        return QSharedPointer<AL_IPXACTModels::Parameter>();
    }

    //-----------------------------------------------------------------------------
    // Function: ListParameterFinder::registerParameterModel()
    //-----------------------------------------------------------------------------
    void ListParameterFinder::registerParameterModel(QAbstractItemModel const* /*model*/)
    {
        // Nothing to do.
    }

}; // end of 'namespace AL_KactusAPI'