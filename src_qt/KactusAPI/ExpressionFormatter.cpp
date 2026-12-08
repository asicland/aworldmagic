#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ExpressionFormatter.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 26.01.2015
//
// Description:
// Formatter for parameter expressions consisting of references.
//-----------------------------------------------------------------------------

#include "ExpressionFormatter.h"

#include "ExpressionParser.h"






namespace AL_KactusAPI
{

    //-----------------------------------------------------------------------------
    // Function: ExpressionFormatter::ExpressionFormatter()
    //-----------------------------------------------------------------------------
    ExpressionFormatter::ExpressionFormatter(QSharedPointer<ParameterFinder> parameterFinder):
    parameterFinder_(parameterFinder)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ExpressionFormatter::~ExpressionFormatter()
    //-----------------------------------------------------------------------------
    ExpressionFormatter::~ExpressionFormatter()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ExpressionFormatter::format()
    //-----------------------------------------------------------------------------
    QString ExpressionFormatter::format(QString const& expression, QSharedPointer<ExpressionParser> parser)
    {
        bool isValidExpression = false;
        QString value = parser->parseExpression(expression, &isValidExpression);

        if (isValidExpression)
        {
            AL_KactusAPI::Validator::ValueFormatter formatter;
            return formatter.format(value, parser->baseForExpression(expression));
        }
        else
        {
            return "n/a";
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ExpressionFormatter::formatExpressionWithReference()
    //-----------------------------------------------------------------------------
    QString ExpressionFormatter::formatReferringExpression(QString const& expression) const
    {
        static const QRegularExpression NON_ALPHA_CHARACTERS("[^a-zA-Z0-9:_.]+");

        QString formattedExpression = expression;

    #if (QT_VERSION >= QT_VERSION_CHECK(5, 11, 0))
        for (QString const& valueID : expression.split(NON_ALPHA_CHARACTERS, Qt::SkipEmptyParts))
    #else	
        for (QString const& valueID : expression.split(NON_ALPHA_CHARACTERS, QString::SkipEmptyParts))     //. not surported Qt5.11. 부터 지원
    #endif	
        {
            if (parameterFinder_->hasId(valueID))
            {
                formattedExpression.replace(valueID, parameterFinder_->nameForId(valueID));
            }
        }

        return formattedExpression;
    }

} // end of 'namespace AL_KactusAPI'
