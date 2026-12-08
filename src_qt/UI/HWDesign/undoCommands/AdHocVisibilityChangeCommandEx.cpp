//-----------------------------------------------------------------------------
// File: AdHocVisibilityChangeCommandEx.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 30.09.2015
//
// Description:
// Undo command for changing port adhoc visibility in design diagram.
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>

#include <UI/HWDesign/undoCommands/AdHocVisibilityChangeCommandEx.h>

#include <UI/Common/DesignDiagramEx.h>

#include <UI/Common/graphicsItems/GraphicsColumn.h>

#include <UI/HWDesign/AdHocConnectionItemEx.h>
#include <UI/HWDesign/AdHocEnabledEx.h>
#include <UI/HWDesign/AdHocItemEx.h>
#include <UI/HWDesign/HWComponentItemEx.h>
#include <UI/HWDesign/HWConnectionEndPointEx.h>
#include <UI/HWDesign/TopIoItemEx.h>

#include <UI/HWDesign/undoCommands/AdHocConnectionDeleteCommandEx.h>



namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: AdHocVisibilityChangeCommandEx::AdHocVisibilityChangeCommandEx()
    //-----------------------------------------------------------------------------
    AdHocVisibilityChangeCommandEx::AdHocVisibilityChangeCommandEx(AdHocEnabledEx* dataSource, QString const& portName,
        bool newVisibility, QUndoCommand* parent) :
        QUndoCommand(parent),
        dataSource_(dataSource),
        portName_(portName),
        pos_(),
        newVisibility_(newVisibility),
        adhocPort_()
    {
        HWConnectionEndPointEx* port = dataSource_->getDiagramAdHocPort(portName);

        if (port)
        {
            adhocPort_ = dynamic_cast<AdHocItemEx*>(port);

            if (!newVisibility_ && adhocPort_)
            {
                pos_ = port->scenePos();

                foreach(GraphicsConnectionEx * connection, adhocPort_->getConnections())
                {
                    createConnectionDeleteCommand(connection);
                }

                foreach(GraphicsConnectionEx * connection, adhocPort_->getOffPageConnector()->getConnections())
                {
                    createConnectionDeleteCommand(connection);
                }
            }
        }
        else
        {
            adhocPort_ = dataSource_->createAdhocItem(portName);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocVisibilityChangeCommandEx::createConnectionDeleteCommand()
    //-----------------------------------------------------------------------------
    void AdHocVisibilityChangeCommandEx::createConnectionDeleteCommand(GraphicsConnectionEx* connection)
    {
        DesignDiagramEx* adHocDiagram = dynamic_cast<DesignDiagramEx*>(dataSource_);
        if (adHocDiagram)
        {
            AdHocConnectionItemEx* adHocConnection = dynamic_cast<AdHocConnectionItemEx*>(connection);
            if (adHocConnection)
            {
                new AdHocConnectionDeleteCommandEx(adHocDiagram, adHocConnection, this);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocVisibilityChangeCommandEx::~AdHocVisibilityChangeCommandEx()
    //-----------------------------------------------------------------------------
    AdHocVisibilityChangeCommandEx::~AdHocVisibilityChangeCommandEx()
    {

    }

    // Changed: 22.10.2026 — Top I/O parents are laid out by showAdhocPort(). Do not
    // static_cast that parent to GraphicsColumn or overwrite the layout position.
    //-----------------------------------------------------------------------------
    // Function: AdHocVisibilityChangeCommandEx::undo()
    //-----------------------------------------------------------------------------
    void AdHocVisibilityChangeCommandEx::undo()
    {
        dataSource_->changeAdhocVisibility(adhocPort_, !newVisibility_);

        changePortItemVisibility(!newVisibility_);

        if (!newVisibility_)
        {
            QGraphicsItem* parentItem = adhocPort_->parentItem();
            // Top I/O lays the port out itself. Added: 22.10.2026
            const bool parentIsTopIo = dynamic_cast<TopIoItemEx*>(parentItem) != 0;

            if (parentItem != 0 && !parentIsTopIo)
            {
                adhocPort_->setPos(parentItem->mapFromScene(pos_));
            }

            if (adhocPort_->type() == GFX_TYPE_DIAGRAM_ADHOC_INTERFACE)
            {
                GraphicsColumn* column = dynamic_cast<GraphicsColumn*>(parentItem);
                if (column)
                {
                    column->onMoveItem(adhocPort_);
                }
            }
            else if (adhocPort_->type() == GFX_TYPE_DIAGRAM_ADHOC_PORT)
            {
                HWComponentItemEx* componentItem = dynamic_cast<HWComponentItemEx*>(parentItem);
                if (componentItem)
                {
                    componentItem->onMovePort(adhocPort_);
                }
            }
        }

        // Execute child commands.
        QUndoCommand::undo();
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocVisibilityChangeCommandEx::redo()
    //-----------------------------------------------------------------------------
    void AdHocVisibilityChangeCommandEx::redo()
    {
        // Execute child commands.
        QUndoCommand::redo();

        dataSource_->changeAdhocVisibility(adhocPort_, newVisibility_);

        changePortItemVisibility(newVisibility_);
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocVisibilityChangeCommandEx::changePortItemVisibility()
    //-----------------------------------------------------------------------------
    void AdHocVisibilityChangeCommandEx::changePortItemVisibility(bool currentVisibility)
    {
        if (currentVisibility)
        {
            adhocPort_->show();
        }
        else
        {
            adhocPort_->hide();
        }
    }
}