//-----------------------------------------------------------------------------
// File: AddressBlockExpressionGatherer.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 29.04.2015
//
// Description:
// Gathers expressions from an address block and its registers.
//-----------------------------------------------------------------------------

#pragma once







namespace AL_KactusAPI
{

    //-----------------------------------------------------------------------------
    //! Gathers expressions from an address block and its registers.
    //-----------------------------------------------------------------------------
    //class KACTUS2_API AddressBlockExpressionGatherer
    class AL_KactusAPI_EXPORT AddressBlockExpressionGatherer
    {

    public:

        /*!
         *  The constructor.
         */
        AddressBlockExpressionGatherer();

        /*!
         *  The destructor.
         */
        virtual ~AddressBlockExpressionGatherer();

        /*!
         *  Get the expressions from the given address block.
         *
         *      @param [in] currentAddressBlock     The given address block.
         *
         *      @return A list of all the expressions used in address block.
         */
        QStringList getExpressions(QSharedPointer<AL_IPXACTModels::AddressBlock> currentAddressBlock) const;

    private:
	
	    //! No copying.
        AddressBlockExpressionGatherer(const AddressBlockExpressionGatherer& other);

	    //! No assignment.
        AddressBlockExpressionGatherer& operator=(const AddressBlockExpressionGatherer& other);

    };

} // end of 'namespace AL_KactusAPI'

