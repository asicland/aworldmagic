//-----------------------------------------------------------------------------
// File: CommonGraphicsUndoCommandsEx.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 6.7.2012
//
// Description:
// Common graphics item undo commands.
//-----------------------------------------------------------------------------

#pragma once



#include <UI/BuildOptionsH.h>

//#include <QUndoCommand>
//#include <QGraphicsItem>
//#include <QGraphicsScene>
//#include <QString>



namespace AL_UI
{
    class IGraphicsItemStack;
    class DesignDiagramEx;

    class ItemAddCommandEx : public QUndoCommand
    {

    public:
        /*!
         *  Constructor.
         *
         *      @param [in] stack       The stack to which to add the item.
         *      @param [in] item        The item to add.
         *      @param [in] diagram     Diagram containing the scene of the added item.
         *      @param [in] parent      The parent command.
         */
        ItemAddCommandEx(IGraphicsItemStack* stack, QGraphicsItem* item, DesignDiagramEx* diagram,
            QUndoCommand* parent = 0);

        /*!
         *  Destructor.
         */
        ~ItemAddCommandEx();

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
        ItemAddCommandEx(ItemAddCommandEx const& rhs);
        ItemAddCommandEx& operator=(ItemAddCommandEx const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The graphics item.
        QGraphicsItem* item_;

        //! The item's parent column.
        IGraphicsItemStack* stack_;

        //! Boolean flag for indicating if the component should be deleted in the destructor.
        bool del_;

        //! Diagram containing the scene of the added item.
        DesignDiagramEx* diagram_;
    };

    //-----------------------------------------------------------------------------
    //! ItemMoveCommandEx class.
    //-----------------------------------------------------------------------------
    class ItemMoveCommandEx : public QUndoCommand
    {
    public:
        /*!
         *  Constructor.
         *
         *      @param [in] item        The item to move.
         *      @param [in] oldPos      The item's old position.
         *      @param [in] oldStack    The item's old stack.
         *      @param [in] diagram     Diagram containing the scene of the moved item.
         *      @param [in] parent      The parent command.
         */
        ItemMoveCommandEx(QGraphicsItem* item, QPointF const& oldPos, IGraphicsItemStack* oldStack,
            DesignDiagramEx* diagram, QUndoCommand* parent = 0);

        /*!
         *  Constructor.
         *
         *      @param [in] item        The item to move.
         *      @param [in] oldPos      The item's old position.
         *      @param [in] oldStack    The item's old stack.
         *      @param [in] newPos      The item's new position.
         *      @param [in] newStacke   The item's new stack.
         *      @param [in] diagram     Diagram containing the scene of the moved item.
         *      @param [in] parent      The parent command.
         */
        ItemMoveCommandEx(QGraphicsItem* item, QPointF const& oldPos, IGraphicsItemStack* oldStack,
            QPointF const& newPos, IGraphicsItemStack* newStack, DesignDiagramEx* diagram, QUndoCommand* parent = 0);

        /*!
         *  Destructor.
         */
        ~ItemMoveCommandEx();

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
        ItemMoveCommandEx(ItemMoveCommandEx const& rhs);
        ItemMoveCommandEx& operator=(ItemMoveCommandEx const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The graphics item.
        QGraphicsItem* item_;

        //! The old position of the item.
        QPointF oldPos_;

        //! The old parent stack.
        IGraphicsItemStack* oldStack_;

        //! The new position of the item.
        QPointF newPos_;

        //! The new parent stack.
        IGraphicsItemStack* newStack_;

        //! Diagram containing the scene of the moved item.
        DesignDiagramEx* diagram_;
    };
}



