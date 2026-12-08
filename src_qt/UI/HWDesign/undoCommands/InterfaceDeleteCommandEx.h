//-----------------------------------------------------------------------------
// File: InterfaceDeleteCommandEx.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 30.09.2015
//
// Description:
// Undo command for removing top interface item in design diagram.
//-----------------------------------------------------------------------------

#pragma once



#include <UI/BuildOptionsH.h>

#include <IPXACTModels/generaldeclarations.h>

//#include <IPXACTModels/common/VLNV.h>

#include <QObject>
#include <QUndoCommand>



class AbstractionType;
class BusInterface;
class Port;
class PortMap;
class VLNV;



namespace AL_UI
{
    class DesignDiagramEx;
    class GraphicsColumn;
    class HierarchicalBusInterfaceItemEx;
    class TopIoItemEx;

    //-----------------------------------------------------------------------------
    //! Undo command for removing top interface item in design diagram.
    //-----------------------------------------------------------------------------
    class InterfaceDeleteCommandEx : public QObject, public QUndoCommand
    {
        Q_OBJECT

    public:
        /*!
         *  Constructor.
         *
         *      @param [in] interface    The interface to delete.
         *      @param [in] removePorts  If true, the ports that are part of the interface are also removed.
         */
        InterfaceDeleteCommandEx(DesignDiagramEx* diagram, HierarchicalBusInterfaceItemEx* interface, bool removePorts,
            QUndoCommand* parent = 0);

        /*!
         *  Destructor.
         */
        ~InterfaceDeleteCommandEx();

        /*!
         *  Undoes the command.
         */
        virtual void undo();

        /*!
         *  Redoes the command.
         */
        virtual void redo();

    signals:

        //! Emitted when the interface is deleted.
        void interfaceDeleted();

    private:
        //! Disable copying.
        InterfaceDeleteCommandEx(InterfaceDeleteCommandEx const& rhs);
        InterfaceDeleteCommandEx& operator=(InterfaceDeleteCommandEx const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The diagram interface.
        HierarchicalBusInterfaceItemEx* interface_;

        //! The bus interface.
        QSharedPointer<AL_IPXACTModels::BusInterface> busIf_;

        //! Top I/O parent when the interface is not on a column. Added: 24.10.2026
        TopIoItemEx* _TopIoParent;

        //! Column parent when the interface is not on Top I/O. Added: 24.10.2026
        GraphicsColumn* _ColumnParent;

        //! The graphics scene.
        DesignDiagramEx* diagram_;

        //! Boolean flag for indicating if the connection should be deleted in the destructor.
        bool del_;
    };
}
