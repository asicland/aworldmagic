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

#pragma once





namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! ColorBox class.
    //-----------------------------------------------------------------------------
    class ColorBox : public QFrame
    {
        Q_OBJECT

    public:
        /*!
         *  Constructor.
         *
         *      @param [in] parent The parent widget.
         */
        ColorBox(QSize const& size, QWidget* parent = 0);

        /*!
         *  Destructor.
         */
        ~ColorBox();

        // Changed: 28.08.2026 — Also applies a local stylesheet so AwmTheme QWidget
        // background does not hide the swatch.
        /*!
         *  Sets the color for the color box.
         *
         *      @param [in] color The color to set.
         */
        void setColor(QColor const& color);

        /*!
         *  Sets the text inside the box.
         */
        void setText(QString const& text);

        /*!
         *  Sets the text font.
         *
         *      @param [in] font The font to set.
         */
        void setTextFont(QFont const& font);

        /*!
         *  Sets the text color.
         *
         *      @param [in] color The color to set.
         */
        void setTextColor(QColor const& color);

        /*!
         *  Returns the color of the color box.
         */
        QColor const& getColor() const;

    signals:
        //! Signaled when the color box is clicked.
        void clicked();

    protected:
        void mousePressEvent(QMouseEvent* event);

    private:
        // Disable copying.
        ColorBox(ColorBox const& rhs);
        ColorBox& operator=(ColorBox const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The current color.
        QColor color_;

        //! Text label.
        QLabel* textLabel_;
    };

    //-----------------------------------------------------------------------------

}; // end of 'namespace AL_UI'

