#include <Global/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ComponentEditorIndirectInterfacesItem.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 04.08.2017
//
// Description:
// The Indirect interfaces -item in the component editor navigation tree.
//-----------------------------------------------------------------------------

#include "ComponentEditorIndirectInterfacesItem.h"
#include "SingleIndirectInterfaceItem.h"

#include <UI/Editor/ComponentEditor/indirectInterfaces/IndirectInterfacesEditor.h>

#include <IPXACTModels/Component/Component.h>
#include <IPXACTModels/Component/validators/IndirectInterfaceValidator.h>
#include <IPXACTModels/common/validators/ParameterValidator.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: componenteditorIndirectInterfacesitem::ComponentEditorIndirectInterfacesItem()
    //-----------------------------------------------------------------------------
    ComponentEditorIndirectInterfacesItem::ComponentEditorIndirectInterfacesItem(ComponentEditorTreeModel* model,
    LibraryInterface* libHandler, QSharedPointer<Component> component,
    QSharedPointer<ReferenceCounter> referenceCounter, QSharedPointer<ParameterFinder> parameterFinder,
    QSharedPointer<ExpressionFormatter> expressionFormatter, QSharedPointer<ExpressionParser> expressionParser,
    BusInterfaceInterface* busInterface, ComponentEditorItem* parent, QWidget* parentWnd):
    ComponentEditorItem(model, libHandler, component, parent),
    indirectInterfaces_(component->getIndirectInterfaces()),
    expressionParser_(expressionParser),
    validator_(new IndirectInterfaceValidator(component, expressionParser,
        QSharedPointer<ParameterValidator>(new ParameterValidator(expressionParser, component->getChoices())))),
    parentWnd_(parentWnd),
    busInterface_(busInterface)
    {
        setParameterFinder(parameterFinder);
        setExpressionFormatter(expressionFormatter);
        setReferenceCounter(referenceCounter);

        foreach(QSharedPointer<IndirectInterface> indirectInterface, *indirectInterfaces_)
        {
            QSharedPointer<SingleIndirectInterfaceItem> interfaceItem(new SingleIndirectInterfaceItem(
                indirectInterface, model, libHandler, component, referenceCounter_, parameterFinder_,
                expressionFormatter_, expressionParser_, validator_, busInterface_, this, parentWnd));

            connect(interfaceItem.data(), SIGNAL(openReferenceTree(QString const&, QString const&)),
                this, SIGNAL(openReferenceTree(QString const&, QString const&)), Qt::UniqueConnection);

            childItems_.append(interfaceItem);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditorIndirectInterfacesitem::getFont()
    //-----------------------------------------------------------------------------
    QFont ComponentEditorIndirectInterfacesItem::getFont() const
    {
        QFont font(ComponentEditorItem::getFont());
        font.setBold(!component_->getIndirectInterfaces()->isEmpty());
        return font;
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditorIndirectInterfacesitem::text()
    //-----------------------------------------------------------------------------
    QString ComponentEditorIndirectInterfacesItem::text() const
    {
        return tr("Indirect interfaces");
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditorIndirectInterfacesitem::editor()
    //-----------------------------------------------------------------------------
    ItemEditor* ComponentEditorIndirectInterfacesItem::editor()
    {
        if (!editor_)
        {
            editor_ = new IndirectInterfacesEditor(libHandler_, component_, parameterFinder_);
            editor_->setProtection(locked_);
            // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM slot.
            connect(editor_, &IndirectInterfacesEditor::contentChanged, this, &ComponentEditorItem::slotEditorChanged, Qt::UniqueConnection);
            // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM slot.
            connect(editor_, &IndirectInterfacesEditor::childAdded, this, &ComponentEditorItem::slotAddChild, Qt::UniqueConnection);
            // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM slot.
            connect(editor_, &IndirectInterfacesEditor::childRemoved, this, &ComponentEditorItem::slotRemoveChild, Qt::UniqueConnection);
            connect(editor_, SIGNAL(childMoved(int, int)), this, SLOT(onMoveChild(int, int)), Qt::UniqueConnection);
            connectItemEditorToReferenceCounter();
        }
        return editor_;
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditorIndirectInterfacesitem::getTooltip()
    //-----------------------------------------------------------------------------
    QString ComponentEditorIndirectInterfacesItem::getTooltip() const
    {
        return tr("Contains the indirect interfaces specified for a component");
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditorIndirectInterfacesitem::createChild()
    //-----------------------------------------------------------------------------
    void ComponentEditorIndirectInterfacesItem::createChild(int index)
    {
        QSharedPointer<SingleIndirectInterfaceItem> interfaceItem(new SingleIndirectInterfaceItem(
            indirectInterfaces_->at(index), model_, libHandler_, component_, referenceCounter_, parameterFinder_,
            expressionFormatter_, expressionParser_, validator_, busInterface_, this, parentWnd_));
        interfaceItem->setLocked(locked_);

        connect(interfaceItem.data(), SIGNAL(openReferenceTree(QString const&, QString const&)),
            this, SIGNAL(openReferenceTree(QString const&, QString const&)), Qt::UniqueConnection);

        childItems_.insert(index, interfaceItem);
    }

}; // end of 'namespace AL_UI'
