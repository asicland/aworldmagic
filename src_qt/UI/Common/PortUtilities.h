//-----------------------------------------------------------------------------
// File: PortUtilities.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Mikko Teuho
// Date: 26.02.2019
//
// Description:
// Utilities for port compatibilities.
//-----------------------------------------------------------------------------

#pragma once



namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! Utilities for port compatibilities.
    //-----------------------------------------------------------------------------
    namespace PortUtilities
    {
        /*!
         *  Get the list of port directions connectible to the selected port direction.
         *
         *      @param [in] portDirection   The selected port direction.
         *
         *      @return List of connectible port directions.
         */
        QVector<AL_IPXACTModels::DirectionTypes::Direction> getConnectableDirections(AL_IPXACTModels::DirectionTypes::Direction portDirection);

        /*!
         *  Get the list of hierarchical port directions connectible to the selected port direction.
         *
         *      @param [in] portDirection   The selected port direction.
         *
         *      @return List of hierarchical connectible port directions.
         */
        QVector<AL_IPXACTModels::DirectionTypes::Direction> getConnectableHierarchicalDirections(
            AL_IPXACTModels::DirectionTypes::Direction portDirection);

        /*!
         *  Get the path for the icon matching the selected port direction.
         *
         *      @param [in] portDirection   The selected port direction.
         *
         *      @return Path containing the icon for the selected port direction.
         */
        QString getDirectionIconPath(AL_IPXACTModels::DirectionTypes::Direction portDirection);
    }

    //-----------------------------------------------------------------------------

}; // end of 'namespace AL_UI'

