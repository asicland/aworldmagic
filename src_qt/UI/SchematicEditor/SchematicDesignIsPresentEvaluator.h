#pragma once



#include <UI/BuildOptionsH.h>

#include <QList>
#include <QSharedPointer>
#include <QString>



class Parameter;


namespace AL_UI
{
    class SchematicDesignIsPresentEvaluator
    {
    public:
        enum class Result
        {
            Present,
            Absent,
            Invalid
        };

        static Result evaluate(
            const QString& expression,
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter>>> designParameters);
    };
}



