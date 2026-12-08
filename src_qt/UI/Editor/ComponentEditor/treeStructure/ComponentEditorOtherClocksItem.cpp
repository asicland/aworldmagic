#include <Global/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ComponentEditorOtherClocksItem.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 09.05.2012
//
// Description:
// The Other clock drivers-item in the component editor's navigation tree.
//-----------------------------------------------------------------------------

#include "ComponentEditorOtherClocksItem.h"

#include <IPXACTModels/Component/Component.h>
#include <IPXACTModels/Component/OtherClockDriver.h>

#include <IPXACTModels/Component/validators/OtherClockDriverValidator.h>

#include <UI/Editor/ComponentEditor/otherClockDrivers/otherclockdriverseditor.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorOtherClocksItem::ComponentEditorOtherClocksItem()
    //-----------------------------------------------------------------------------
    ComponentEditorOtherClocksItem::ComponentEditorOtherClocksItem(ComponentEditorTreeModel* model,
    LibraryInterface* libHandler, QSharedPointer<Component> component,
    QSharedPointer<ExpressionParser> expressionParser, ComponentEditorItem* parent):
    ComponentEditorItem(model, libHandler, component, parent),
    otherClocks_(component->getOtherClockDrivers()),
    clockValidator_(new OtherClockDriverValidator(expressionParser))
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorOtherClocksItem::~ComponentEditorOtherClocksItem()
    //-----------------------------------------------------------------------------
    ComponentEditorOtherClocksItem::~ComponentEditorOtherClocksItem()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorOtherClocksItem::getFont()
    //-----------------------------------------------------------------------------
    QFont ComponentEditorOtherClocksItem::getFont() const
    {
        QFont font(ComponentEditorItem::getFont());
        font.setBold(!otherClocks_->isEmpty());
        return font;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorOtherClocksItem::text()
    //-----------------------------------------------------------------------------
    QString ComponentEditorOtherClocksItem::text() const
    {
        return tr("Other clock drivers");
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorOtherClocksItem::isValid()
    //-----------------------------------------------------------------------------
    bool ComponentEditorOtherClocksItem::isValid() const
    {
        QString clockNames;
        foreach (QSharedPointer<OtherClockDriver> clockDriver, *otherClocks_)
        {
            if (clockNames.contains(clockDriver->getClockName()) || !clockValidator_->validate(clockDriver))
            {
                return false;
            }
            else
            {
                clockNames.append(clockDriver->getClockName());
            }
        }

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorOtherClocksItem::editor()
    //-----------------------------------------------------------------------------
    ItemEditor* ComponentEditorOtherClocksItem::editor()
    {
        if (!editor_)
        {
            editor_ = new OtherClockDriversEditor(component_, libHandler_, clockValidator_);
            editor_->setProtection(locked_);
            // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM slot.
            connect(editor_, &OtherClockDriversEditor::contentChanged, this, &ComponentEditorItem::slotEditorChanged, Qt::UniqueConnection);
        }
        return editor_;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorOtherClocksItem::getTooltip()
    //-----------------------------------------------------------------------------
    QString ComponentEditorOtherClocksItem::getTooltip() const
    {
        return tr("Contains the details that define clock waveforms");
    }

}; // end of 'namespace AL_UI'
