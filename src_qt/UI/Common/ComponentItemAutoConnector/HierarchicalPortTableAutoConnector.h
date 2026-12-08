//-----------------------------------------------------------------------------
// File: HierarchicalPortTableAutoConnector.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 01.03.2019
//
// Description:
// Automatically connects ports of a component item and a top level component.
//-----------------------------------------------------------------------------

#pragma once


#include <UI/Common/ComponentItemAutoConnector/PortTableAutoConnector.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! Automatically connects ports of two components.
    //-----------------------------------------------------------------------------
    class HierarchicalPortTableAutoConnector : public PortTableAutoConnector
    {
    public:

        /*!
         *  The constructor.
         */
        HierarchicalPortTableAutoConnector() = default;

        /*!
         *  Destructor.
         */
        virtual ~HierarchicalPortTableAutoConnector() = default;

        // No copying. No assignments.
        HierarchicalPortTableAutoConnector(HierarchicalPortTableAutoConnector const& rhs) = delete;
        HierarchicalPortTableAutoConnector& operator=(HierarchicalPortTableAutoConnector const& rhs) = delete;

    private:

        /*!
         *  Get connectible port directions for the selected port direction.
         *
         *      @param [in] portDirection   The selected port direction.
         *
         *      @return List of connectible port directions.
         */
        virtual QVector<AL_IPXACTModels::DirectionTypes::Direction> getConnectableDirections(AL_IPXACTModels::DirectionTypes::Direction portDirection)
            const;
        /*!
         *	Find items that are already connected to populate the connection table with.
         *
         *    @param [in] firstInstanceName   The first component.
         *    @param [in] secondInstanceName  The second component.
         *    @param [in] design              The containing design.
         *
         * 	    @return List of item connected item pairs.
         */
        virtual QList<QPair<QString, QString > > findAlreadyConnectedItems(
            QString const& firstInstanceName, 
            QString const& secondInstanceName,
            QSharedPointer<AL_IPXACTModels::Design> design
        ) const override;
    };

    //-----------------------------------------------------------------------------

}; // end of 'namespace AL_UI'

