#pragma once

#include <AL_Theme/BuildOptionsH.h>

/*!
 * Ranks suggestion strings by prefix then contains match (MahApps vendor-style).
 * Added: 28.08.2026
 */
class AL_THEME_EXPORT MetroSuggestionRanker
{
public:
    /*!
     * Return up to maxResults matches for typed prefix/contains against database.
     * Added: 28.08.2026
     */
    static QStringList Rank(QString const& typed, QStringList const& database, int maxResults = 12);
};
