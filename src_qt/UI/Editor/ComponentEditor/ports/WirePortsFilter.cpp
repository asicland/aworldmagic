#include <UI/BuildOptions.h>
#include <AL_Signal2/AwmSignal2.h>
//-----------------------------------------------------------------------------
// File: WirePortsFilter.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 08.05.2019
//
// Description:
// Sorting proxy model for wire ports.
//-----------------------------------------------------------------------------

#include "WirePortsFilter.h"



#include <UI/Editor/ComponentEditor/ports/WirePortColumns.h>


namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: WirePortsFilter::WirePortsFilter()
    //-----------------------------------------------------------------------------
    WirePortsFilter::WirePortsFilter(QSharedPointer<AL_KactusAPI::PortsInterface> portInterface, QObject* parent):
    PortsFilter(portInterface, parent)
        , _FilterString("")
    {
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalComponentEditorPortWireFilterStringSent, this, &WirePortsFilter::slotComponentEditorPortWireFilterStringSent);
    }

    //-----------------------------------------------------------------------------
    // Function: WirePortsFilter::nameColumn()
    //-----------------------------------------------------------------------------
    int WirePortsFilter::nameColumn() const
    {
        return WirePortColumns::NAME;
    }

    //-----------------------------------------------------------------------------
    // Function: WirePortsFilter::portIsAccepted()
    //-----------------------------------------------------------------------------
    bool WirePortsFilter::portIsAccepted(QString const& portName) const
    {
#ifdef __AL_AWM_MODIFY__
        if (_FilterString.length() > 0) {

            QString s = portName;
            if(!this->IsAvailThisName(s)) 
            {
                return false;
            }
        }
#endif
        //if (!portName.contains("uart")) {
         //   return false;
       // }//

        if (getInterface()->portIsTransactional(portName.toStdString()))
        {
            return false;
        }
        else
        {
            return true;
        }
    }

    void WirePortsFilter::slotComponentEditorPortWireFilterStringSent(QString filterString)
    {
        _FilterString = filterString;
        this->invalidateFilter();
    }

#ifdef __AL_AWM_MODIFY__
    bool WirePortsFilter::IsAvailThisName(QString const& portName) const
    {
        if (_FilterString.isEmpty())
        {
            return true; // Empty filter matches everything
        }

        QString filter = _FilterString.toLower();
        QString name = portName.toLower();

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
#endif

}; // end of 'namespace AL_UI'