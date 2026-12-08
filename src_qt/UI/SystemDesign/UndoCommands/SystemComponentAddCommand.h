//-----------------------------------------------------------------------------
// File: SystemComponentAddCommand.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 22.02.2016
//
// Description:
// Undo add command for component items in system designs.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>

namespace AL_UI
{
    class IGraphicsItemStack;
    class SystemComponentItem;
    class DesignDiagram;
    class ComponentItem;

    //-----------------------------------------------------------------------------
    //! Undo add command for component items in system designs.
    //-----------------------------------------------------------------------------
    class SystemComponentAddCommand: public QObject, public QUndoCommand
    {
	    Q_OBJECT

    public:
        /*!
         *  Constructor.
         *
         *      @param [in] stack       The graphics item stack to which to add the item.
         *      @param [in] item        The graphics item to add.
         *      @param [in] diagram     Diagram containing the scene of the item.
         *      @param [in] parent      The parent command.
         */
        SystemComponentAddCommand(IGraphicsItemStack* stack, QGraphicsItem* item, DesignDiagram* diagram,
            QUndoCommand* parent = 0);

        /*!
         *  Destructor.
         */
        ~SystemComponentAddCommand();

        /*!
         *  Undoes the command.
         */
        virtual void undo();

        /*!
         *  Redoes the command.
         */
        virtual void redo();

    signals:

	    //! Signaled when the component is instantiated to the design.
	    void componentInstantiated(ComponentItem* comp);

	    //! Signaled when the component instance is removed from the design.
	    void componentInstanceRemoved(ComponentItem* comp);

    private:
        // Disable copying.
        SystemComponentAddCommand(SystemComponentAddCommand const& rhs);
        SystemComponentAddCommand& operator=(SystemComponentAddCommand const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The graphics item.
        QGraphicsItem* item_;

        //! The item's parent component stack.
        IGraphicsItemStack* stack_;

        //! Boolean flag for indicating if the component should be deleted in the destructor.
        bool del_;

        //! The uuID of the containing HW component instance.
        QString newHwComponentId_;

        //! The design containing the system component item.
        QSharedPointer<AL_IPXACTModels::Design> containingDesign_;

        //! Diagram containing the scene of the item.
        DesignDiagram* diagram_;
    };

    //-----------------------------------------------------------------------------

}; // end of 'namespace AL_UI'

