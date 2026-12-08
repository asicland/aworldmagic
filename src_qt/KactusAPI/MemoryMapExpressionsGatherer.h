//-----------------------------------------------------------------------------
// File: MemoryMapExpressionsGatherer.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 29.04.2015
//
// Description:
// Gathers expressions from a memory map and its memory remaps.
//-----------------------------------------------------------------------------

#pragma once




class MemoryMap;

namespace AL_KactusAPI
{

    //-----------------------------------------------------------------------------
    //! Gathers expressions from a memory map and its memory remaps.
    //-----------------------------------------------------------------------------
    class MemoryMapExpressionGatherer
    {

    public:

        /*!
         *  The constructor.
         */
        MemoryMapExpressionGatherer();

        /*!
         *  The destructor.
         */
        virtual ~MemoryMapExpressionGatherer();

        /*!
         *  Get the expressions from a given memory map.
         *
         *      @param [in] memoryMap   The given memory map.
         *
         *      @return A list containing all the expressions used in a memory map.
         */
        QStringList getExpressions(QSharedPointer<AL_IPXACTModels::MemoryMap> memoryMap) const;

    private:
	
	    //! No copying.
        MemoryMapExpressionGatherer(const MemoryMapExpressionGatherer& other);

	    //! No assignment.
        MemoryMapExpressionGatherer& operator=(const MemoryMapExpressionGatherer& other);
    };

} // end of 'namespace AL_KactusAPI'

