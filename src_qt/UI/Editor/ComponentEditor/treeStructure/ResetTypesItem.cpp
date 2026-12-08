#include <Global/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ResetTypesItem.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 03.01.2019
//
// Description:
// The Reset types-item in the component editor's navigation tree.
//-----------------------------------------------------------------------------

#include "ResetTypesItem.h"

#include <IPXACTModels/Component/Component.h>

#include <UI/Editor/ComponentEditor/resetTypes/ResetTypesEditor.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ResetTypesItem::ResetTypesItem()
    //-----------------------------------------------------------------------------
    ResetTypesItem::ResetTypesItem(ComponentEditorTreeModel* model, LibraryInterface* libHandler,
    QSharedPointer<Component> component, ComponentValidator& validator, ComponentEditorItem* parent):
    ComponentEditorItem(model, libHandler, component, parent),
    componentValidator_(validator)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ResetTypesItem::~ResetTypesItem()
    //-----------------------------------------------------------------------------
    ResetTypesItem::~ResetTypesItem()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ResetTypesItem::getFont()
    //-----------------------------------------------------------------------------
    QFont ResetTypesItem::getFont() const
    {
        QFont font(ComponentEditorItem::getFont());
        font.setBold(!component_->getResetTypes()->isEmpty());
        return font;
    }

    //-----------------------------------------------------------------------------
    // Function: ResetTypesItem::text()
    //-----------------------------------------------------------------------------
    QString ResetTypesItem::text() const
    {
        return tr("Reset types");
    }

    //-----------------------------------------------------------------------------
    // Function: ResetTypesItem::editor()
    //-----------------------------------------------------------------------------
    ItemEditor* ResetTypesItem::editor()
    {
        if (!editor_)
        {
            editor_ = new ResetTypesEditor(component_, libHandler_, componentValidator_);
            editor_->setProtection(locked_);
            // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM slot.
            connect(editor_, &ResetTypesEditor::contentChanged, this, &ComponentEditorItem::slotEditorChanged, Qt::UniqueConnection);
        }

        return editor_;
    }

    //-----------------------------------------------------------------------------
    // Function: ResetTypesItem::getTooltip()
    //-----------------------------------------------------------------------------
    QString ResetTypesItem::getTooltip() const
    {
        return tr("Contains the reset type elements of the component");
    }

    //-----------------------------------------------------------------------------
    // Function: ResetTypesItem::isValid()
    //-----------------------------------------------------------------------------
    bool ResetTypesItem::isValid() const
    {
        return componentValidator_.hasValidResetTypes(component_);
    }

}; // end of 'namespace AL_UI'
