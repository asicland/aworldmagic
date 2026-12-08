//-----------------------------------------------------------------------------
// File: GraphicsRectButton.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 1.6.2011
//
// Description:
// Generic graphics rectangle button item.
//-----------------------------------------------------------------------------

#pragma once





namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! GraphicsRectButton class.
    //-----------------------------------------------------------------------------
    class GraphicsRectButton : public QObject, public QGraphicsRectItem
    {
        Q_OBJECT

    public:
        /*!
         *  Constructor.
         */
        GraphicsRectButton(QGraphicsItem* parent = 0);

        /*!
         *  Destructor.
         */
        ~GraphicsRectButton();

    signals:
        //! Emitted when the user clicks the rectangle with the left mouse button.
        void clicked();

    protected:
        //! Called when the user presses a mouse button.
        void mousePressEvent(QGraphicsSceneMouseEvent *event);

    private:
        // Disable copying.
        GraphicsRectButton(GraphicsRectButton const& rhs);
        GraphicsRectButton& operator=(GraphicsRectButton const& rhs);
    };

    //-----------------------------------------------------------------------------

}; // end of 'namespace AL_UI'

