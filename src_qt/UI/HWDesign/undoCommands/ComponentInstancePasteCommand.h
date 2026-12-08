//-----------------------------------------------------------------------------
// File: ComponentInstancePasteCommand.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 15.02.2016
//
// Description:
// Undo command for pasting a component instance in a design.
//-----------------------------------------------------------------------------

#pragma once



class ComponentInstance;
class Design;

namespace AL_UI
{
    class GraphicsColumn;
    class DesignDiagram;
    class ComponentItem;

    //-----------------------------------------------------------------------------
    //! Undo command for pasting a component instance in a design.
    //-----------------------------------------------------------------------------
    class ComponentInstancePasteCommand : public QUndoCommand
    {
    public:

	    //! The constructor.
        ComponentInstancePasteCommand(QSharedPointer<AL_IPXACTModels::Component> component,
            QSharedPointer<AL_IPXACTModels::ComponentInstance> componentInstance, QPointF const& position, 
            GraphicsColumn* column, DesignDiagram* diagram, QUndoCommand* parent);

	    //! The destructor.
	    ~ComponentInstancePasteCommand();

        virtual void undo();

        virtual void redo();


    private:

	    // Disable copying.
	    ComponentInstancePasteCommand(ComponentInstancePasteCommand const& rhs);
	    ComponentInstancePasteCommand& operator=(ComponentInstancePasteCommand const& rhs);

        //! The component instance to add in the design.
        QSharedPointer<AL_IPXACTModels::ComponentInstance> componentInstance_;

        //! The target design.
        QSharedPointer<AL_IPXACTModels::Design> design_;
    };

}; // end of 'namespace AL_UI'

