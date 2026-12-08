#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: SplashScreen.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 24.5.2011
//
// Description:
// Kactus2 splash screen.
//-----------------------------------------------------------------------------

#include "SplashScreen.h"

namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: SplashScreen::SplashScreen()
    //-----------------------------------------------------------------------------
    SplashScreen::SplashScreen(QString const& versionString) :
        QSplashScreen(QPixmap(":/resources/Res/splash.png")),
        versionString_(versionString)
    {
        setWindowFlags(windowFlags() | Qt::WindowStaysOnTopHint | Qt::X11BypassWindowManagerHint);
        setCursor(Qt::PointingHandCursor);
    }

    //-----------------------------------------------------------------------------
    // Function: drawContents()
    //-----------------------------------------------------------------------------
    void SplashScreen::drawContents(QPainter* painter)
    {
        // NOTE : TEST ZONE ========================================================================
        painter->setRenderHint(QPainter::Antialiasing);
        painter->fillRect(rect(), Qt::white);

        QRect innerRect = rect().adjusted(0, 0, 0, 0);

        QLinearGradient colorGradient(innerRect.topLeft(), innerRect.bottomRight());
        colorGradient.setColorAt(0.0, QColor(233, 69, 89));
        colorGradient.setColorAt(0.5, QColor(4, 146, 209));
        colorGradient.setColorAt(1.0, QColor(7, 177, 151));

        painter->setPen(QPen(colorGradient, 10.0));
        painter->setBrush(Qt::white);
        painter->drawRect(innerRect);

        // Changed: 13.10.2026 — Debug builds draw the logo copy with a bold white D.
#ifdef _DEBUG
        QPixmap logo(QStringLiteral(":/resources/Res/asicland_logo1_debug.png"));
#else
        QPixmap logo(QStringLiteral(":/resources/Res/asicland_logo1.png"));
#endif
        QPixmap scaledLogo = logo.scaled(100, 100, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);

        painter->drawPixmap(width() / 2 - 50, height() / 2 - 150, scaledLogo);

        QFont fontLogo = painter->font();
        fontLogo.setPixelSize(30);
        fontLogo.setBold(true);

        painter->setPen(QPen(Qt::black, 10.0));
        painter->setFont(fontLogo);
        painter->drawText(QRectF(5, 180, 590, 40), Qt::AlignCenter, QString::fromLatin1("AWorld Magic"));
        // NOTE : TEST ZONE ========================================================================+

        // Draw the version text.
        painter->setPen(QPen(Qt::black, 1));

        QFont font = painter->font();
        font.setPixelSize(14);
        font.setBold(true);
        painter->setFont(font);

        painter->drawText(QRectF(5, 220, 590, 35), Qt::AlignCenter, tr("Version %1").arg(versionString_));

        // Draw the other information.
        font.setPixelSize(12);
        font.setBold(false);
        painter->setFont(font);

        painter->drawText(QRectF(5, 240, 590, 160), Qt::AlignCenter,
            QString::fromLatin1("Copyright 2023 asicland all rignt reserved."));
    }

    //-----------------------------------------------------------------------------
    // Function: SplashScreen::mousePressEvent()
    //-----------------------------------------------------------------------------
    void SplashScreen::mousePressEvent(QMouseEvent* event)
    {
        event->accept();
        close();
    }

    //-----------------------------------------------------------------------------
    // Function: SplashScreen::keyPressEvent()
    //-----------------------------------------------------------------------------
    void SplashScreen::keyPressEvent(QKeyEvent* event)
    {
        event->accept();
        close();
    }

} //end of 'namespace AL_UI'
