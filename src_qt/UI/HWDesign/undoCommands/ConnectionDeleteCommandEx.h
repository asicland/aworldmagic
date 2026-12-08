//-----------------------------------------------------------------------------
// File: ConnectionDeleteCommandEx.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 30.09.2015
//
// Description:
// Undo command for removing a connection in design diagram.
//-----------------------------------------------------------------------------

#pragma once



#include <UI/BuildOptionsH.h>

#include <IPXACTModels/generaldeclarations.h>

#include <QObject>
#include <QSharedPointer>
#include <QUndoCommand>



class PortMap;



namespace AL_UI
{
    class DesignDiagramEx;
    class HWConnectionEx;

    //-----------------------------------------------------------------------------
    //! Undo command for removing a connection in design diagram.
    //-----------------------------------------------------------------------------
    class ConnectionDeleteCommandEx : public QUndoCommand
    {
    public:

        /*!
         *  The constructor.
         *
         *      @param [in] diagram     The diagram containing the connection item.
         *      @param [in] connection  The connection to remove.
         *      @param [in] parent      The parent command.
         */
        ConnectionDeleteCommandEx(DesignDiagramEx* diagram, HWConnectionEx* connection, QUndoCommand* parent = 0);

        /*!
         *  Destructor.
         */
        ~ConnectionDeleteCommandEx();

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
        ConnectionDeleteCommandEx(ConnectionDeleteCommandEx const& rhs);
        ConnectionDeleteCommandEx& operator=(ConnectionDeleteCommandEx const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The interconnection.
        HWConnectionEx* connection_;

        //! The graphics scene.
        DesignDiagramEx* diagram_;

        //! Boolean flag for indicating if the connection should be deleted in the destructor.
        bool del_;
    };
}



