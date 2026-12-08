#include <AL_Theme/BuildOptions.h>
#include <AL_Theme/Widgets/MetroSuggestionRanker.h>

//-----
// Function: MetroSuggestionRanker::Rank()
// Date: 28.08.2026
// Prefix matches first, then contains; empty typed returns full database (capped).
//-----
QStringList MetroSuggestionRanker::Rank(QString const& typed, QStringList const& database, int maxResults)
{
    auto matchesPrefix = [&typed](QString const& entry) {
        if (typed.isEmpty())
        {
            return true;
        }
        return entry.startsWith(typed, Qt::CaseInsensitive);
    };

    auto matchesContains = [&typed](QString const& entry) {
        return !typed.isEmpty() && entry.contains(typed, Qt::CaseInsensitive);
    };

    QStringList prefixMatches;
    QStringList containsMatches;

    for (QString const& entry : database)
    {
        if (entry.compare(typed, Qt::CaseInsensitive) == 0)
        {
            continue;
        }

        if (matchesPrefix(entry))
        {
            prefixMatches.append(entry);
        }
        else if (matchesContains(entry))
        {
            containsMatches.append(entry);
        }
    }

    auto sortByLengthThenName = [](QString const& left, QString const& right) {
        if (left.size() != right.size())
        {
            return left.size() < right.size();
        }
        return left.compare(right, Qt::CaseInsensitive) < 0;
    };

    std::sort(prefixMatches.begin(), prefixMatches.end(), sortByLengthThenName);
    std::sort(containsMatches.begin(), containsMatches.end(), sortByLengthThenName);

    QStringList results = prefixMatches;
    for (QString const& entry : containsMatches)
    {
        if (!results.contains(entry, Qt::CaseInsensitive))
        {
            results.append(entry);
        }
    }

    if (typed.isEmpty())
    {
        results = database;
    }

    if (results.size() > maxResults)
    {
        results = results.mid(0, maxResults);
    }

    return results;
}
