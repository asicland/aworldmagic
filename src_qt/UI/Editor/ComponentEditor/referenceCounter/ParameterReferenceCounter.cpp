#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ParameterReferenceCounter.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 14.01.2015
//
// Description:
// Calculates the amount of references made to parameters and gives this data to the parameters.
//-----------------------------------------------------------------------------

#include "ParameterReferenceCounter.h"






namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ParameterReferenceCounter::ParameterReferenceCounter()
    //-----------------------------------------------------------------------------
    ParameterReferenceCounter::ParameterReferenceCounter(QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder):
    parameterFinder_(parameterFinder)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ParameterReferenceCounter::increaseReferenceCount()
    //-----------------------------------------------------------------------------
    void ParameterReferenceCounter::increaseReferenceCount(QString const& id)
    {
        QSharedPointer<AL_IPXACTModels::Parameter> targetParameter = parameterFinder_->getParameterWithID(id);

        if (targetParameter)
        {
            targetParameter->increaseUsageCount();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ParameterReferenceCounter::decreaseReferenceCount()
    //-----------------------------------------------------------------------------
    void ParameterReferenceCounter::decreaseReferenceCount(QString const& id)
    {
        QSharedPointer<AL_IPXACTModels::Parameter> targetParameter = parameterFinder_->getParameterWithID(id);

        if (targetParameter)
        {
            targetParameter->decreaseUsageCount();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ParameterReferenceCounter::countReferencesInParameters()
    //-----------------------------------------------------------------------------
    int ParameterReferenceCounter::countReferencesInParameters(QString const& parameterID,
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter> > > parameters) const
    {
        int referenceCount = 0;

        foreach (QSharedPointer<AL_IPXACTModels::Parameter> singleParameter, *parameters)
        {
            referenceCount += countReferencesInSingleParameter(parameterID, singleParameter);
        }

        return referenceCount;
    }

    //-----------------------------------------------------------------------------
    // Function: ParameterReferenceCounter::countReferencesInSingleParameter()
    //-----------------------------------------------------------------------------
    int ParameterReferenceCounter::countReferencesInSingleParameter(QString const& parameterID,
        QSharedPointer<AL_IPXACTModels::Parameter> parameter) const
    {
        int referenceCount = 0;

        referenceCount += countReferencesInExpression(parameterID, parameter->getValue());
        referenceCount += countReferencesInExpression(parameterID, parameter->getVectorLeft());
        referenceCount += countReferencesInExpression(parameterID, parameter->getVectorRight());
        referenceCount +=
            countReferencesInExpression(parameterID, parameter->getAttribute(QLatin1String("kactus2:arrayLeft")));
        referenceCount +=
            countReferencesInExpression(parameterID, parameter->getAttribute(QLatin1String("kactus2:arrayRight")));

        return referenceCount;
    }

    //-----------------------------------------------------------------------------
    // Function: ParameterReferenceCounter::countReferencesInConfigurableElementValues()
    //-----------------------------------------------------------------------------
    int ParameterReferenceCounter::countReferencesInConfigurableElementValues(QString const& parameterId,
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ConfigurableElementValue> > > configurableElements) const
    {
        int referenceCount = 0;

        foreach (QSharedPointer<AL_IPXACTModels::ConfigurableElementValue> element, *configurableElements)
        {
            referenceCount += countReferencesInSingleConfigurableElementValue(parameterId, element);
        }

        return referenceCount;
    }

    //-----------------------------------------------------------------------------
    // Function: ParameterReferenceCounter::countReferencesInSingleConfigurableElementValue()
    //-----------------------------------------------------------------------------
    int ParameterReferenceCounter::countReferencesInSingleConfigurableElementValue(QString const& parameterID,
        QSharedPointer<AL_IPXACTModels::ConfigurableElementValue> element) const
    {
        return countReferencesInExpression(parameterID, element->getConfigurableValue());
    }

    //-----------------------------------------------------------------------------
    // Function: ParameterReferenceCounter::countReferencesInExpression()
    //-----------------------------------------------------------------------------
    int ParameterReferenceCounter::countReferencesInExpression(QString const& parameterID,
        QString const& expression) const
    {
        return expression.count(parameterID);
    }

    //-----------------------------------------------------------------------------
    // Function: ParameterReferenceCounter::recalculateReferencesToParameters()
    //-----------------------------------------------------------------------------
    void ParameterReferenceCounter::recalculateReferencesToParameters(QVector<QString> const& parameterList,
        AL_KactusAPI::AbstractParameterInterface* parameterInterface)
    {
        for (auto parameterName : parameterList)
        {
            QString parameterID = QString::fromStdString(parameterInterface->getID(parameterName.toStdString()));
            if (!parameterID.isEmpty())
            {
                int referenceCount = countReferencesInInterfacedParameters(parameterID, parameterInterface);

                parameterInterface->setUsageCount(parameterName.toStdString(), referenceCount);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ParameterReferenceCounter::countReferencesInInterfacedParameters()
    //-----------------------------------------------------------------------------
    int ParameterReferenceCounter::countReferencesInInterfacedParameters(QString const& parameterID,
        AL_KactusAPI::AbstractParameterInterface* parameterInterface) const
    {
        int referenceCount = 0;

        for (auto parameter : parameterInterface->getItemNames())
        {
            referenceCount += countReferencesInExpression(
                parameterID, QString::fromStdString(parameterInterface->getValueExpression(parameter)));
            referenceCount += countReferencesInExpression(
                parameterID, QString::fromStdString(parameterInterface->getBitWidthLeftExpression(parameter)));
            referenceCount += countReferencesInExpression(
                parameterID, QString::fromStdString(parameterInterface->getBitWidthRightExpression(parameter)));
            referenceCount += countReferencesInExpression(
                parameterID, QString::fromStdString(parameterInterface->getArrayLeftExpression(parameter)));
            referenceCount += countReferencesInExpression(
                parameterID, QString::fromStdString(parameterInterface->getArrayRightExpression(parameter)));
        }

        return referenceCount;
    }

}; // end of 'namespace AL_UI'