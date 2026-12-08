#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: RemapStateValidator.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Mikko Teuho
// Date: 27.11.2015
//
// Description:
// Validator for the ipxact:remapState.
//-----------------------------------------------------------------------------

#include "RemapStateValidator.h"









namespace AL_KactusAPI
{
namespace Validator
{

//-----------------------------------------------------------------------------
// Function: RemapStateValidator::RemapStateValidator()
//-----------------------------------------------------------------------------
RemapStateValidator::RemapStateValidator(QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
    QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Port> > > ports):
expressionParser_(expressionParser),
availablePorts_(ports)
{

}

//-----------------------------------------------------------------------------
// Function: RemapStateValidator::componentChange()
//-----------------------------------------------------------------------------
void RemapStateValidator::componentChange(QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Port> > > newPorts)
{
    availablePorts_ = newPorts;
}

//-----------------------------------------------------------------------------
// Function: RemapStateValidator::validate()
//-----------------------------------------------------------------------------
bool RemapStateValidator::validate(QSharedPointer<AL_IPXACTModels::RemapState> remapState) const
{
    return hasValidName(remapState) && hasValidRemapPorts(remapState);
}

//-----------------------------------------------------------------------------
// Function: RemapStateValidator::hasValidName()
//-----------------------------------------------------------------------------
bool RemapStateValidator::hasValidName(QSharedPointer<AL_IPXACTModels::RemapState> remapState) const
{
    QRegularExpression whiteSpaceExpression;
    whiteSpaceExpression.setPattern(QStringLiteral("^\\s*$"));
    QRegularExpressionMatch whiteSpaceMatch = whiteSpaceExpression.match(remapState->name());

    if (remapState->name().isEmpty() || whiteSpaceMatch.hasMatch())
    {
        return false;
    }

    return true;
}

//-----------------------------------------------------------------------------
// Function: RemapStateValidator::hasValidRemapPorts()
//-----------------------------------------------------------------------------
bool RemapStateValidator::hasValidRemapPorts(QSharedPointer<AL_IPXACTModels::RemapState> remapState) const
{
    for (QSharedPointer<AL_IPXACTModels::RemapPort> remapPort : *remapState->getRemapPorts())
    {
        if (!remapPortHasValidPortReference(remapPort) ||
            !remapPortHasValidValue(remapPort))
        {
            return false;
        }
    }

    return true;
}

//-----------------------------------------------------------------------------
// Function: RemapStateValidator::hasValidPortReference()
//-----------------------------------------------------------------------------
bool RemapStateValidator::remapPortHasValidPortReference(QSharedPointer<AL_IPXACTModels::RemapPort> remapPort) const
{
    for (QSharedPointer<AL_IPXACTModels::Port> port : *availablePorts_)
    {
        if (remapPort->getPortNameRef() == port->name())
        {
            return remapPortHasValidIndex(remapPort, port);
        }
    }

    return false;
}

//-----------------------------------------------------------------------------
// Function: RemapStateValidator::remapPortHasValidIndex()
//-----------------------------------------------------------------------------
bool RemapStateValidator::remapPortHasValidIndex(QSharedPointer<AL_IPXACTModels::RemapPort> remapPort,
    QSharedPointer<AL_IPXACTModels::Port> referencedPort) const
{
    if (!remapPort->getPortIndex().isEmpty())
    {
        bool leftOk = true;
        int leftBound = expressionParser_->parseExpression(referencedPort->getLeftBound()).toInt(&leftOk);

        bool rightOk = true;
        int rightBound = expressionParser_->parseExpression(referencedPort->getRightBound()).toInt(&rightOk);

        int maxBound = qMax(leftBound, rightBound);

        bool indexOk = true;
        int remapIndex = expressionParser_->parseExpression(remapPort->getPortIndex()).toInt(&indexOk);

        return leftOk && rightOk && indexOk && remapIndex >= 0 && remapIndex <= maxBound;
    }

    return true;
}

//-----------------------------------------------------------------------------
// Function: RemapStateValidator::remapPortHasValidValue()
//-----------------------------------------------------------------------------
bool RemapStateValidator::remapPortHasValidValue(QSharedPointer<AL_IPXACTModels::RemapPort> remapPort) const
{
    bool valueValid = false;
    bool valueIsOk = true;
    expressionParser_->parseExpression(remapPort->getValue(), &valueValid).toULongLong(&valueIsOk);

    return valueValid && valueIsOk;
}

//-----------------------------------------------------------------------------
// Function: RemapStateValidator::findErrorsIn()
//-----------------------------------------------------------------------------
void RemapStateValidator::findErrorsIn(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::RemapState> remapState,
    QString const& context) const
{
    QString const& remapStateContext = QStringLiteral("remap state ") + remapState->name();

    findErrorsInName(errors, remapState, context);
    findErrorsInRemapPorts(errors, remapState, remapStateContext);
}

//-----------------------------------------------------------------------------
// Function: RemapStateValidator::findErrorsInName()
//-----------------------------------------------------------------------------
void RemapStateValidator::findErrorsInName(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::RemapState> remapState,
    QString const& context) const
{
    if (!hasValidName(remapState))
    {
        errors.append(QObject::tr("Invalid name specified for remap state %1 within %2")
            .arg(remapState->name()).arg(context));
    }
}

//-----------------------------------------------------------------------------
// Function: RemapStateValidator::findErrorsInRemapPorts()
//-----------------------------------------------------------------------------
void RemapStateValidator::findErrorsInRemapPorts(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::RemapState> remapState,
    QString const& context) const
{
    for (QSharedPointer<AL_IPXACTModels::RemapPort> remapPort : *remapState->getRemapPorts())
    {
        findErrorsInRemapPortPortReference(errors, remapPort, context);

        if (!remapPortHasValidValue(remapPort))
        {
            errors.append(QObject::tr("Invalid value set for remap port %1 within %2")
                .arg(remapPort->getPortNameRef()).arg(context));
        }
    }
}

//-----------------------------------------------------------------------------
// Function: RemapStateValidator::findErrorsInPortReference()
//-----------------------------------------------------------------------------
void RemapStateValidator::findErrorsInRemapPortPortReference(QVector<QString>& errors,
    QSharedPointer<AL_IPXACTModels::RemapPort> remapPort, QString const& context) const
{
    for (QSharedPointer<AL_IPXACTModels::Port> port : *availablePorts_)
    {
        if (remapPort->getPortNameRef() == port->name())
        {
            if (!remapPortHasValidIndex(remapPort, port))
            {
                errors.append(QObject::tr("Invalid port index set for remap port %1 within %2")
                    .arg(remapPort->getPortNameRef()).arg(context));
            }

            return;
        }
    }

    errors.append(QObject::tr("Invalid port %1 set for %2").arg(remapPort->getPortNameRef()).arg(context));
}


} // namespace Validator
} // namespace AL_KactusAPI
