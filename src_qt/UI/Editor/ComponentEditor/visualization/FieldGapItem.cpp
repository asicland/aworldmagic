#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: FieldGapItem.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 30.11.2012
//
// Description:
// The graphical item that represents a gap between fields.
//-----------------------------------------------------------------------------

#include "FieldGapItem.h"

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: FieldGapItem()
    //-----------------------------------------------------------------------------
    FieldGapItem::FieldGapItem(QString const& name, QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
        QGraphicsItem* parent):
    MemoryGapItem(expressionParser, parent)
    {
        // fields show name in the middle
        setLayoutType(LABELS_TOP);
        setClipText(true);

        setName(name);

        // fields can never be expanded
        setExpansionRectVisible(false);
    }

    //-----------------------------------------------------------------------------
    // Function: updateDisplay()
    //-----------------------------------------------------------------------------
    void FieldGapItem::updateDisplay()
    {
	    QString startStr = QString::number(firstAddress_);
        VisualizerItem::setBottomLabelText(startStr);

	    QString endStr = QString::number(lastAddress_);
        VisualizerItem::setTopLabelText(endStr);
        setToolTip("<b>" + name() + "</b> [" + endStr + ".." + startStr + "]");
    }

    //-----------------------------------------------------------------------------
    // Function: getBitWidth()
    //-----------------------------------------------------------------------------
    int FieldGapItem::getBitWidth() const
    {
	    return lastAddress_ - firstAddress_ + 1;
    }

    //-----------------------------------------------------------------------------
    // Function: itemTotalWidth()
    //-----------------------------------------------------------------------------
    qreal FieldGapItem::itemTotalWidth() const
    {
	    return rect().width();
    }

    //-----------------------------------------------------------------------------
    // Function: FieldGapItem::setConflicted()
    //-----------------------------------------------------------------------------
    void FieldGapItem::setConflicted(bool /*conflicted*/)
    {
        // Do nothing.
    }

}; // end of 'namespace AL_UI'