//-----------------------------------------------------------------------------
// File: HWComponentAddCommandEx.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 18.04.2016
//
// Description:
// Undo add command for component items in HW design.
//-----------------------------------------------------------------------------

#pragma once



#include <UI/BuildOptionsH.h>

#include <QGraphicsScene>
#include <QObject>
#include <QSharedPointer>
#include <QString>
#include <QUndoCommand>



class Design;



namespace AL_UI
{
    class ComponentItemEx;
    class DesignDiagramEx;
    class IGraphicsItemStack;

    //-----------------------------------------------------------------------------
    //! Undo add command for component items in HW design.
    //-----------------------------------------------------------------------------
    class HWComponentAddCommandEx : public QObject, public QUndoCommand
    {
        Q_OBJECT

    public:

        /*!
         *  Constructor.
         *
         *      @param [in] diagram     Diagram containing the scene of the component item.
         *      @param [in] stack       The stack to which to add the item.
         *      @param [in] item        The item to add.
         *      @param [in] parent      The parent command.
         */
        HWComponentAddCommandEx(DesignDiagramEx* diagram, IGraphicsItemStack* stack, ComponentItemEx* item,
            QUndoCommand* parent = 0);

        /*!
         *  Destructor.
         */
        ~HWComponentAddCommandEx();

        /*!
         *  Undoes the command.
         */
        virtual void undo();

        /*!
         *  Redoes the command.
         */
        virtual void redo();

    signals:

        //! Emitted when a new component is instantiated to the design.
        void componentInstantiated(ComponentItemEx*);

        //! Emitted when a component instance is removed from the design.
        void componentInstanceRemoved(ComponentItemEx*);

    private:

        // Disable copying.
        HWComponentAddCommandEx(HWComponentAddCommandEx const& rhs);
        HWComponentAddCommandEx& operator=(HWComponentAddCommandEx const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The design containing the hw component item.
        QSharedPointer<AL_IPXACTModels::Design> containingDesign_;

        //! The graphics item.
        ComponentItemEx* item_;

        //! The item's parent column.
        IGraphicsItemStack* stack_;

        //! Boolean flag for indicating if the component should be deleted in the destructor.
        bool del_;

        //! Diagram containing the scene of the component item.
        DesignDiagramEx* diagram_;
    };
}



