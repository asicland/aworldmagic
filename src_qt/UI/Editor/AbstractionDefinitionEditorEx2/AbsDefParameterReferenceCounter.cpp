#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: AbsDefParameterReferenceCounter.cpp
//-----------------------------------------------------------------------------
// Project: AWorldMagic (AbstractionDefinitionEditorEx2)
// Description:
// Calculates references to abstraction definition parameters (compile-only Ex2).
//-----------------------------------------------------------------------------

#include "AbsDefParameterReferenceCounter.h"

namespace AL_UI_ABSDEF_EDITOR
{

//-----
// Function: AbsDefParameterReferenceCounter::AbsDefParameterReferenceCounter()
// Date: 04.09.2026
// AWM ParameterReferenceCounter port; uses MASTER/SLAVE (no Document::Revision).
//-----
AbsDefParameterReferenceCounter::AbsDefParameterReferenceCounter(
    QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
    QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef):
AL_UI::ParameterReferenceCounter(parameterFinder),
absDef_(absDef)
{
}

//-----
// Function: AbsDefParameterReferenceCounter::setAbstractionDefinition()
// Date: 04.09.2026
//-----
void AbsDefParameterReferenceCounter::setAbstractionDefinition(
    QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef)
{
    absDef_ = absDef;
}

//-----
// Function: AbsDefParameterReferenceCounter::countReferencesInWirePorts()
// Date: 04.09.2026
//-----
int AbsDefParameterReferenceCounter::countReferencesInWirePorts(QString const& parameterID)
{
    int references = 0;

    if (!absDef_ || !absDef_->getLogicalPorts())
    {
        return 0;
    }

    for (auto const& port : *absDef_->getLogicalPorts())
    {
        if (port && port->hasWire() && port->getWire())
        {
            references += countReferencesInWirePort(parameterID, port->getWire());
        }
    }

    return references;
}

//-----
// Function: AbsDefParameterReferenceCounter::countReferencesInTransactionalPorts()
// Date: 04.09.2026
//-----
int AbsDefParameterReferenceCounter::countReferencesInTransactionalPorts(QString const& parameterID)
{
    int references = 0;

    if (!absDef_ || !absDef_->getLogicalPorts())
    {
        return 0;
    }

    for (auto const& port : *absDef_->getLogicalPorts())
    {
        if (port && port->hasTransactional() && port->getTransactional())
        {
            references += countReferencesInTransactionalPort(parameterID, port->getTransactional());
        }
    }

    return references;
}

//-----
// Function: AbsDefParameterReferenceCounter::countReferencesInWirePort()
// Date: 04.09.2026
//-----
int AbsDefParameterReferenceCounter::countReferencesInWirePort(QString const& parameterID,
    QSharedPointer<AL_IPXACTModels::WireAbstraction> wireAbstraction)
{
    int references = 0;

    if (!wireAbstraction)
    {
        return 0;
    }

    references += countReferencesInExpression(parameterID, wireAbstraction->getDefaultValue());

    if (wireAbstraction->hasMasterPort())
    {
        references += countReferencesInExpression(parameterID,
            wireAbstraction->getWidth(General::MASTER, QString()));
    }

    if (wireAbstraction->hasSlavePort())
    {
        references += countReferencesInExpression(parameterID,
            wireAbstraction->getWidth(General::SLAVE, QString()));
    }

    if (wireAbstraction->getSystemPorts() && wireAbstraction->getSystemPorts()->isEmpty() == false)
    {
        for (auto const& systemPort : *wireAbstraction->getSystemPorts())
        {
            if (systemPort)
            {
                references += countReferencesInExpression(parameterID, systemPort->getWidth());
            }
        }
    }

    return references;
}

//-----
// Function: AbsDefParameterReferenceCounter::countReferencesInTransactionalPort()
// Date: 04.09.2026
//-----
int AbsDefParameterReferenceCounter::countReferencesInTransactionalPort(QString const& parameterID,
    QSharedPointer<AL_IPXACTModels::TransactionalAbstraction> transactional)
{
    int references = 0;

    if (!transactional)
    {
        return 0;
    }

    if (transactional->hasMasterPort())
    {
        references += countReferencesInExpression(parameterID,
            transactional->getWidth(General::MASTER, QString()));
    }

    if (transactional->hasSlavePort())
    {
        references += countReferencesInExpression(parameterID,
            transactional->getWidth(General::SLAVE, QString()));
    }

    if (transactional->getSystemPorts() && transactional->getSystemPorts()->isEmpty() == false)
    {
        for (auto const& systemPort : *transactional->getSystemPorts())
        {
            if (systemPort)
            {
                references += countReferencesInExpression(parameterID, systemPort->getBusWidth());
            }
        }
    }

    return references;
}

//-----
// Function: AbsDefParameterReferenceCounter::recalculateReferencesToParameters()
// Date: 04.09.2026
// Uses QVector<QString> to match AWM ParameterReferenceCounter override.
//-----
void AbsDefParameterReferenceCounter::recalculateReferencesToParameters(
    QVector<QString> const& parameterList,
    AL_KactusAPI::AbstractParameterInterface* parameterInterface)
{
    if (!parameterInterface || !absDef_)
    {
        return;
    }

    for (auto const& parameterName : parameterList)
    {
        int referenceCount = 0;
        QString parameterID = QString::fromStdString(parameterInterface->getID(parameterName.toStdString()));
        if (!parameterID.isEmpty())
        {
            referenceCount += countReferencesInWirePorts(parameterID);
            referenceCount += countReferencesInTransactionalPorts(parameterID);
            referenceCount += countReferencesInParameters(parameterID, absDef_->getParameters());

            parameterInterface->setUsageCount(parameterName.toStdString(), referenceCount);
        }
    }
}

} // namespace AL_UI_ABSDEF_EDITOR
