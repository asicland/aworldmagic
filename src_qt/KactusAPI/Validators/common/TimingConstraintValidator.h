//-----------------------------------------------------------------------------
// TimingConstraint: TimingConstraintValidator.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Janne Virtanen
// Date: 09.12.2015
//
// Description:
// Validator for ipxact:TimingConstraint.
//-----------------------------------------------------------------------------

#pragma once

#include <IPXACTModels/BuildOptionsH.h>


namespace AL_KactusAPI
{
namespace Validator
{


//-----------------------------------------------------------------------------
//! Validator for ipxact:TimingConstraint.
//-----------------------------------------------------------------------------
//class IPXACTMODELS_EXPORT TimingConstraintValidator
class AL_KactusAPI_EXPORT TimingConstraintValidator
{
public:

	/*!
	 *  The constructor.
	 *
	 */
    TimingConstraintValidator() = default;

	//! The destructor.
	~TimingConstraintValidator() = default;

    /*!
     *  Validates the given TimingConstraint.
     *
	 *      @param [in] TimingConstraint    The TimingConstraint to validate.
	 *      @param [in] ports               Collection ports where the constraint belongs to.
     *
     *      @return True, if the TimingConstraint is valid IP-XACT, otherwise false.
     */
    bool validate(QSharedPointer<AL_IPXACTModels::TimingConstraint> timingConstraint,
		QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortAbstraction> > > ports) const;

    /*!
     *  Finds possible errors in a TimingConstraint and creates a list of them.
     *
     *      @param [in] errors              List of found errors.
     *      @param [in] TimingConstraint    The TimingConstraint whose errors to find.
	 *      @param [in] context             Context to help locate the errors.
	 *      @param [in] ports               Collection ports where the constraint belongs to.
     */
    void findErrorsIn(QVector<QString>& errors,
        QSharedPointer<AL_IPXACTModels::TimingConstraint> timingConstraint,
		QString const& context, QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortAbstraction> > > ports) const;

private:

	/*!
	 *  Returns true, if value of parameter timingConstraint is valid.
	 *
	 *      @param [in] timingConstraint	The inspected timing constraint.
	 *
	 *      @return See above.
	 */
	bool hasValidValue(QSharedPointer<AL_IPXACTModels::TimingConstraint> timingConstraint) const;

	/*!
	 *  Returns true, if edge of parameter timingConstraint is valid.
	 *
	 *      @param [in] timingConstraint	The inspected timing constraint.
	 *
	 *      @return See above.
	 */
	bool hasValidEdge(QSharedPointer<AL_IPXACTModels::TimingConstraint> timingConstraint) const;

	// Disable copying.
	TimingConstraintValidator(TimingConstraintValidator const& rhs);
	TimingConstraintValidator& operator=(TimingConstraintValidator const& rhs);
};


} // namespace Validator
} // namespace AL_KactusAPI

