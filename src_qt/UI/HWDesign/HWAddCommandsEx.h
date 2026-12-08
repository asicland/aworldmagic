//-----------------------------------------------------------------------------
// File: HWAddCommandsEx.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Joni-Matti Maatta
// Date: 3.8.2011
//
// Description:
// Undo add commands for the design diagram.
//-----------------------------------------------------------------------------

#pragma once



#include <UI/BuildOptionsH.h>

#include <IPXACTModels/generaldeclarations.h>

#include <IPXACTModels/common/DirectionTypes.h>

#include <IPXACTModels/Component/PortMap.h>

#include <QUndoCommand>
#include <QGraphicsItem>
#include <QGraphicsScene>
#include <QString>
#include <QObject>



class BusInterface;
class Component;
class ComponentItem;
class Design;
class Port;



namespace AL_UI
{
    class ActiveBusInterfaceItemEx;
    class DesignDiagramEx;
    class GraphicsColumn;
    class GraphicsColumnLayout;
    class HierarchicalBusInterfaceItemEx;
    class HWComponentItemEx;
    class HWConnectionEx;
    class IGraphicsItemStack;

    //-----------------------------------------------------------------------------
    //! PortAddCommandEx class.
    //-----------------------------------------------------------------------------
    class PortAddCommandEx : public QUndoCommand
    {
    public:
        /*!
         *  Constructor.
         *
         *      @param [in] component   The component to which to add a port.
         *      @param [in] pos         The position where to add the port.
         *      @param [in] diagram     Diagram containing the scene of the port.
         *      @param [in] parent      The parent command.
         */
        PortAddCommandEx(HWComponentItemEx* component, QPointF const& pos, DesignDiagramEx* diagram,
            QUndoCommand* parent = 0);

        /*!
         *  Destructor.
         */
        ~PortAddCommandEx();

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
        PortAddCommandEx(PortAddCommandEx const& rhs);
        PortAddCommandEx& operator=(PortAddCommandEx const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The item.
        HWComponentItemEx* component_;

        //! The port position.
        QPointF pos_;

        //! The diagram port.
        ActiveBusInterfaceItemEx* port_;

        //! The graphics scene.
        QGraphicsScene* scene_;

        //! Boolean flag for indicating if the port should be deleted in the destructor.
        bool del_;

        //! Diagram containing the scene of the port.
        DesignDiagramEx* diagram_;
    };

    //-----------------------------------------------------------------------------
    //! ConnectionAddCommandEx class.
    //-----------------------------------------------------------------------------
    class ConnectionAddCommandEx : public QUndoCommand
    {
    public:
        /*!
         *  Constructor.
         *
         *      @param [in] scene           The scene.
         *      @param [in] connectionItem  The interconnection to add.
         *      @param [in] parent          The parent command.
         */
        ConnectionAddCommandEx(QGraphicsScene* scene, HWConnectionEx* connectionItem, QSharedPointer<AL_IPXACTModels::Design> design,
            QUndoCommand* parent = 0);

        /*!
         *  Destructor.
         */
        ~ConnectionAddCommandEx();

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
        ConnectionAddCommandEx(ConnectionAddCommandEx const& rhs);
        ConnectionAddCommandEx& operator=(ConnectionAddCommandEx const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The interconnection.
        HWConnectionEx* connection_;

        QSharedPointer<AL_IPXACTModels::Design> design_;

        //! The graphics scene.
        QGraphicsScene* scene_;

        //! Boolean flag for indicating if the connection should be deleted in the destructor.
        bool del_;
    };

    //-----------------------------------------------------------------------------
    //! BusInterfacePasteCommandEx class.
    //-----------------------------------------------------------------------------
    class BusInterfacePasteCommandEx : public QUndoCommand
    {
    public:
        /*!
         *  Constructor.
         *
         *      Creates the child commands for adding physical ports to the component model.
         *
         *      @param [in] destComponent  The component to which to copy an interface.
         *      @param [in] interface      The interface item to paste.
         *      @param [in] column         The target column.
         *      @param [in] diagram        The target design diagram.
         *      @param [in] parent         The parent command.
         */
        BusInterfacePasteCommandEx(QSharedPointer<AL_IPXACTModels::Component> destComponent, HierarchicalBusInterfaceItemEx* interfaceItem,
            GraphicsColumn* column, DesignDiagramEx* diagram, QUndoCommand* parent = 0);

        /*!
         *  Destructor.
         */
        ~BusInterfacePasteCommandEx();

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
        BusInterfacePasteCommandEx(BusInterfacePasteCommandEx const& rhs);
        BusInterfacePasteCommandEx& operator=(BusInterfacePasteCommandEx const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The component to copy to.
        QSharedPointer<AL_IPXACTModels::Component> destComponent_;

        //! The bus interface to copy.
        QSharedPointer<AL_IPXACTModels::BusInterface> busInterface_;

        //! The interface position.
        QPointF pos_;

        //! The interface item.
        HierarchicalBusInterfaceItemEx* interfaceItem_;

        //! The target column.
        GraphicsColumn* column_;

        //! The target design diagram.
        DesignDiagramEx* diagram_;

        //! If true, the bus interface item is deleted in the destructor.
        bool del_;
    };

    //-----------------------------------------------------------------------------
    //! AddPhysicalPortCommandEx class.
    //-----------------------------------------------------------------------------
    class AddPhysicalPortCommandEx : public QUndoCommand
    {
    public:
        /*!
         *  Constructor.
         *
         *      @param [in] component  The component to which to copy a physical port.
         *      @param [in] port       The port to paste.
         *      @param [in] parent     The parent command.
         */
        AddPhysicalPortCommandEx(QSharedPointer<AL_IPXACTModels::Component>, QSharedPointer<AL_IPXACTModels::Port> port, QUndoCommand* parent = 0);

        /*!
         *  Destructor.
         */
        ~AddPhysicalPortCommandEx();

        // Disable copying.
        AddPhysicalPortCommandEx(AddPhysicalPortCommandEx const& rhs) = delete;
        AddPhysicalPortCommandEx& operator=(AddPhysicalPortCommandEx const& rhs) = delete;

        /*!
         *  Undoes the command.
         */
        virtual void undo();

        /*!
         *  Redoes the command.
         */
        virtual void redo();

    private:

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The target component model.
        QSharedPointer<AL_IPXACTModels::Component> component_;

        //! The port to paste.
        QSharedPointer<AL_IPXACTModels::Port> port_;
    };
}



