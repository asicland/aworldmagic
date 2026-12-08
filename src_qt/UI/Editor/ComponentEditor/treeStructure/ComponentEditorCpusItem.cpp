#include <Global/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ComponentEditorCpusItem.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author:Antti Kamppi
// Date: 09.05.2012
//
// Description:
// The Cpus-item in the component editor's navigation tree.
//-----------------------------------------------------------------------------

#include "ComponentEditorCpusItem.h"

#include <IPXACTModels/Component/Component.h>
#include <IPXACTModels/Component/Cpu.h>
#include <IPXACTModels/Component/validators/CPUValidator.h>

#include <IPXACTModels/common/validators/ParameterValidator.h>

#include <UI/Editor/ComponentEditor/cpus/cpuseditor.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorCpusItem::ComponentEditorCpusItem()
    //-----------------------------------------------------------------------------
    ComponentEditorCpusItem::ComponentEditorCpusItem(ComponentEditorTreeModel* model, 
    LibraryInterface* libHandler,
    QSharedPointer<Component> component,
    QSharedPointer<ExpressionParser> expressionParser,
    ComponentEditorItem* parent ):
    ComponentEditorItem(model, libHandler, component, parent),
    cpus_(component->getCpus()),
    validator_(new CPUValidator(
        QSharedPointer<ParameterValidator>(new ParameterValidator(expressionParser, component->getChoices())),
        expressionParser, component->getAddressSpaces()))
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorCpusItem::~ComponentEditorCpusItem()
    //-----------------------------------------------------------------------------
    ComponentEditorCpusItem::~ComponentEditorCpusItem()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorCpusItem::getFont()
    //-----------------------------------------------------------------------------
    QFont ComponentEditorCpusItem::getFont() const
    {
        QFont font(ComponentEditorItem::getFont());
        font.setBold(!cpus_->isEmpty());
        return font;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorCpusItem::text()
    //-----------------------------------------------------------------------------
    QString ComponentEditorCpusItem::text() const
    {
        return tr("Cpus");
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorCpusItem::editor()
    //-----------------------------------------------------------------------------
    ItemEditor* ComponentEditorCpusItem::editor()
    {
        if (!editor_)
        {
            editor_ = new CpusEditor(component_, libHandler_, validator_);
            editor_->setProtection(locked_);
            // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM slot.
            connect(editor_, &CpusEditor::contentChanged, this, &ComponentEditorItem::slotEditorChanged, Qt::UniqueConnection);
        }

        return editor_;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorCpusItem::getTooltip()
    //-----------------------------------------------------------------------------
    QString ComponentEditorCpusItem::getTooltip() const
    {
        return tr("Contains the programmable cores of the component");
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorCpusItem::isValid()
    //-----------------------------------------------------------------------------
    bool ComponentEditorCpusItem::isValid() const
    {
        QVector<QString> cpuNames;

        foreach (QSharedPointer<Cpu> cpu, *cpus_) 
        {
            if (cpuNames.contains(cpu->name()) || !validator_->validate(cpu))
            {
                return false;
            }

            cpuNames.append(cpu->name());
        }

        return true;
    }

}; // end of 'namespace AL_UI'
