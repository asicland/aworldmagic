#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: NMTokenValidator.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Mikko Teuho
// Date: 03.12.2014
//
// Description:
// Validator for IP-Xact's NMtoken-type
//-----------------------------------------------------------------------------

#include "NMTokenValidator.h"

namespace AL_KactusAPI
{
namespace Validator
{

//-----------------------------------------------------------------------------
// Function: NMTokenValidator::NMTokenValidator()
//-----------------------------------------------------------------------------
NMTokenValidator::NMTokenValidator(QObject* parent):
QRegularExpressionValidator(parent)
{
    QRegularExpression exp(QStringLiteral("([a-zA-Z0-9:_.-]*$)|(^$)"));
    setRegularExpression(exp);
}


} // namespace Validator
} // namespace AL_KactusAPI
