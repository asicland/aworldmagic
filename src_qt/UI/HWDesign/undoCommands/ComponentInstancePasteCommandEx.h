//-----------------------------------------------------------------------------
// File: ComponentInstancePasteCommandEx.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 15.02.2016
//
// Description:
// Undo command for pasting a component instance in a design.
//-----------------------------------------------------------------------------

#pragma once



#include <UI/BuildOptionsH.h>

#include <QUndoCommand>
#include <QSharedPointer>



class Component;
class ComponentInstance;
class Design;



namespace AL_UI
{
    class ComponentItem;
    class DesignDiagramEx;
    class GraphicsColumn;

    //-----------------------------------------------------------------------------
    //! Undo command for pasting a component instance in a design.
    //-----------------------------------------------------------------------------
    class ComponentInstancePasteCommandEx : public QUndoCommand
    {
    public:

        //! The constructor.
        ComponentInstancePasteCommandEx(QSharedPointer<AL_IPXACTModels::Component> component,
            QSharedPointer<AL_IPXACTModels::ComponentInstance> componentInstance, QPointF const& position,
            GraphicsColumn* column, DesignDiagramEx* diagram, QUndoCommand* parent);

        //! The destructor.
        ~ComponentInstancePasteCommandEx();

        virtual void undo();

        virtual void redo();


    private:

        // Disable copying.
        ComponentInstancePasteCommandEx(ComponentInstancePasteCommandEx const& rhs);
        ComponentInstancePasteCommandEx& operator=(ComponentInstancePasteCommandEx const& rhs);

        //! The component instance to add in the design.
        QSharedPointer<AL_IPXACTModels::ComponentInstance> componentInstance_;

        //! The target design.
        QSharedPointer<AL_IPXACTModels::Design> design_;
    };
}



