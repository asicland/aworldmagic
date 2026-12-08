//-----------------------------------------------------------------------------
// File: namevalidator.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Antti Kamppi
// Date: 14.02.2011
//
// Description:
// Validator class for IP-Xact's Name-type.
// This validator can be used to validate user inputs where the input type 
// is specified to be Name-type. For example this validator does not accept
// embedded whitespaces in input.
//-----------------------------------------------------------------------------

#pragma once

#include <IPXACTModels/BuildOptionsH.h>


namespace AL_KactusAPI
{
namespace Validator
{

//-----------------------------------------------------------------------------
//! NameValidator class.
//-----------------------------------------------------------------------------
//class IPXACTMODELS_EXPORT NameValidator : public QRegularExpressionValidator
class AL_KactusAPI_EXPORT NameValidator : public QRegularExpressionValidator
{
	Q_OBJECT

public:

    /*!
     *  Constructor for the name validator.
     *
     *      @param [in] parent   Owner of this validator.
     */
    explicit NameValidator(QObject* parent = 0);

    //! No copying
    NameValidator(const NameValidator& other) = delete;

    //! No assignment
    NameValidator& operator=(const NameValidator& other) = delete;

	/*!
	 *  Destructor for the name validator.
	 */
	virtual ~NameValidator() = default;

};


} // namespace Validator
} // namespace AL_KactusAPI

