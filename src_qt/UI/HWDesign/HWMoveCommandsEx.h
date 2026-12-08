//-----------------------------------------------------------------------------
// File: HWMoveCommandsEx.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Joni-Matti Maatta
// Date: 4.8.2011
//
// Description:
// Undo move commands for the design diagram.
//-----------------------------------------------------------------------------

#pragma once



#include <UI/BuildOptionsH.h>

#include <QUndoCommand>
#include <QGraphicsItem>
#include <QGraphicsScene>
#include <QString>



class IGraphicsItemStack;



namespace AL_UI
{
    class DesignDiagramEx;
    class HWComponentItemEx;
    class HWConnectionEx;
    class HWConnectionEndPointEx;
    //-----------------------------------------------------------------------------
    //! PortMoveCommandEx class.
    //-----------------------------------------------------------------------------
    class PortMoveCommandEx : public QUndoCommand
    {
    public:
        /*!
         *  Constructor which assumes that the port has already been moved to its new position.
         *
         *      @param [in] port        The port to move.
         *      @param [in] oldPos      The port's old position.
         *      @param [in] diagram     Diagram containing the scene of the port.
         *      @param [in] parent      The parent command.
         */
        PortMoveCommandEx(HWConnectionEndPointEx* port, QPointF const& oldPos, DesignDiagramEx* diagram,
            QUndoCommand* parent = 0);

        /*!
         *  Constructor.
         *
         *      @param [in] port        The port to move.
         *      @param [in] oldPos      The port's old position.
         *      @param [in] newPos      The port's new position.
         *      @param [in] diagram     Diagram containing the scene of the port.
         *      @param [in] parent      The parent command.
         */
        PortMoveCommandEx(HWConnectionEndPointEx* port, QPointF const& oldPos, QPointF const& newPos,
            DesignDiagramEx* diagram, QUndoCommand* parent = 0);

        /*!
         *  Destructor.
         */
        ~PortMoveCommandEx();

        /*!
         *  Undoes the command.
         */
        virtual void undo();

        /*!
         *  Redoes the command.
         */
        virtual void redo();

    private:
        // Disable copying.
        PortMoveCommandEx(PortMoveCommandEx const& rhs);
        PortMoveCommandEx& operator=(PortMoveCommandEx const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The graphics port.
        HWConnectionEndPointEx* port_;

        //! The old position of the port.
        QPointF oldPos_;

        //! The new position of the port.
        QPointF newPos_;

        //! Diagram containing the scene of the port.
        DesignDiagramEx* diagram_;
    };
}



