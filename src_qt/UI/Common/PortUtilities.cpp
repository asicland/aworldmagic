#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: PortUtilities.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Mikko Teuho
// Date: 26.02.2019
//
// Description:
// Utilities for port compatibilities.
//-----------------------------------------------------------------------------

#include "PortUtilities.h"

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: PortItemMatcher::getConnectableDirections()
    //-----------------------------------------------------------------------------
    QVector<AL_IPXACTModels::DirectionTypes::Direction> PortUtilities::getConnectableDirections(
        AL_IPXACTModels::DirectionTypes::Direction portDirection)
    {
        //! In -> Out & InOut & phantom
        //! Out -> In & InOut & phantom
        //! InOut -> InOut & phantom
        //! Phantom -> In & Out & InOut & Phantom
        QVector<AL_IPXACTModels::DirectionTypes::Direction> connectableDirections;
        if (portDirection == AL_IPXACTModels::DirectionTypes::IN)
        {
            connectableDirections = { AL_IPXACTModels::DirectionTypes::OUT, AL_IPXACTModels::DirectionTypes::INOUT, AL_IPXACTModels::DirectionTypes::DIRECTION_PHANTOM };
        }
        else if (portDirection == AL_IPXACTModels::DirectionTypes::OUT)
        {
            connectableDirections = { AL_IPXACTModels::DirectionTypes::IN, AL_IPXACTModels::DirectionTypes::INOUT, AL_IPXACTModels::DirectionTypes::DIRECTION_PHANTOM };
        }
        else if (portDirection == AL_IPXACTModels::DirectionTypes::INOUT)
        {
            connectableDirections =
            { AL_IPXACTModels::DirectionTypes::IN, AL_IPXACTModels::DirectionTypes::OUT, AL_IPXACTModels::DirectionTypes::INOUT, AL_IPXACTModels::DirectionTypes::DIRECTION_PHANTOM };
        }
        else if (portDirection == AL_IPXACTModels::DirectionTypes::DIRECTION_PHANTOM)
        {
            connectableDirections =
            { AL_IPXACTModels::DirectionTypes::IN, AL_IPXACTModels::DirectionTypes::OUT, AL_IPXACTModels::DirectionTypes::INOUT, AL_IPXACTModels::DirectionTypes::DIRECTION_PHANTOM };
        }

        return connectableDirections;
    }

    //-----------------------------------------------------------------------------
    // Function: PortUtilities::getConnectableHierarchicalDirections()
    //-----------------------------------------------------------------------------
    QVector<AL_IPXACTModels::DirectionTypes::Direction> PortUtilities::getConnectableHierarchicalDirections(
        AL_IPXACTModels::DirectionTypes::Direction portDirection)
    {
        QVector<AL_IPXACTModels::DirectionTypes::Direction> connectableDirections;

        connectableDirections.append(portDirection);

        return connectableDirections;
    }

    //-----------------------------------------------------------------------------
    // Function: PortUtilities::getDirectionIconPath()
    //-----------------------------------------------------------------------------
    QString PortUtilities::getDirectionIconPath(AL_IPXACTModels::DirectionTypes::Direction portDirection)
    {
        QString iconPath = ":resources/Res/cross.png";
        if (portDirection == AL_IPXACTModels::DirectionTypes::IN)
        {
            iconPath = ":resources/Res/input.png";
        }
        else if (portDirection == AL_IPXACTModels::DirectionTypes::OUT)
        {
            iconPath = ":resources/Res/output.png";
        }
        else if (portDirection == AL_IPXACTModels::DirectionTypes::INOUT)
        {
            iconPath = ":resources/Res/inout.png";
        }
        else if (portDirection == AL_IPXACTModels::DirectionTypes::DIRECTION_PHANTOM)
        {
            iconPath = ":resources/Res/phantom.png";
        }

        return iconPath;
    }

}; // end of 'namespace AL_UI'