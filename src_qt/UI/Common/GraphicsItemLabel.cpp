#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: GraphicsItemLabel.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 27.04.2018
//
// Description:
// Text label for design items.
//-----------------------------------------------------------------------------

#include "GraphicsItemLabel.h"

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: GraphicsItemLabel::GraphicsItemLabel()
    //-----------------------------------------------------------------------------
    GraphicsItemLabel::GraphicsItemLabel(QString const& text, QGraphicsItem* parent /* = 0 */):
    QGraphicsProxyWidget(parent),
    textLabel_(new QLabel(""))
    {
        setText(text);
        setWidget(textLabel_);
        textLabel_->setStyleSheet("QLabel {border: 1px solid gray; padding: 0px 0px 1px 1px;}");
    }

    //-----------------------------------------------------------------------------
    // Function: GraphicsItemLabel::~GraphicsItemLabel()
    //-----------------------------------------------------------------------------
    GraphicsItemLabel::~GraphicsItemLabel()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: GraphicsItemLabel::setText()
    //-----------------------------------------------------------------------------
    void GraphicsItemLabel::setText(QString const& newText)
    {
        textLabel_->setText(newText);

        QFontMetrics fontMetric(textLabel_->font());
    #if (QT_VERSION >= QT_VERSION_CHECK(5, 11, 0))	
        qreal newWidth = fontMetric.horizontalAdvance(newText);
    #else	
        qreal newWidth = fontMetric.width(newText);     //. not surported Qt5.11. 부터 지원
    #endif	
        setMaximumWidth(newWidth + 10);

        updateLabelGeometry();
    }

    //-----------------------------------------------------------------------------
    // Function: GraphicsItemLabel::getText()
    //-----------------------------------------------------------------------------
    QString GraphicsItemLabel::getText() const
    {
        return textLabel_->text();
    }

    //-----------------------------------------------------------------------------
    // Function: GraphicsItemLabel::updateLabelGeometry()
    //-----------------------------------------------------------------------------
    void GraphicsItemLabel::updateLabelGeometry()
    {
        updateGeometry();
    }

}; // end of 'namespace AL_UI'