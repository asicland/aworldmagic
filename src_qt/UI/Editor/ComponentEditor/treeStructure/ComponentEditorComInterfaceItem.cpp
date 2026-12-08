#include <Global/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ComponentEditorComInterfaceItem.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 16.5.2012
//
// Description:
// The item for a single COM interface in component editor's navigation tree.
//-----------------------------------------------------------------------------

#include "ComponentEditorComInterfaceItem.h"

#include <KactusAPI/LibraryInterface.h>

#include <IPXACTModels/kactusExtensions/ComInterface.h>

#include <UI/Editor/ComponentEditor/software/comInterface/ComInterfaceEditor.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorComInterfaceItem::ComponentEditorComInterfaceItem()
    //-----------------------------------------------------------------------------
    ComponentEditorComInterfaceItem::ComponentEditorComInterfaceItem(QSharedPointer<ComInterface> comInterface,
    ComponentEditorTreeModel* model, LibraryInterface* libHandler,
    QSharedPointer<Component> component, ComponentEditorItem* parent):
    ComponentEditorItem(model, libHandler, component, parent),
    interface_(comInterface),
    editAction_(new QAction(tr("Edit"), this))
    {
        connect(editAction_, SIGNAL(triggered(bool)), this, SLOT(openItem()), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorComInterfaceItem::~ComponentEditorComInterfaceItem()
    //-----------------------------------------------------------------------------
    ComponentEditorComInterfaceItem::~ComponentEditorComInterfaceItem()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorComInterfaceItem::text()
    //-----------------------------------------------------------------------------
    QString ComponentEditorComInterfaceItem::text() const
    {
        return interface_->name();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorComInterfaceItem::isValid()
    //-----------------------------------------------------------------------------
    bool ComponentEditorComInterfaceItem::isValid() const
    {
        // check that the COM interface is valid
        if (!interface_->isValid()) 
        {
            return false;
        }

        // check that if there is a COM definition it is found
        else if (interface_->getComType().isValid())
        {
            if (!libHandler_->contains(interface_->getComType()))
            {
                return false;
            }
        }

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorComInterfaceItem::editor()
    //-----------------------------------------------------------------------------
    ItemEditor* ComponentEditorComInterfaceItem::editor()
    {
        if (!editor_)
        {
            editor_ = new ComInterfaceEditor(libHandler_, component_, interface_);
            editor_->setProtection(locked_);
            // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM slot.
            connect(editor_, &ComInterfaceEditor::contentChanged, this, &ComponentEditorItem::slotEditorChanged, Qt::UniqueConnection);
        }
        return editor_;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorComInterfaceItem::getTooltip()
    //-----------------------------------------------------------------------------
    QString ComponentEditorComInterfaceItem::getTooltip() const
    {
        return tr("Specifies a virtual communication interface for the component");
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorComInterfaceItem::canBeOpened()
    //-----------------------------------------------------------------------------
    bool ComponentEditorComInterfaceItem::canBeOpened() const
    {
        return interface_->getComType().isValid() && libHandler_->contains(interface_->getComType());
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorComInterfaceItem::actions()
    //-----------------------------------------------------------------------------
    QList<QAction*> ComponentEditorComInterfaceItem::actions() const
    {
        QList<QAction*> actionList;
        actionList.append(editAction_);

        return actionList;   
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorComInterfaceItem::openItem()
    //-----------------------------------------------------------------------------
    void ComponentEditorComInterfaceItem::openItem() 
    {
        VLNV comdefVLNV = interface_->getComType();
        emit openComDefinition(comdefVLNV);
    }

}; // end of 'namespace AL_UI'
