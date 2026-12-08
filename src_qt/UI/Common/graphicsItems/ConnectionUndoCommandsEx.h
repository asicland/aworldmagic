//-----------------------------------------------------------------------------
// File: ConnectionUndoCommandsEx.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 5.6.2012
//
// Description:
// Undo commands for graphics connections.
//-----------------------------------------------------------------------------

#pragma once



#include <UI/BuildOptionsH.h>

#include <QPointF>
//#include <QUndoCommand>



namespace AL_UI
{
    class ConnectionEndpointEx;
    class GraphicsConnectionEx;

    //-----------------------------------------------------------------------------
    //! ConnectionMoveCommandEx class.
    //-----------------------------------------------------------------------------
    class ConnectionMoveCommandEx : public QUndoCommand
    {
    public:
        /*!
         *  Constructor.
         *
         *      @param [in] conn      The interconnection.
         *      @param [in] oldRoute  The old route of the interconnection.
         *      @param [in] parent    The parent command.
         */
        ConnectionMoveCommandEx(GraphicsConnectionEx* connection, QList<QPointF> const& oldRoute,
            QUndoCommand* parent = 0);

        /*!
         *  Destructor.
         */
        ~ConnectionMoveCommandEx();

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
        ConnectionMoveCommandEx(ConnectionMoveCommandEx const& rhs);
        ConnectionMoveCommandEx& operator=(ConnectionMoveCommandEx const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The connection.
        GraphicsConnectionEx* conn_;

        //! The old route of the connection.
        QList<QPointF> oldRoute_;

        //! The new route of the connection.
        QList<QPointF> newRoute_;
    };

    //-----------------------------------------------------------------------------
    //! Undo command for changes made to a DiagramInterConnection.
    //-----------------------------------------------------------------------------
    class ConnectionChangeCommandEx : public QUndoCommand {

    public:

        /*! \brief The constructor
         *
         * \param connection Pointer to the connection that was changed.
         * \param newName The new name of the connection.
         * \param newDescription The new description of the connection.
         * \param parent Pointer to the parent of this undo command.
         *
        */
        ConnectionChangeCommandEx(GraphicsConnectionEx* connection,
            QString const& newName,
            QString const& newDescription,
            QUndoCommand* parent = 0);

        //! \brief The destructor
        virtual ~ConnectionChangeCommandEx();

        /*! \brief Undoes the command.
         *
        */
        virtual void undo();

        /*! \brief Redoes the command.
         *
         * Redo is automatically executed when this command is added to the undo stack.
        */
        virtual void redo();

    private:
        //! \brief No copying
        ConnectionChangeCommandEx(const ConnectionChangeCommandEx& other);

        //! \brief No assignment
        ConnectionChangeCommandEx& operator=(const ConnectionChangeCommandEx& other);

        //! \brief Pointer to the connection to change.
        GraphicsConnectionEx* connection_;

        //! \brief The new name for the connection.
        QString newName_;

        //! \brief The new description for the connection.
        QString newDescription_;

        //! \brief The old name of the connection.
        QString oldName_;

        //! \brief The old description of the connection.
        QString oldDescription_;
    };

    //-----------------------------------------------------------------------------
    //! ConnectionExchangeCommandEx class.
    //-----------------------------------------------------------------------------
    class ConnectionExchangeCommandEx : public QUndoCommand
    {
    public:
        /*!
         *  Constructor.
         *
         *      @param [in] conn         The connection.
         *      @param [in] oldEndpoint  The old endpoint from which to disconnect the connection.
         *      @param [in] newEndpoint  The new endpoint to which to connect the connection.
         *      @param [in] parent       The parent command.
         */
        ConnectionExchangeCommandEx(GraphicsConnectionEx* connection, ConnectionEndpointEx* oldEndpoint,
            ConnectionEndpointEx* newEndpoint, QUndoCommand* parent = 0);

        /*!
         *  Destructor.
         */
        ~ConnectionExchangeCommandEx();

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
        ConnectionExchangeCommandEx(ConnectionExchangeCommandEx const& rhs);
        ConnectionExchangeCommandEx& operator=(ConnectionExchangeCommandEx const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The connection.
        GraphicsConnectionEx* connectionItem_;

        //! The old endpoint.
        ConnectionEndpointEx* oldEndpoint_;

        //! The new endpoint.
        ConnectionEndpointEx* newEndpoint_;
    };

    //-----------------------------------------------------------------------------
    //! ConnectionToggleOffPageCommandEx class.
    //-----------------------------------------------------------------------------
    class ConnectionToggleOffPageCommandEx : public QUndoCommand
    {
    public:
        /*!
         *  Constructor.
         *
         *      @param [in] conn    The interconnection to delete.
         */
        ConnectionToggleOffPageCommandEx(GraphicsConnectionEx* conn, QUndoCommand* parent = 0);

        /*!
         *  Destructor.
         */
        ~ConnectionToggleOffPageCommandEx();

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
        ConnectionToggleOffPageCommandEx(ConnectionToggleOffPageCommandEx const& rhs);
        ConnectionToggleOffPageCommandEx& operator=(ConnectionToggleOffPageCommandEx const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The interconnection.
        GraphicsConnectionEx* conn_;
    };
}



