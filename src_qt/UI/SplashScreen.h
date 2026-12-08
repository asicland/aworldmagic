//-----------------------------------------------------------------------------
// File: SplashScreen.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 24.5.2011
//
// Description:
// Kactus 2 splash screen.
//-----------------------------------------------------------------------------
#pragma once

#include <UI/BuildOptionsH.h>

namespace AL_UI
{
    //-----------------------------------------------------------------------------
    //! SplashScreen class.
    //-----------------------------------------------------------------------------
    class AL_UI_EXPORT SplashScreen : public QSplashScreen
    {
    public:
        /*!
         *  Constructor.
         */
        explicit SplashScreen(QString const& versionString);

        // Disable copying.
        SplashScreen(SplashScreen const& rhs) = delete;
        SplashScreen& operator=(SplashScreen const& rhs) = delete;

        /*!
         *  Destructor.
         */
        ~SplashScreen() final = default;

    protected:
        //! Draws the contents of the splash screen.
        virtual void drawContents(QPainter* painter);

        //! Event handler for mouse clicks
        virtual void mousePressEvent(QMouseEvent* event);

        //! Handler for key press events
        virtual void keyPressEvent(QKeyEvent* event);

    private:

        //! Current version to display.
        QString versionString_;
    };

}
