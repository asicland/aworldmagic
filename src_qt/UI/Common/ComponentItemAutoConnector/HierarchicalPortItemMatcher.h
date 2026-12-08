//-----------------------------------------------------------------------------
// File: HierarchicalPortItemMatcher.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 01.03.2019
//
// Description:
// Automatically defines possible matches between an active port and a hierarchical one.
//-----------------------------------------------------------------------------

#pragma once


#include <UI/Common/ComponentItemAutoConnector/PortItemMatcher.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! Automatically defines possible matches between two ports.
    //-----------------------------------------------------------------------------
    class HierarchicalPortItemMatcher : public PortItemMatcher
    {
    public:

        /*!
         *  The constructor.
         */
        HierarchicalPortItemMatcher() = default;

        /*!
         *  Destructor.
         */
        virtual ~HierarchicalPortItemMatcher() = default;

        // No copying. No assignments.
        HierarchicalPortItemMatcher(HierarchicalPortItemMatcher const& rhs) = delete;
        HierarchicalPortItemMatcher& operator=(HierarchicalPortItemMatcher const& rhs) = delete;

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
    };

    //-----------------------------------------------------------------------------

}; // end of 'namespace AL_UI'

