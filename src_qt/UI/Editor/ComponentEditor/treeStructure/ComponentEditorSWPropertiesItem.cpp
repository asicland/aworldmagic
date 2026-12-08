#include <Global/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ComponentEditorSWPropertiesItem.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 24.5.2012
//
// Description:
// The Software Properties-item in the component editor's navigation tree.
//-----------------------------------------------------------------------------

#include "ComponentEditorSWPropertiesItem.h"

#include <IPXACTModels/Component/Component.h>

#include <UI/Editor/ComponentEditor/software/SWPropertiesEditor.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorSWPropertiesItem::ComponentEditorSWPropertiesItem()
    //-----------------------------------------------------------------------------
    ComponentEditorSWPropertiesItem::ComponentEditorSWPropertiesItem(ComponentEditorTreeModel* model,
    LibraryInterface* libHandler,
    QSharedPointer<Component> component,
    ComponentEditorItem* parent):
    ComponentEditorItem(model, libHandler, component, parent)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorSWPropertiesItem::~ComponentEditorSWPropertiesItem()
    //-----------------------------------------------------------------------------
    ComponentEditorSWPropertiesItem::~ComponentEditorSWPropertiesItem()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorSWPropertiesItem::getFont()
    //-----------------------------------------------------------------------------
    QFont ComponentEditorSWPropertiesItem::getFont() const
    {
        QFont font(ComponentEditorItem::getFont());
        font.setBold(!component_->getSWProperties()->isEmpty());
        return font;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorSWPropertiesItem::getTooltip()
    //-----------------------------------------------------------------------------
    QString ComponentEditorSWPropertiesItem::getTooltip() const
    {
        return tr("Contains the software properties of the component");
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorSWPropertiesItem::text()
    //-----------------------------------------------------------------------------
    QString ComponentEditorSWPropertiesItem::text() const
    {
        return tr("Software properties");
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorSWPropertiesItem::isValid()
    //-----------------------------------------------------------------------------
    bool ComponentEditorSWPropertiesItem::isValid() const
    {
        foreach (QSharedPointer<ComProperty> property, *component_->getSWProperties())
        {
            if (!property->validate())
            {
                return false;
            }
        }
        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorSWPropertiesItem::editor()
    //-----------------------------------------------------------------------------
    ItemEditor* ComponentEditorSWPropertiesItem::editor()
    {
        if (!editor_)
        {
            editor_ = new SWPropertiesEditor(component_, libHandler_);
            editor_->setProtection(locked_);
            // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM slot.
            connect(editor_, &SWPropertiesEditor::contentChanged, this, &ComponentEditorItem::slotEditorChanged, Qt::UniqueConnection);
        }
        return editor_;
    }

}; // end of 'namespace AL_UI'
