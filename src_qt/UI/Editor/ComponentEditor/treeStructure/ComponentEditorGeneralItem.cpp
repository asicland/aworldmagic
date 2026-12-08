#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ComponentEditorTreeModel.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 09.05.2012
//
// Description:
// The general-item in the component editor navigation tree.
//-----------------------------------------------------------------------------
#include "ComponentEditorGeneralItem.h"
#include <UI/Widgets/componentPreviewBox/ComponentPreviewBox.h>
#include <UI/Editor/ComponentEditor/general/GeneralEditor.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: componenteditorgeneralitem::ComponentEditorGeneralItem()
    //-----------------------------------------------------------------------------
    ComponentEditorGeneralItem::ComponentEditorGeneralItem( ComponentEditorTreeModel* model,
    AL_KactusAPI::LibraryInterface* libHandler, QSharedPointer<AL_IPXACTModels::Component> component, ComponentEditorItem* parent ):
    ComponentEditorItem(model, libHandler, component, parent),
    previewBox_(new ComponentPreviewBox(libHandler, nullptr))
    {
        previewBox_->setInteractive(true);
        previewBox_->setComponent(component);

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM slot.
        connect(previewBox_, &ComponentPreviewBox::endpointsRearranged, this,
            &ComponentEditorItem::slotEditorChanged, Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditorgeneralitem::text()
    //-----------------------------------------------------------------------------
    QString ComponentEditorGeneralItem::text() const
    {
        return tr("General");
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorGeneralItem::getFont()
    //-----------------------------------------------------------------------------
    QFont ComponentEditorGeneralItem::getFont() const
    {
        QFont font(ComponentEditorItem::getFont());
        font.setBold(true);
        return font;
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditorgeneralitem::isValid()
    //-----------------------------------------------------------------------------
    bool ComponentEditorGeneralItem::isValid() const
    {
        // general editor is always valid because it contains no mandatory elements
        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditorgeneralitem::editor()
    //-----------------------------------------------------------------------------
    ItemEditor* ComponentEditorGeneralItem::editor()
    {
        if (!editor_)
        {
            editor_ = new GeneralEditor(libHandler_, component_);
            editor_->setProtection(locked_);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(editor_, &ItemEditor::signalContentChanged, this, &ComponentEditorGeneralItem::slotEditorChanged, Qt::UniqueConnection);
            connectItemEditorToVendorExtensionsEditor();
        }
        return editor_;
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditorgeneralitem::visualizer()
    //-----------------------------------------------------------------------------
    ItemVisualizer* ComponentEditorGeneralItem::visualizer()
    {
        return previewBox_;
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditorgeneralitem::refreshEditor()
    //-----------------------------------------------------------------------------
    void ComponentEditorGeneralItem::refreshEditor()
    {
        ComponentEditorItem::refreshEditor();
        previewBox_->updatePreview();
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditorgeneralitem::getTooltip()
    //-----------------------------------------------------------------------------
    QString ComponentEditorGeneralItem::getTooltip() const
    {
        return tr("Contains the general settings of a component");
    }

}; // end of 'namespace AL_UI'
