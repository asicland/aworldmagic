#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: TagLabel.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Mikko Teuho
// Date: 14.08.2019
//
// Description:
// The tag label.
//-----------------------------------------------------------------------------

#include "TagLabel.h"

namespace AL_UI
{

//-----------------------------------------------------------------------------
// Function: TagLabel::TagLabel()
//-----------------------------------------------------------------------------
TagLabel::TagLabel(QString const& tagName, QWidget* parent, QString const& labelColor):
    QLabel(tagName, parent)
{
        // Changed: 28.08.2026 — TagAddLabel vs TagLabel objectName; chip color via ApplyChipColor
        // so the global AwmTheme QWidget background does not hide the tag.
        if (tagName == QLatin1String("+"))
        {
            setObjectName(QStringLiteral("TagAddLabel"));
        }
        else
        {
            setObjectName(QStringLiteral("TagLabel"));
        }

        setContentsMargins(5, 3, 5, 3);
        setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Fixed);
        setAttribute(Qt::WA_StyledBackground, true);
        setCursor(Qt::PointingHandCursor);

        ApplyChipColor(QColor(labelColor));
    }

//-----------------------------------------------------------------------------
// Function: TagLabel::ApplyChipColor()
// Date: 28.08.2026
// Sets palette Window and a local stylesheet so the chip color stays visible under AwmTheme.
//-----------------------------------------------------------------------------
void TagLabel::ApplyChipColor(QColor const& tagColor)
{
        setAutoFillBackground(true);
        QPalette labelPalette = palette();
        labelPalette.setColor(QPalette::Window, tagColor);
        setPalette(labelPalette);

        setStyleSheet(QStringLiteral("background-color: %1; border: none;").arg(tagColor.name()));
    }

//-----------------------------------------------------------------------------
// Function: TagLabel::mouseReleaseEvent()
//-----------------------------------------------------------------------------
void TagLabel::mouseReleaseEvent(QMouseEvent *ev)
{
        QLabel::mouseReleaseEvent(ev);

        emit clicked(this);
    }

}; // end of 'namespace AL_UI'
