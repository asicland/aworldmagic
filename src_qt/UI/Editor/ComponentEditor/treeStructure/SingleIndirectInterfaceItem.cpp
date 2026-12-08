#include <Global/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: SingleIndirectInterfaceItem.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: 
// Date: 
//
// Description:
// The item for single bus interface in the component editor's navigation tree.
//-----------------------------------------------------------------------------

#include "SingleIndirectInterfaceItem.h"

#include <KactusAPI/LibraryInterface.h>

#include <KactusAPI/ExpressionParser.h>

#include <IPXACTModels/Component/IndirectInterface.h>
#include <IPXACTModels/Component/Component.h>
#include <IPXACTModels/Component/PortMap.h>

#include <IPXACTModels/Component/validators/IndirectInterfaceValidator.h>

#include <UI/Editor/ComponentEditor/indirectInterfaces/SingleIndirectInterfaceEditor.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: SingleIndirectInterfaceItem::SingleIndirectInterfaceItem()
    //-----------------------------------------------------------------------------
    SingleIndirectInterfaceItem::SingleIndirectInterfaceItem(QSharedPointer<IndirectInterface> busif,
    ComponentEditorTreeModel* model, LibraryInterface* libHandler, QSharedPointer<Component> component,
    QSharedPointer<ReferenceCounter> referenceCounter, QSharedPointer<ParameterFinder> parameterFinder,
    QSharedPointer<ExpressionFormatter> expressionFormatter, QSharedPointer<ExpressionParser> expressionParser,
    QSharedPointer<IndirectInterfaceValidator> validator, BusInterfaceInterface* busInterface,
    ComponentEditorItem* parent, QWidget* parentWnd):
    ParameterizableItem(model, libHandler, component, parent),
    indirectInterface_(busif),
    parentWnd_(parentWnd),
    expressionParser_(expressionParser),
    validator_(validator),
    busInterface_(busInterface)
    {
        setParameterFinder(parameterFinder);
        setExpressionFormatter(expressionFormatter);
        setReferenceCounter(referenceCounter);
    }

    //-----------------------------------------------------------------------------
    // Function: SingleIndirectInterfaceItem::~SingleIndirectInterfaceItem()
    //-----------------------------------------------------------------------------
    SingleIndirectInterfaceItem::~SingleIndirectInterfaceItem()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: SingleIndirectInterfaceItem::text()
    //-----------------------------------------------------------------------------
    QString SingleIndirectInterfaceItem::text() const
    {
        return indirectInterface_->name();
    }

    //-----------------------------------------------------------------------------
    // Function: SingleIndirectInterfaceItem::isValid()
    //-----------------------------------------------------------------------------
    bool SingleIndirectInterfaceItem::isValid() const
    {
        return validator_->validate(indirectInterface_);
    }

    //-----------------------------------------------------------------------------
    // Function: SingleIndirectInterfaceItem::editor()
    //-----------------------------------------------------------------------------
    ItemEditor* SingleIndirectInterfaceItem::editor()
    {
        if (!editor_)
        {
            editor_ = new SingleIndirectInterfaceEditor(indirectInterface_, validator_, component_, libHandler_, 
                parameterFinder_, expressionFormatter_, busInterface_, parentWnd_);
            editor_->setProtection(locked_);

            // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM slot.
            connect(editor_, &SingleIndirectInterfaceEditor::contentChanged, this, &ComponentEditorItem::slotEditorChanged, Qt::UniqueConnection);
            connect(editor_, SIGNAL(errorMessage(const QString&)),
                this, SIGNAL(errorMessage(const QString&)),Qt::UniqueConnection);
            connectItemEditorToReferenceCounter();

            connectReferenceTree();
        }

        return editor_;
    }

    //-----------------------------------------------------------------------------
    // Function: SingleIndirectInterfaceItem::getTooltip()
    //-----------------------------------------------------------------------------
    QString SingleIndirectInterfaceItem::getTooltip() const
    {
        return tr("Defines properties of a specific indirect interface in a component");
    }

}; // end of 'namespace AL_UI'
