//-----------------------------------------------------------------------------
// File: ResetType.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Mikko Teuho
// Date: 02.01.2019
//
// Description:
// Describes the ipxact:resetType element.
//-----------------------------------------------------------------------------

#pragma once




namespace AL_IPXACTModels
{

//-----------------------------------------------------------------------------
//! Describes the ipxact:resetType element.
//-----------------------------------------------------------------------------
//class IPXACTMODELS_EXPORT ResetType: public NameGroup, public Extendable
class AL_IPXACTModels_EXPORT ResetType: public NameGroup, public Extendable
{

public:

	/*!
	 *  The constructor.
	 */
    ResetType() = default;

    /*!
     *  The destructor.
     */
    virtual ~ResetType() = default;

	/*!
     *  Copy constructor.
     */
    ResetType(const ResetType& other) = default;

	/*!
     *  Assignment operator.
     */
    ResetType& operator=(const ResetType& other) = default;
};

} // namespace AL_IPXACTModels

