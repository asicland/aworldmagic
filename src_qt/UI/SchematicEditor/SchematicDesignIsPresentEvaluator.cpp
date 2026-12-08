#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicDesignIsPresentEvaluator.h>

#include <KactusAPI/IPXactSystemVerilogParser.h>
#include <KactusAPI/ListParameterFinder.h>



namespace AL_UI
{
    SchematicDesignIsPresentEvaluator::Result SchematicDesignIsPresentEvaluator::evaluate(
        const QString& expression,
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter>>> designParameters)
    {
        if (expression.trimmed().isEmpty())
        {
            return Result::Present;
        }

        QSharedPointer<AL_KactusAPI::ListParameterFinder> parameterFinder(new AL_KactusAPI::ListParameterFinder());

        if (designParameters.isNull())
        {
            designParameters = QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter>>>(new QList<QSharedPointer<AL_IPXACTModels::Parameter>>());
        }

        parameterFinder->setParameterList(designParameters);

        AL_KactusAPI::IPXactSystemVerilogParser parser(parameterFinder);

        bool expressionValid = false;
        
        const QString evaluatedValue = parser.parseExpression(expression, &expressionValid);
        
        if (!expressionValid)
        {
            return Result::Invalid;
        }

        bool intConversionOk = false;

        const int intValue = evaluatedValue.toInt(&intConversionOk);

        if (!intConversionOk)
        {
            return Result::Invalid;
        }

        if (intValue == 0)
        {
            return Result::Absent;
        }

        if (intValue == 1)
        {
            return Result::Present;
        }

        return Result::Invalid;
    }
}
