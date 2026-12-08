#pragma once



#include <UI/BuildOptionsH.h>



namespace AL_UI
{
    class SchematicComponentInstanceNameResolver
    {
    public:
        static QString nextAvailableName(
            const QString& sourceName,
            const QSet<QString>& existingNames);

        static QStringList nextAvailableNames(
            const QStringList& sourceNames,
            const QSet<QString>& existingNames);
    };
}



