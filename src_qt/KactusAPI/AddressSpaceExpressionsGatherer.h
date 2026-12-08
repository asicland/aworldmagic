//-----------------------------------------------------------------------------
// File: AddressSpaceExpressionsGatherer.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 29.04.2015
//
// Description:
// Gathers expressions from an address space and its memory maps.
//-----------------------------------------------------------------------------

#pragma once









namespace AL_KactusAPI
{

    //-----------------------------------------------------------------------------
    //! Gathers expressions from an address space and its memory maps.
    //-----------------------------------------------------------------------------
    //class KACTUS2_API AddressSpaceExpressionGatherer
    class AL_KactusAPI_EXPORT AddressSpaceExpressionGatherer
    {

    public:

        /*!
         *  The constructor.
         */
        AddressSpaceExpressionGatherer();

        /*!
         *  The destructor.
         */
        virtual ~AddressSpaceExpressionGatherer();

        /*!
         *  Get the expressions from a given address space.
         *
         *      @param [in] addressSpace    The given address space.
         *
         *      @return A list containing all the expressions used in an address space.
         */
        QStringList getExpressions(QSharedPointer<AL_IPXACTModels::AddressSpace> addressSpace) const;

    private:
	
        /*!
         *  Get the expressions from segments.
         *
         *      @param [in] segmentList     A list of the selected segments.
         *
         *      @return A list of expressions contained within the segments.
         */
        QStringList getExpressionsFromSegments(QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Segment> > > segmentList) const;

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

	    //! No copying.
        AddressSpaceExpressionGatherer(const AddressSpaceExpressionGatherer& other);

	    //! No assignment.
        AddressSpaceExpressionGatherer& operator=(const AddressSpaceExpressionGatherer& other);
    };

} // end of 'namespace AL_KactusAPI'
