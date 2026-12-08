//-----------------------------------------------------------------------------
// File: ChoiceValidator.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Mikko Teuho
// Date: 07.12.2015
//
// Description:
// Validator for the ipxact:choice.
//-----------------------------------------------------------------------------

#pragma once








namespace AL_KactusAPI
{
namespace Validator
{
    
    //-----------------------------------------------------------------------------
    //! Validator for the ipxact:choice.
    //-----------------------------------------------------------------------------
    //class IPXACTMODELS_EXPORT ChoiceValidator
    class AL_KactusAPI_EXPORT ChoiceValidator
{
public:

    /*!
     *  The constructor.
     *
     *      @param [in] expressionParser    The parser to use for solving expressions.
     */
    ChoiceValidator(QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser);

	//! The destructor.
	~ChoiceValidator() = default;

    // Disable copying.
    ChoiceValidator(ChoiceValidator const& rhs) = delete;
    ChoiceValidator& operator=(ChoiceValidator const& rhs) = delete;

    /*!
     *  Validates the given choice.
     *
     *      @param [in] choice  The selected choice.
     *
     *      @return True, if the choice is valid IP-XACT, otherwise false.
     */
    bool validate(QSharedPointer<AL_IPXACTModels::Choice> choice) const;

    /*!
     *  Check if the name is valid.
     *
     *      @param [in] choice  The selected choice.
     *
     *      @return True, if the name is valid, otherwise false.
     */
    bool hasValidName(QSharedPointer<AL_IPXACTModels::Choice> choice) const;

    /*!
     *  Check if the enumerations are valid.
     *
     *      @param [in] choice  The selected choice.
     *
     *      @return True, if the enumerations are valid, otherwise false.
     */
    bool hasValidEnumerations(QSharedPointer<AL_IPXACTModels::Choice> choice) const;

    /*!
     *  Locate errors within a choice.
     *
     *      @param [in] errors      List of found errors.
     *      @param [in] choice      The selected choice.
     *      @param [in] context     Context to help locate the error.
     */
    void findErrorsIn(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::Choice> choice, QString const& context) const;

private:

    /*!
     *  Find errors within name.
     *
     *      @param [in] errors      List of found errors.
     *      @param [in] choice      The selected choice.
     *      @param [in] context     Context to help locate the error.
     */
    void findErrorsInName(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::Choice> choice, QString const& context) const;

    /*!
     *  Find errors within enumerations.
     *
     *      @param [in] errors      List of found errors.
     *      @param [in] choice      The selected choice.
     *      @param [in] context     Context to help locate the error.
     */
    void findErrorsInEnumerations(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::Choice> choice, QString const& context)
        const;

    //-----------------------------------------------------------------------------
    // Data.
    //-----------------------------------------------------------------------------

    //! The expression parser to use.
    QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser_;
};


} // namespace Validator
} // namespace AL_KactusAPI

