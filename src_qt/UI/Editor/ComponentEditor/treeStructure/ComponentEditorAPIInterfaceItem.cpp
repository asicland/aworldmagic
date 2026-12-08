#include <Global/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ComponentEditorAPIInterfaceItem.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 24.05.2012
//
// Description:
// The item for single API-interface in component editor's navigation tree.
//-----------------------------------------------------------------------------

#include "ComponentEditorAPIInterfaceItem.h"

#include <KactusAPI/LibraryInterface.h>

#include <UI/Editor/ComponentEditor/software/apiInterface/ApiInterfaceEditor.h>

#include <IPXACTModels/kactusExtensions/ApiInterface.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorAPIInterfaceItem::ComponentEditorAPIInterfaceItem()
    //-----------------------------------------------------------------------------
    ComponentEditorAPIInterfaceItem::ComponentEditorAPIInterfaceItem(
    QSharedPointer<ApiInterface> APIInterface,
    ComponentEditorTreeModel* model,
    LibraryInterface* libHandler,
    QSharedPointer<Component> component,
    ComponentEditorItem* parent):
    ComponentEditorItem(model, libHandler, component, parent),
    apiIf_(APIInterface)
    {
        Q_ASSERT(apiIf_);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorAPIInterfaceItem::~ComponentEditorAPIInterfaceItem()
    //-----------------------------------------------------------------------------
    ComponentEditorAPIInterfaceItem::~ComponentEditorAPIInterfaceItem()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorAPIInterfaceItem::getTooltip()
    //-----------------------------------------------------------------------------
    QString ComponentEditorAPIInterfaceItem::getTooltip() const
    {
        return tr("Contains the details of an API interface in the component");
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorAPIInterfaceItem::text()
    //-----------------------------------------------------------------------------
    QString ComponentEditorAPIInterfaceItem::text() const
    {
        return apiIf_->name();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorAPIInterfaceItem::isValid()
    //-----------------------------------------------------------------------------
    bool ComponentEditorAPIInterfaceItem::isValid() const
    {
        // check that the API interface is valid
        if (!apiIf_->isValid())
        {
            return false;
        }

        // check that if API definition is specified it must exist
        if (apiIf_->getApiType().isValid() && !libHandler_->contains(apiIf_->getApiType()))
        {
            return false;
        }

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorAPIInterfaceItem::editor()
    //-----------------------------------------------------------------------------
    ItemEditor* ComponentEditorAPIInterfaceItem::editor()
    {
        if (!editor_)
        {
            editor_ = new ApiInterfaceEditor(libHandler_, component_, apiIf_, NULL);
            editor_->setProtection(locked_);

            // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM slot.
            connect(editor_, &ApiInterfaceEditor::contentChanged, this, &ComponentEditorItem::slotEditorChanged, Qt::UniqueConnection);
        }

        return editor_;
    }

}; // end of 'namespace AL_UI'
