//-----------------------------------------------------------------------------
// File: PortPasteCommandEx.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 15.02.2016
//
// Description:
// Paste undo/redo command for interface items in component instances.
//-----------------------------------------------------------------------------



#include <UI/BuildOptionsH.h>

#include <QGraphicsScene>
#include <QUndoCommand>



class Component;



namespace AL_UI
{
    class ActiveBusInterfaceItemEx;
    class DesignDiagramEx;
    class HWComponentItemEx;

    //-----------------------------------------------------------------------------
    //! PortPasteCommandEx class.
    //-----------------------------------------------------------------------------
    class PortPasteCommandEx : public QUndoCommand
    {
    public:
        /*!
         *  Constructor.
         *
         *      Creates the child commands for adding physical ports to the component model.
         *
         *      @param [in] destComponent   The component to which to copy a port.
         *      @param [in] port            The port to paste.
         *      @param [in] diagram         Diagram containing the scene of the port.
         *      @param [in] parent          The parent command.
         */
        PortPasteCommandEx(HWComponentItemEx* destComponent, ActiveBusInterfaceItemEx* port, DesignDiagramEx* diagram,
            QUndoCommand* parent = 0);

        /*!
         *  Destructor.
         */
        ~PortPasteCommandEx();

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
        PortPasteCommandEx(PortPasteCommandEx const& rhs);
        PortPasteCommandEx& operator=(PortPasteCommandEx const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The target item.
        HWComponentItemEx* component_;

        //! The diagram port.
        ActiveBusInterfaceItemEx* port_;

        //! Boolean flag for indicating if the port should be deleted in the destructor.
        bool del_;

        //! Diagram containing the scene of the port.
        DesignDiagramEx* diagram_;
    };
}
