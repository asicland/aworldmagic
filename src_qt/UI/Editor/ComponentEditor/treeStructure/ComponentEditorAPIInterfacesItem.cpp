#include <Global/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ComponentEditorAPIInterfacesItem.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 24.5.2012
//
// Description:
// The API interfaces-item in the component editor's navigation tree.
//-----------------------------------------------------------------------------

#include "ComponentEditorAPIInterfacesItem.h"
#include "ComponentEditorAPIInterfaceItem.h"

#include <IPXACTModels/Component/Component.h>

#include <UI/Editor/ComponentEditor/software/apiInterface/apiinterfaceseditor.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorAPIInterfacesItem::ComponentEditorAPIInterfacesItem()
    //-----------------------------------------------------------------------------
    ComponentEditorAPIInterfacesItem::ComponentEditorAPIInterfacesItem(
	ComponentEditorTreeModel* model,
	LibraryInterface* libHandler,
	QSharedPointer<Component> component,
	ComponentEditorItem* parent):
    ComponentEditorItem(model, libHandler, component, parent),
    apiInterfaces_(component->getApiInterfaces())
    {
        foreach (QSharedPointer<ApiInterface> apiInterface, apiInterfaces_)
        {
            QSharedPointer<ComponentEditorAPIInterfaceItem> apiItem(
                new ComponentEditorAPIInterfaceItem(apiInterface, model, libHandler, component, this));
            childItems_.append(apiItem);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorAPIInterfacesItem::~ComponentEditorAPIInterfacesItem()
    //-----------------------------------------------------------------------------
    ComponentEditorAPIInterfacesItem::~ComponentEditorAPIInterfacesItem()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorAPIInterfacesItem::getFont()
    //-----------------------------------------------------------------------------
    QFont ComponentEditorAPIInterfacesItem::getFont() const
    {
        QFont font(ComponentEditorItem::getFont());
        font.setBold(!apiInterfaces_.empty());
        return font;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorAPIInterfacesItem::getTooltip()
    //-----------------------------------------------------------------------------
    QString ComponentEditorAPIInterfacesItem::getTooltip() const
    {
        return tr("Contains the API interfaces of the component");
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorAPIInterfacesItem::text()
    //-----------------------------------------------------------------------------
    QString ComponentEditorAPIInterfacesItem::text() const
    {
        return tr("API interfaces");
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorAPIInterfacesItem::editor()
    //-----------------------------------------------------------------------------
    ItemEditor* ComponentEditorAPIInterfacesItem::editor()
    {
        if (!editor_)
        {
            editor_ = new ApiInterfacesEditor(component_, libHandler_);
            editor_->setProtection(locked_);

            // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM slot.
            connect(editor_, &ApiInterfacesEditor::contentChanged, this, &ComponentEditorItem::slotEditorChanged, Qt::UniqueConnection);
            // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM slot.
            connect(editor_, &ApiInterfacesEditor::childAdded, this, &ComponentEditorItem::slotAddChild, Qt::UniqueConnection);
            // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM slot.
            connect(editor_, &ApiInterfacesEditor::childRemoved, this, &ComponentEditorItem::slotRemoveChild, Qt::UniqueConnection);
        }
        return editor_;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorAPIInterfacesItem::createChild()
    //-----------------------------------------------------------------------------
    void ComponentEditorAPIInterfacesItem::createChild(int index)
    {
        QSharedPointer<ComponentEditorAPIInterfaceItem> apiItem(
            new ComponentEditorAPIInterfaceItem(component_->getApiInterfaces().at(index),
            model_, libHandler_, component_, this));
        apiItem->setLocked(locked_);

        childItems_.insert(index, apiItem);
    }

}; // end of 'namespace AL_UI'
