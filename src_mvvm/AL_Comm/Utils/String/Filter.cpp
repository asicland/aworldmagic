#include <AL_Comm/BuildOptions.h>
#include "Filter.h"


namespace AL_Comm
{
	namespace Utils
	{
		namespace String
		{
		
            bool Filter::IsAvail(QString const& filterString, QString const& itemName)
            {
                if (filterString.isEmpty())
                {
                    return true; // Empty filter matches everything
                }

                QString filter = filterString.toLower();
                QString name = itemName.toLower();

                // If filter is just "*", it matches everything
                if (filter == "*")
                {
                    return true;
                }

                // Check if filter starts and ends with *
                bool startsWithStar = filter.startsWith("*");
                bool endsWithStar = filter.endsWith("*");

                // Split filter by "*" to get segments
                QStringList segments = filter.split("*", Qt::KeepEmptyParts);

                // If no asterisks, do exact match
                if (segments.size() == 1)
                {
                    return name == filter;
                }

                int currentPos = 0;

                // Check first segment - must match at the start (unless filter starts with *)
                if (!startsWithStar && !segments.first().isEmpty())
                {
                    if (!name.startsWith(segments.first()))
                    {
                        return false;
                    }
                    currentPos = segments.first().length();
                }

                // Check middle segments - must appear in order
                int lastSegmentIndex = segments.size() - 1;
                for (int i = (startsWithStar ? 0 : 1); i < lastSegmentIndex; ++i)
                {
                    if (segments[i].isEmpty())
                    {
                        continue; // Skip empty segments (consecutive *)
                    }

                    int foundPos = name.indexOf(segments[i], currentPos);
                    if (foundPos == -1)
                    {
                        return false; // Segment not found
                    }
                    currentPos = foundPos + segments[i].length();
                }

                // Check last segment
                if (!endsWithStar && !segments.last().isEmpty())
                {
                    // Last segment must match at the end exactly (no extra text after it)
                    if (!name.endsWith(segments.last()))
                    {
                        return false;
                    }
                    // Verify the last segment position doesn't overlap with previous segments
                    int lastSegmentStart = name.length() - segments.last().length();
                    if (lastSegmentStart < currentPos)
                    {
                        return false; // Last segment overlaps with previous segments
                    }
                }
                else if (endsWithStar && !segments.last().isEmpty())
                {
                    // Filter ends with *, so last segment must appear somewhere after currentPos
                    int foundPos = name.indexOf(segments.last(), currentPos);
                    if (foundPos == -1)
                    {
                        return false; // Last segment not found
                    }
                }

                return true;
            }

		} // end of 'namespace String'
	} // end of 'namespace Utils'
} // end of 'namespace AL_Comm'