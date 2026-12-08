#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ComponentInstancePasteCommand.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 15.02.2016
//
// Description:
// Undo command for pasting a component instance in a design.
//-----------------------------------------------------------------------------

#include "ComponentInstancePasteCommand.h"

#include <UI/Common/graphicsItems/CommonGraphicsUndoCommands.h>
#include <UI/Common/graphicsItems/GraphicsColumn.h>
#include <UI/Common/graphicsItems/GraphicsColumnLayout.h>

#include <UI/Common/DesignDiagram.h>

#include <UI/HWDesign/HWComponentItem.h>
#include <UI/HWDesign/undoCommands/HWComponentAddCommand.h>





namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ComponentInstancePasteCommand::ComponentInstancePasteCommand()
    //-----------------------------------------------------------------------------
    ComponentInstancePasteCommand::ComponentInstancePasteCommand(QSharedPointer<AL_IPXACTModels::Component> component,
        QSharedPointer<AL_IPXACTModels::ComponentInstance> componentInstance, QPointF const& position, GraphicsColumn* column,
        DesignDiagram* diagram, QUndoCommand* parent):
    QUndoCommand(parent),
    componentInstance_(new AL_IPXACTModels::ComponentInstance(*componentInstance)),
    design_(diagram->getDesign())
    {
        // Take a copy of the component in case of a draft.
        QSharedPointer<AL_IPXACTModels::Component> componentCopy = component;
        if (!componentCopy->getVlnv().isValid())
        {
            componentCopy = QSharedPointer<AL_IPXACTModels::Component>(new AL_IPXACTModels::Component(*component));
        }

        QString uniqueInstanceName = diagram->createInstanceName(componentInstance->getInstanceName());
        componentInstance_->setInstanceName(uniqueInstanceName);

        HWComponentItem* componentItem = new HWComponentItem(diagram->getDesignInterface(), diagram->getLibraryInterface(), componentInstance_,
            componentCopy, column);
        componentItem->setPos(position);

        //comp->setBusInterfacePositions(instance.instance->getBusInterfacePositions(), false);
        //comp->setAdHocPortPositions(instance.instance->getAdHocPortPositions());

        GraphicsColumn* targetColumn = column;

        // Check if the column does not accept the given component.
        if (!targetColumn->isItemAllowed(componentItem))
        {
            targetColumn = 0;

            // Find the first column that accepts it.
            foreach (GraphicsColumn* otherColumn, diagram->getLayout()->getColumns())
            {
                if (otherColumn->isItemAllowed(componentItem))
                {
                    targetColumn = otherColumn;
                    break;
                }
            }
        }

        if (targetColumn != 0)
        {
            HWComponentAddCommand* graphicsAddCommand =
                new HWComponentAddCommand(diagram, targetColumn, componentItem, this);

            QObject::connect(graphicsAddCommand, SIGNAL(componentInstantiated(ComponentItem*)),
                diagram, SIGNAL(componentInstantiated(ComponentItem*)), Qt::UniqueConnection);
            QObject::connect(graphicsAddCommand, SIGNAL(componentInstanceRemoved(ComponentItem*)),
                diagram, SIGNAL(componentInstanceRemoved(ComponentItem*)), Qt::UniqueConnection);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentInstancePasteCommand::~ComponentInstancePasteCommand()
    //-----------------------------------------------------------------------------
    ComponentInstancePasteCommand::~ComponentInstancePasteCommand()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ComponentInstancePasteCommand::undo()
    //-----------------------------------------------------------------------------
    void ComponentInstancePasteCommand::undo()
    {
        QUndoCommand::undo();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentInstancePasteCommand::redo()
    //-----------------------------------------------------------------------------
    void ComponentInstancePasteCommand::redo()
    {
        QUndoCommand::redo();
    }

}; // end of 'namespace AL_UI'
