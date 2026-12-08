//-----------------------------------------------------------------------------
// File: PortDeleteCommandEx.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 30.09.2015
//
// Description:
// Undo command for removing an interface item in design diagram.
//-----------------------------------------------------------------------------

#pragma once



#include <UI/BuildOptionsH.h>

#include <QGraphicsScene>
#include <QObject>
#include <QUndoCommand>



namespace AL_UI
{
    class DesignDiagramEx;
    class HWComponentItemEx;
    class HWConnectionEndPointEx;

    //----------------------------------------------------------------------------
    //! Undo command for removing an interface item in design diagram.
    //-----------------------------------------------------------------------------
    class PortDeleteCommandEx : public QUndoCommand
    {
    public:
        /*!
         *  Constructor.
         *
         *      @param [in] diagram            The design diagram.
         *      @param [in] port               The port to delete.
         *      @param [in] parent             The parent undo command.
         *      @param [in] removeMappedPorts  When true, mapped physical ports are deleted too.
         */
        // Changed: 24.10.2026 — removeMappedPorts keeps physical ports unless the caller confirms.
        PortDeleteCommandEx(DesignDiagramEx* diagram, HWConnectionEndPointEx* port, QUndoCommand* parent = 0,
            bool removeMappedPorts = true);

        /*!
         *  Destructor.
         */
        ~PortDeleteCommandEx();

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
        PortDeleteCommandEx(PortDeleteCommandEx const& rhs);
        PortDeleteCommandEx& operator=(PortDeleteCommandEx const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The diagram port.
        HWConnectionEndPointEx* port_;

        //! The port's parent.
        HWComponentItemEx* componentItem_;

        //! The graphics scene.
        QGraphicsScene* scene_;

        //! Boolean flag for indicating if the port should be deleted in the destructor.
        bool del_;
    };
}
