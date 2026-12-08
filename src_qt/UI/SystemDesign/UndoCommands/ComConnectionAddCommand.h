//-----------------------------------------------------------------------------
// File: ComConnectionAddCommand.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 15.02.2016
//
// Description:
// Undo add commands for COM connections.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>


namespace AL_UI
{
    class ConnectionEndpoint;
    class ComGraphicsConnection;

    //-----------------------------------------------------------------------------
    //! Undo add commands for COM connections.
    //-----------------------------------------------------------------------------
    class ComConnectionAddCommand : public QUndoCommand
    {
    public:

        /*!
         *  Constructor.
         *
         *      @param [in] scene               The scene.
         *      @param [in] connection          The connection to add.
         *      @param [in] containingDesign    The design containing the connection.
         *      @param [in] parent              The parent command.
         */
        ComConnectionAddCommand(QGraphicsScene* scene, ComGraphicsConnection* connection,
            QSharedPointer<AL_IPXACTModels::Design> containingDesign, QUndoCommand* parent = 0);

        /*!
         *  Destructor.
         */
        ~ComConnectionAddCommand();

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
        ComConnectionAddCommand(ComConnectionAddCommand const& rhs);
        ComConnectionAddCommand& operator=(ComConnectionAddCommand const& rhs);

        /*!
         *  Change the port item status from API interface to COM interface.
         *
         *      @param [in] endPoint    The selected port item.
         */
        void changePortItemFromApiToCom(ConnectionEndpoint* endPoint);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The COM connection.
        ComGraphicsConnection* connection_;

        //! The graphics scene.
        QGraphicsScene* scene_;

        //! Boolean flag for indicating if the connection should be deleted in the destructor.
        bool del_;

        //! The design containing the interconnection.
        QSharedPointer<AL_IPXACTModels::Design> containingDesign_;
    };

    //-----------------------------------------------------------------------------

}; // end of 'namespace AL_UI'

