//-----------------------------------------------------------------------------
// File: BooleanValue.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Esko Pekkarinen
// Date: 05.08.2015
//
// Description:
// Kactus2 vendor extension for a boolean value, that can contain an unspecified value.
//-----------------------------------------------------------------------------

#pragma once

#include <IPXACTModels/BuildOptionsH.h>


namespace AL_IPXACTModels
{

//class IPXACTMODELS_EXPORT BooleanValue
class AL_IPXACTModels_EXPORT BooleanValue
{
public:

	//! The constructor.
	BooleanValue();

    //! Copy constructor.
    BooleanValue(BooleanValue const& other);

	//! The destructor.
	~BooleanValue();

    //! Assignment operator.
    BooleanValue& operator=(BooleanValue const& other);

    /*!
     *  Set a boolean value.
     *
     *      @param [in] value   The new boolean value.
     */
    void setValue(bool value);

    /*!
     *  Get the contained value as a boolean value.
     *
     *      @return True for a BOOL_TRUE, otherwise false. 
     */
    bool toBool() const;

    /*!
     *  Gets the value as a string.
     *
     *      @return String of the given value.
     */
    QString toString() const;

    /*!
     *  Set the value to unspecified.
     */
    void setUnspecified();

private:

    // Possible boolean values including unspecified.
    enum Boolean {
        BOOL_TRUE,
        BOOL_FALSE,
        BOOL_UNSPECIFIED
    };

    //! The containing value.
    Boolean value_;
};

} // namespace AL_IPXACTModels

