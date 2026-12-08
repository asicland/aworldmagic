//-----------------------------------------------------------------------------
// File: MemoryRemapExpressionsGatherer.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 29.04.2015
//
// Description:
// Gathers expressions from a memory remap and its address blocks.
//-----------------------------------------------------------------------------

#pragma once






class MemoryMapBase;

namespace AL_KactusAPI
{

    //-----------------------------------------------------------------------------
    //! Gathers expressions from a memory remap and its address blocks.
    //-----------------------------------------------------------------------------
    //class KACTUS2_API MemoryRemapExpressionGatherer
    class AL_KactusAPI_EXPORT MemoryRemapExpressionGatherer
    {

    public:

        /*!
         *  The constructor.
         */
        MemoryRemapExpressionGatherer();

        /*!
         *  The destructor.
         */
        virtual ~MemoryRemapExpressionGatherer();

        /*!
         *  Get the expressions from a given memory remap.
         *
         *      @param [in] memoryRemap     The given memory remap.
         *
         *      @return A list containing all the expressions used in a memory remap
         */
        QStringList getExpressions(QSharedPointer<AL_IPXACTModels::MemoryMapBase> memoryRemap) const;

    private:
	
	    //! No copying.
        MemoryRemapExpressionGatherer(const MemoryRemapExpressionGatherer& other);

	    //! No assignment.
        MemoryRemapExpressionGatherer& operator=(const MemoryRemapExpressionGatherer& other);
    };

} // end of 'namespace AL_KactusAPI'

