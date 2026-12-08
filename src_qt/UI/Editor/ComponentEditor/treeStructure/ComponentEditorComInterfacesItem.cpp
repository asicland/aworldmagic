#include <Global/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ComponentEditorComInterfacesItem.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 09.05.2012
//
// Description:
// The COM interfaces-item in the component editor's navigation tree.
//-----------------------------------------------------------------------------

#include "ComponentEditorComInterfacesItem.h"

#include "ComponentEditorComInterfaceItem.h"

#include <IPXACTModels/Component/Component.h>

#include <UI/Editor/ComponentEditor/software/comInterface/cominterfaceseditor.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorComInterfacesItem::ComponentEditorComInterfacesItem()
    //-----------------------------------------------------------------------------
    ComponentEditorComInterfacesItem::ComponentEditorComInterfacesItem(ComponentEditorTreeModel* model, 
    LibraryInterface* libHandler,
    QSharedPointer<Component> component,
    ComponentEditorItem* parent):
    ComponentEditorItem(model, libHandler, component, parent)
    {
        foreach (QSharedPointer<ComInterface> comInterface, component->getComInterfaces())
        {
            QSharedPointer<ComponentEditorComInterfaceItem> interfaceItem(new ComponentEditorComInterfaceItem(
                comInterface, model, libHandler, component, this));
            childItems_.append(interfaceItem);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorComInterfacesItem::~ComponentEditorComInterfacesItem()
    //-----------------------------------------------------------------------------
    ComponentEditorComInterfacesItem::~ComponentEditorComInterfacesItem()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorComInterfacesItem::getFont()
    //-----------------------------------------------------------------------------
    QFont ComponentEditorComInterfacesItem::getFont() const
    {
        QFont font(ComponentEditorItem::getFont());
        font.setBold(!component_->getComInterfaces().isEmpty());
        return font;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorComInterfacesItem::text()
    //-----------------------------------------------------------------------------
    QString ComponentEditorComInterfacesItem::text() const
    {
        return tr("COM interfaces");
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorComInterfacesItem::editor()
    //-----------------------------------------------------------------------------
    ItemEditor* ComponentEditorComInterfacesItem::editor()
    {
        if (!editor_)
        {
            editor_ = new ComInterfacesEditor(libHandler_, component_);
            editor_->setProtection(locked_);
            // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM slot.
            connect(editor_, &ComInterfacesEditor::contentChanged, this, &ComponentEditorItem::slotEditorChanged, Qt::UniqueConnection);
            // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM slot.
            connect(editor_, &ComInterfacesEditor::childAdded, this, &ComponentEditorItem::slotAddChild, Qt::UniqueConnection);
            // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM slot.
            connect(editor_, &ComInterfacesEditor::childRemoved, this, &ComponentEditorItem::slotRemoveChild, Qt::UniqueConnection);
        }
        return editor_;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorComInterfacesItem::getTooltip()
    //-----------------------------------------------------------------------------
    QString ComponentEditorComInterfacesItem::getTooltip() const
    {
        return tr("Contains the COM interfaces of a component");
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorComInterfacesItem::createChild()
    //-----------------------------------------------------------------------------
    void ComponentEditorComInterfacesItem::createChild(int index)
    {
        QSharedPointer<ComponentEditorComInterfaceItem> interfaceItem(new ComponentEditorComInterfaceItem(
            component_->getComInterfaces().at(index), model_, libHandler_, component_, this));
        interfaceItem->setLocked(locked_);
        childItems_.insert(index, interfaceItem);
    }

}; // end of 'namespace AL_UI'
