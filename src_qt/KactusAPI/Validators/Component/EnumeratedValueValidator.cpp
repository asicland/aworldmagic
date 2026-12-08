#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: EnumeratedValueValidator.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Mikko Teuho
// Date: 17.11.2015
//
// Description:
// Validator for ipxact:EnumeratedValue.
//-----------------------------------------------------------------------------

#include "EnumeratedValueValidator.h"







namespace AL_KactusAPI
{
namespace Validator
{

//-----------------------------------------------------------------------------
// Function: EnumeratedValueValidator::EnumeratedValueValidator()
//-----------------------------------------------------------------------------
EnumeratedValueValidator::EnumeratedValueValidator(QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser):
expressionParser_(expressionParser)
{

}

//-----------------------------------------------------------------------------
// Function: EnumeratedValueValidator::validate()
//-----------------------------------------------------------------------------
bool EnumeratedValueValidator::validate(QSharedPointer<AL_IPXACTModels::EnumeratedValue> enumeratedValue) const
{
    return hasValidName(enumeratedValue) && hasValidValue(enumeratedValue);
}

//-----------------------------------------------------------------------------
// Function: EnumeratedValueValidator::hasValidName()
//-----------------------------------------------------------------------------
bool EnumeratedValueValidator::hasValidName(QSharedPointer<AL_IPXACTModels::EnumeratedValue> enumeratedValue) const
{
    QRegularExpression whiteSpaceExpression;
    whiteSpaceExpression.setPattern(QStringLiteral("^\\s*$"));
    QRegularExpressionMatch whiteSpaceMatch = whiteSpaceExpression.match(enumeratedValue->name());

    if (enumeratedValue->name().isEmpty() || whiteSpaceMatch.hasMatch())
    {
        return false;
    }

    return true;
}

//-----------------------------------------------------------------------------
// Function: EnumeratedValueValidator::hasValidValue()
//-----------------------------------------------------------------------------
bool EnumeratedValueValidator::hasValidValue(QSharedPointer<AL_IPXACTModels::EnumeratedValue> enumeratedValue) const
{
    QString value = enumeratedValue->getValue();
    QString solvedValue = expressionParser_->parseExpression(value);

    QRegularExpression bitExpression(QStringLiteral("^([0-9]+|[1-9]+[0-9]*'([bB][01_]+|[hH][0-9a-fA-F_]+))$"));
    return !value.isEmpty() || bitExpression.match(value).hasMatch() || bitExpression.match(solvedValue).hasMatch();
}

//-----------------------------------------------------------------------------
// Function: EnumeratedValueValidator::findErrorsIn()
//-----------------------------------------------------------------------------
void EnumeratedValueValidator::findErrorsIn(QVector<QString>& errors,
    QSharedPointer<AL_IPXACTModels::EnumeratedValue> enumeratedValue, QString const& context) const
{
    findErrorsInName(errors, enumeratedValue, context);
    findErrorsInValue(errors, enumeratedValue, context);
}

//-----------------------------------------------------------------------------
// Function: EnumeratedValueValidator::findErrorsInName()
//-----------------------------------------------------------------------------
void EnumeratedValueValidator::findErrorsInName(QVector<QString>& errors,
    QSharedPointer<AL_IPXACTModels::EnumeratedValue> enumeratedValue, QString const& context) const
{
    if (!hasValidName(enumeratedValue))
    {
        errors.append(QObject::tr("Invalid name specified for %1 within %2").arg(enumeratedValue->name(), context));
    }
}

//-----------------------------------------------------------------------------
// Function: EnumeratedValueValidator::findErrorsInValue()
//-----------------------------------------------------------------------------
void EnumeratedValueValidator::findErrorsInValue(QVector<QString>& errors,
    QSharedPointer<AL_IPXACTModels::EnumeratedValue> enumeratedValue, QString const& context) const
{
    if (!hasValidValue(enumeratedValue))
    {
        errors.append(QObject::tr("Invalid value %1 set for enumerated value %2 within %3").
            arg(enumeratedValue->getValue()).arg(enumeratedValue->name()).arg(context));
    }
}


} // namespace Validator
} // namespace AL_KactusAPI
