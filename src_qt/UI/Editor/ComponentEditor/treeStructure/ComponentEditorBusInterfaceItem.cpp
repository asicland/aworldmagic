#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ComponentEditorBusInterfaceItem.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 14.05.2012
//
// Description:
// The item for single bus interface in the component editor's navigation tree.
//-----------------------------------------------------------------------------

#include "ComponentEditorBusInterfaceItem.h"










#include <UI/Editor/ComponentEditor/busInterfaces/BusInterfaceEditor.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorBusInterfaceItem::ComponentEditorBusInterfaceItem()
    //-----------------------------------------------------------------------------
    ComponentEditorBusInterfaceItem::ComponentEditorBusInterfaceItem(QSharedPointer<AL_IPXACTModels::BusInterface> busif,
    ComponentEditorTreeModel* model, AL_KactusAPI::LibraryInterface* libHandler, QSharedPointer<AL_IPXACTModels::Component> component,
    QSharedPointer<ReferenceCounter> referenceCounter, QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
    QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter, QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
    QSharedPointer<AL_KactusAPI::Validator::BusInterfaceValidator> validator, AL_KactusAPI::BusInterfaceInterface* busInterface,
    AL_KactusAPI::PortMapInterface* portMapInterface, ComponentEditorItem* parent, QWidget* parentWnd):
    ParameterizableItem(model, libHandler, component, parent),
    busif_(busif),
    parentWnd_(parentWnd),
    editAction_(new QAction(tr("Edit"), this)),
    expressionParser_(expressionParser),
    validator_(validator),
    busInterface_(busInterface),
    portMapInterface_(portMapInterface)
    {
        setParameterFinder(parameterFinder);
        setExpressionFormatter(expressionFormatter);
        setReferenceCounter(referenceCounter);

        connect(editAction_, SIGNAL(triggered(bool)), this, SLOT(openItem()), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorBusInterfaceItem::~ComponentEditorBusInterfaceItem()
    //-----------------------------------------------------------------------------
    ComponentEditorBusInterfaceItem::~ComponentEditorBusInterfaceItem()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorBusInterfaceItem::text()
    //-----------------------------------------------------------------------------
    QString ComponentEditorBusInterfaceItem::text() const
    {
        return busif_->name();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorBusInterfaceItem::isValid()
    //-----------------------------------------------------------------------------
    bool ComponentEditorBusInterfaceItem::isValid() const
    {
        if (!validator_->validate(busif_))
        {
            return false;
        }

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorBusInterfaceItem::editor()
    //-----------------------------------------------------------------------------
    ItemEditor* ComponentEditorBusInterfaceItem::editor()
    {
        if (!editor_)
        {
            editor_ = new BusInterfaceEditor(libHandler_, component_, busif_, parameterFinder_, expressionFormatter_,
                expressionParser_, validator_, busInterface_, portMapInterface_, 0, parentWnd_);
            editor_->setProtection(locked_);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(editor_, &ItemEditor::signalContentChanged, this, &ComponentEditorBusInterfaceItem::slotEditorChanged, Qt::UniqueConnection);
            connect(editor_, SIGNAL(errorMessage(const QString&)),
                this, SIGNAL(errorMessage(const QString&)),Qt::UniqueConnection);

            connectItemEditorToReferenceCounter();

            connectReferenceTree();
        }
        return editor_;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorBusInterfaceItem::getTooltip()
    //-----------------------------------------------------------------------------
    QString ComponentEditorBusInterfaceItem::getTooltip() const
    {
        return tr("Defines properties of a specific interface in a component");
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorBusInterfaceItem::canBeOpened()
    //-----------------------------------------------------------------------------
    bool ComponentEditorBusInterfaceItem::canBeOpened() const
    {
        if (busif_->getBusType().isValid())
        {
            return libHandler_->contains(busif_->getBusType());
        }
        else
        {
            return false;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorBusInterfaceItem::actions()
    //-----------------------------------------------------------------------------
    QList<QAction*> ComponentEditorBusInterfaceItem::actions() const
    {
        QList<QAction*> actionList;
        actionList.append(editAction_);
        
        return actionList;   
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorBusInterfaceItem::openItem()
    //-----------------------------------------------------------------------------
    void ComponentEditorBusInterfaceItem::openItem() 
    {
        VLNV busdefVLNV = busif_->getBusType();

        emit openBus(busdefVLNV);
    }

}; // end of 'namespace AL_UI'
