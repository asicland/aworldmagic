//-----------------------------------------------------------------------------
// File: ComConnectionExchangeCommand.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 02.03.2016
//
// Description:
// Undo command for exchanging COM connections.
//-----------------------------------------------------------------------------

#pragma once





class HierInterface;

namespace AL_UI
{
    class ConnectionEndpoint;
    class ComGraphicsConnection;

    //-----------------------------------------------------------------------------
    //! Undo command for exchanging COM connections.
    //-----------------------------------------------------------------------------
    class ComConnectionExchangeCommand : public QUndoCommand
    {
    public:

        /*!
         *  Constructor.
         *
         *      @param [in] connection      The selected COM graphics connection.
         *      @param [in] oldEndpoint     The old endpoint from which to disconnect the connection.
         *      @param [in] newEndpoint     The new endpoint to which to connect the connection.
         *      @param [in] parent          The parent command.
         */
        ComConnectionExchangeCommand(ComGraphicsConnection* connection, ConnectionEndpoint* oldEndpoint,
            ConnectionEndpoint* newEndpoint, QUndoCommand* parent = 0);

        /*!
         *  Destructor.
         */
        ~ComConnectionExchangeCommand();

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
        ComConnectionExchangeCommand(ComConnectionExchangeCommand const& rhs);
        ComConnectionExchangeCommand& operator=(ComConnectionExchangeCommand const& rhs);

        /*!
         *  Create interfaces for the exchanged connection.
         */
        void createExchangedInterfaces();

        /*!
         *  Create an interface from the selected connection end point.
         *
         *      @param [in] endPoint    The selected connection end point.
         *
         *      @return The created interface.
         */
        QSharedPointer<AL_IPXACTModels::HierInterface> createConnectionInterface(ConnectionEndpoint* endPoint);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The COM graphics connection.
        ComGraphicsConnection* connection_;

        //! The old endpoint.
        ConnectionEndpoint* oldEndpoint_;

        //! The new endpoint.
        ConnectionEndpoint* newEndpoint_;

        //! The old interface.
        QSharedPointer<AL_IPXACTModels::HierInterface> oldInterface_;

        //! The new interface.
        QSharedPointer<AL_IPXACTModels::HierInterface> newInterface_;
    };
    //-----------------------------------------------------------------------------

}; // end of 'namespace AL_UI'

