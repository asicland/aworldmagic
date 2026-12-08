#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: GraphicsRectButton.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 1.6.2011
//
// Description:
// Generic graphics rectangle button item.
//-----------------------------------------------------------------------------

#include "GraphicsRectButton.h"



namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: GraphicsRectButton()
    //-----------------------------------------------------------------------------
    GraphicsRectButton::GraphicsRectButton(QGraphicsItem* parent) : QGraphicsRectItem(parent)
    {
    }

    //-----------------------------------------------------------------------------
    // Function: ~GraphicsRectButton()
    //-----------------------------------------------------------------------------
    GraphicsRectButton::~GraphicsRectButton()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: mousePressEvent()
    //-----------------------------------------------------------------------------
    void GraphicsRectButton::mousePressEvent(QGraphicsSceneMouseEvent *event)
    {
        QGraphicsRectItem::mousePressEvent(event);

        if (event->button() == Qt::LeftButton)
        {
            emit clicked();
        }
    }

}; // end of 'namespace AL_UI'