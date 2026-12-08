//-----------------------------------------------------------------------------
// File: RegisterValidator.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Mikko Teuho
// Date: 19.11.2015
//
// Description:
// Validator for ipxact:Register.
//-----------------------------------------------------------------------------

#pragma once

#include <IPXACTModels/BuildOptionsH.h>











namespace AL_KactusAPI
{
namespace Validator
{
    class FieldValidator;
    class RegisterBaseValidator;

    //-----------------------------------------------------------------------------
    //! Validator for ipxact:Register.
    //-----------------------------------------------------------------------------
    //class IPXACTMODELS_EXPORT RegisterValidator : public RegisterBaseValidator
    class AL_KactusAPI_EXPORT RegisterValidator : public RegisterBaseValidator
{
public:

	/*!
	 *  The constructor.
	 *
	 *      @param [in] expressionParser    The parser to use for solving expressions.
     *      @param [in] fieldValidator      Validator used for fields.
     *      @param [in] parameterValidator  Validator used for parameters.
	 */
    RegisterValidator(QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
        QSharedPointer<FieldValidator> fieldValidator,
        QSharedPointer<ParameterValidator> parameterValidator);

	//! The destructor.
    virtual ~RegisterValidator() = default;
    
    /*!
     *  Change the containing component.
     *
     *      @param [in] newComponent    The selected component.
     */
    void componentChange(QSharedPointer<AL_IPXACTModels::Component> newComponent);

    /*!
     *  Get the field validator.
     *
     *      @return The field validator.
     */
    QSharedPointer<FieldValidator> getFieldValidator() const;

    /*!
     *  Validates the given register.
     *
     *      @param [in] selectedRegister    The register to validate.
     *
     *      @return True, if the register is valid IP-XACT, otherwise false.
     */
    bool validate(QSharedPointer<AL_IPXACTModels::Register> selectedRegister) const;

    /*!
     *  Check if the register contains a valid size.
     *
     *      @param [in] selectedRegister    The selected register.
     *
     *      @return True, if the size is valid, otherwise false.
     */
    bool hasValidSize(QSharedPointer<AL_IPXACTModels::Register> selectedRegister) const;

    /*!
     *  Check if the register contains valid fields.
     *
     *      @param [in] selectedRegister    The selected register definition.
     *      @param [in] registerSize        Size of the containing register.
     *
     *      @return True, if the fields are valid, otherwise false.
     */
    bool hasValidFields(QSharedPointer<AL_IPXACTModels::RegisterDefinition> selectedRegister, QString const& registerSize) const;

    /*!
     *  Check if the register contains valid alternate registers.
     *
     *      @param [in] selectedRegister    The selected register.
     *
     *      @return True, if the alternate registers are valid, otherwise false.
     */
    bool hasValidAlternateRegisters(QSharedPointer<AL_IPXACTModels::Register> selectedRegister) const;

    /*!
     *  Check if the alternate register contains valid alternate groups.
     *
     *      @param [in] selectedRegister    The selected alternate register.
     *
     *      @return True, if the alternate groups are valid, otherwise false.
     */
    bool hasValidAlternateGroups(QSharedPointer<AL_IPXACTModels::AlternateRegister> selectedRegister) const;


    /*!
     *  Locate errors within a register.
     *
     *      @param [in] errors              List of found errors.
     *      @param [in] selectedRegister    The selected register.
     *      @param [in] context             Context to help locate the error.
     */
    void findErrorsIn(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::Register> selectedRegister, QString const& context)
        const;

private:

	// Disable copying.
	RegisterValidator(RegisterValidator const& rhs);
	RegisterValidator& operator=(RegisterValidator const& rhs);

    /*!
     *  Check if the field contains a valid access value.
     *
     *      @param [in] selectedRegister    The selected register definition.
     *      @param [in] field               The selected field
     *
     *      @return True, if the access value is valid, otherwise false.
     */
    bool fieldHasValidAccess(QSharedPointer<AL_IPXACTModels::RegisterDefinition> selectedRegsiter, QSharedPointer<AL_IPXACTModels::Field> field)
        const;

    /*!
     *  Check if the fields contain similar definition groups.
     *
     *      @param [in] field           The selected field.
     *      @param [in] comparedField   The field being compared to
     *
     *      @return True, if the fields are similar, otherwise false.
     */
    bool fieldsHaveSimilarDefinitionGroups(QSharedPointer<AL_IPXACTModels::Field> field, QSharedPointer<AL_IPXACTModels::Field> comparedField) const;

    /*!
     *  Find errors within size.
     *
     *      @param [in] errors              List of found errors.
     *      @param [in] selectedRegister    The selected register.
     *      @param [in] context             Context to help locate the error.
     */
    void findErrorsInSize(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::Register> selectedRegister,
        QString const& context) const;

    /*!
     *  Find errors within fields.
     *
     *      @param [in] errors              List of found errors.
     *      @param [in] selectedRegister    The selected register.
     *      @param [in] context             Context to help locate the error.
     */
    void findErrorsInFields(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::RegisterDefinition> selectedRegister,
        QString const& registerSize, QString const& context) const;

    /*!
     *  Find errors within alternate registers.
     *
     *      @param [in] errors              List of found errors.
     *      @param [in] selectedRegister    The selected register.
     */
    void findErrorsInAlternateRegisters(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::Register> selectedRegister) const;

    /*!
     *  Find errors within alternate groups.
     *
     *      @param [in] errors              List of found errors.
     *      @param [in] selectedRegister    The selected alternate register.
     *      @param [in] context             Context to help locate the error.
     */
    void findErrorsInAlternateGroups(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::AlternateRegister> selectedRegister,
        QString const& context) const;

    //-----------------------------------------------------------------------------
    // Data.
    //-----------------------------------------------------------------------------

    //! The validator used for fields.
    QSharedPointer<FieldValidator> fieldValidator_;

};


} // namespace Validator
} // namespace AL_KactusAPI

