#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicComponentInstanceNameResolver.h>

#include <limits>



namespace AL_UI
{
    namespace
    {
        enum class SuffixParseResult
        {
            NoSuffix,
            Parsed,
            Invalid
        };

        SuffixParseResult parseTerminalNumericSuffix(const QString& name, QString& prefix, qulonglong& suffix)
        {
            const int separatorIndex = name.lastIndexOf(QLatin1Char('_'));

            if (separatorIndex < 0 || separatorIndex == name.size() - 1)
            {
                return SuffixParseResult::NoSuffix;
            }

            const QString suffixText = name.mid(separatorIndex + 1);

            for (const QChar character : suffixText)
            {
                if (character < QLatin1Char('0') || character > QLatin1Char('9'))
                {
                    return SuffixParseResult::NoSuffix;
                }
            }

            bool conversionSucceeded = false;
            const qulonglong parsedSuffix = suffixText.toULongLong(&conversionSucceeded);

            if (!conversionSucceeded)
            {
                return SuffixParseResult::Invalid;
            }

            prefix = name.left(separatorIndex);
            suffix = parsedSuffix;

            return SuffixParseResult::Parsed;
        }
    }

    //QString SchematicComponentInstanceNameResolver::nextAvailableName(const QString& sourceName, const QSet<QString>& existingNames)
    //{
    //    const QString normalizedName = sourceName.trimmed();

    //    if (normalizedName.isEmpty())
    //    {
    //        return QString();
    //    }

    //    QString prefix = normalizedName;
    //    qulonglong suffix = 0;

    //    const SuffixParseResult parseResult = parseTerminalNumericSuffix(normalizedName, prefix, suffix);

    //    if (parseResult == SuffixParseResult::Invalid)
    //    {
    //        return QString();
    //    }

    //    if (parseResult == SuffixParseResult::Parsed)
    //    {
    //        if (suffix == std::numeric_limits<qulonglong>::max())
    //        {
    //            return QString();
    //        }

    //        ++suffix;
    //    }

    //    while (true)
    //    {
    //        const QString candidate = prefix + QLatin1Char('_') + QString::number(suffix);

    //        if (!existingNames.contains(candidate))
    //        {
    //            return candidate;
    //        }

    //        if (suffix == std::numeric_limits<qulonglong>::max())
    //        {
    //            return QString();
    //        }

    //        ++suffix;
    //    }
    //}

    QString SchematicComponentInstanceNameResolver::nextAvailableName(const QString& sourceName, const QSet<QString>& existingNames)
    {
        const QString normalizedName = sourceName.trimmed();

        if (normalizedName.isEmpty())
        {
            return QString();
        }

        QString prefix = normalizedName;

        qulonglong ignoredSuffix = 0;

        const SuffixParseResult parseResult = parseTerminalNumericSuffix(normalizedName, prefix, ignoredSuffix);

        if (parseResult == SuffixParseResult::Invalid)
        {
            return QString();
        }

        const QString normalizedPrefix = prefix.trimmed();

        if (normalizedPrefix.isEmpty())
        {
            return QString();
        }

        const QString expectedPrefix = normalizedPrefix + QLatin1Char('_');

        qulonglong maxSuffix = 0;

        bool hasExistingSuffix = false;

        for (const QString& existingName : existingNames)
        {
            const QString normalizedExistingName = existingName.trimmed();

            if (!normalizedExistingName.startsWith(expectedPrefix))
            {
                continue;
            }

            const QString suffixText = normalizedExistingName.mid(expectedPrefix.size());

            if (suffixText.isEmpty())
            {
                continue;
            }

            bool conversionSucceeded = false;

            const qulonglong existingSuffix = suffixText.toULongLong(&conversionSucceeded);

            if (!conversionSucceeded)
            {
                continue;
            }

            if (!hasExistingSuffix || existingSuffix > maxSuffix)
            {
                maxSuffix = existingSuffix;

                hasExistingSuffix = true;
            }
        }

        if (!hasExistingSuffix)
        {
            maxSuffix = 0;
        }
        else
        {
            if (maxSuffix == std::numeric_limits<qulonglong>::max())
            {
                return QString();
            }

            ++maxSuffix;
        }

        return expectedPrefix + QString::number(maxSuffix);
    }



    QStringList SchematicComponentInstanceNameResolver::nextAvailableNames(const QStringList& sourceNames, const QSet<QString>& existingNames)
    {
        if (sourceNames.isEmpty())
        {
            return QStringList();
        }

        QSet<QString> reservedNames = existingNames;

        QStringList resolvedNames;
        resolvedNames.reserve(sourceNames.size());

        for (const QString& sourceName : sourceNames)
        {
            const QString resolvedName = nextAvailableName(sourceName, reservedNames);

            if (resolvedName.isEmpty())
            {
                return QStringList();
            }

            resolvedNames.append(resolvedName);
            reservedNames.insert(resolvedName);
        }

        return resolvedNames;
    }
}
