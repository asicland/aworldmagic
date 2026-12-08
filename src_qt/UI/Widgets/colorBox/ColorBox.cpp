#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ColorBox.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 16.6.2011
//
// Description:
// Color box widget which click support.
//-----------------------------------------------------------------------------

#include "ColorBox.h"





namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ColorBox()
    //-----------------------------------------------------------------------------
    ColorBox::ColorBox(QSize const& size, QWidget* parent) : QFrame(parent), textLabel_(0)
    {
        // Changed: 28.08.2026 — ColorBox objectName and styled background so AwmTheme
        // QWidget QSS does not hide the selected color in TagDisplay.
        setObjectName(QStringLiteral("ColorBox"));
        setAttribute(Qt::WA_StyledBackground, true);
        setLineWidth(1);
        setFrameStyle(QFrame::Box | QFrame::Plain);
        setAutoFillBackground(true);
        setFixedSize(size);
        setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

        color_ = palette().color(backgroundRole());
        setStyleSheet(QStringLiteral("QFrame#ColorBox { background-color: %1; }").arg(color_.name()));

        textLabel_ = new QLabel(this);
        // Changed: 28.08.2026 — Inner label must stay transparent so QWidget QSS does not
        // cover the ColorBox swatch.
        textLabel_->setAttribute(Qt::WA_TranslucentBackground, true);
        textLabel_->setStyleSheet(QStringLiteral("background: transparent;"));
        QVBoxLayout* layout = new QVBoxLayout(this);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->setSpacing(0);
        layout->addWidget(textLabel_, 1, Qt::AlignHCenter | Qt::AlignVCenter);
    }

    //-----------------------------------------------------------------------------
    // Function: ~ColorBox()
    //-----------------------------------------------------------------------------
    ColorBox::~ColorBox()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: setColor()
    //-----------------------------------------------------------------------------
    void ColorBox::setColor(QColor const& color)
    {
        // Changed: 28.08.2026 — Keep a local stylesheet in sync with the palette so the
        // swatch remains visible under the global AwmTheme QWidget background rule.
        QPalette pal = palette();
        pal.setColor(backgroundRole(), color);
        setPalette(pal);

        color_ = color;
        setStyleSheet(QStringLiteral("QFrame#ColorBox { background-color: %1; }").arg(color.name()));
    }

    //-----------------------------------------------------------------------------
    // Function: getColor()
    //-----------------------------------------------------------------------------
    QColor const& ColorBox::getColor() const
    {
        return color_;
    }

    //-----------------------------------------------------------------------------
    // Function: mousePressEvent()
    //-----------------------------------------------------------------------------
    void ColorBox::mousePressEvent(QMouseEvent* event)
    {
        QFrame::mousePressEvent(event);

        if (event->button() == Qt::LeftButton)
        {
            emit clicked();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: setText()
    //-----------------------------------------------------------------------------
    void ColorBox::setText(QString const& text)
    {
        textLabel_->setText(text);
    }

    //-----------------------------------------------------------------------------
    // Function: setTextFont()
    //-----------------------------------------------------------------------------
    void ColorBox::setTextFont(QFont const& font)
    {
        textLabel_->setFont(font);
    }

    //-----------------------------------------------------------------------------
    // Function: setTextColor()
    //-----------------------------------------------------------------------------
    void ColorBox::setTextColor(QColor const& color)
    {
        QPalette pal = textLabel_->palette();
        pal.setColor(textLabel_->foregroundRole(), color);
        textLabel_->setPalette(pal);
    }

}; // end of 'namespace AL_UI'
