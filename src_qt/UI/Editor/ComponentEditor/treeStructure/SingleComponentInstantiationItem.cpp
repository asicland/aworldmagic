#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ComponentInstantiationsItem.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 25.01.2016
//
// Description:
// The Instantiations-item in the component editor's navigation tree.
//-----------------------------------------------------------------------------

#include "SingleComponentInstantiationItem.h"

#include <UI/Editor/ComponentEditor/instantiations/ComponentInstantiationEditor.h>




namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ComponentInstantiationsItem::ComponentInstantiationsItem()
    //-----------------------------------------------------------------------------
    SingleComponentInstantiationItem::SingleComponentInstantiationItem(ComponentEditorTreeModel* model,
        AL_KactusAPI::LibraryInterface* libHandler, QSharedPointer<AL_IPXACTModels::Component> component,
        QSharedPointer<AL_IPXACTModels::ComponentInstantiation> instantiation, QSharedPointer<AL_KactusAPI::Validator::InstantiationsValidator> validator,
        QSharedPointer<ReferenceCounter> referenceCounter, QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
        QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter, QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
        AL_KactusAPI::ComponentInstantiationInterface* instantiationInterface, ComponentEditorItem* parent):
    ParameterizableItem(model, libHandler, component, parent),
        instantiation_(instantiation),
        validator_(validator),
        expressionParser_(expressionParser),
        instantiationInterface_(instantiationInterface)
    {
        setParameterFinder(parameterFinder);
        setExpressionFormatter(expressionFormatter);

        setObjectName(tr("ComponentInstantiationsItem"));

        setReferenceCounter(referenceCounter);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentInstantiationsItem::~ComponentInstantiationsItem()
    //-----------------------------------------------------------------------------
    SingleComponentInstantiationItem::~SingleComponentInstantiationItem()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ComponentInstantiationsItem::getTooltip()
    //-----------------------------------------------------------------------------
    QString SingleComponentInstantiationItem::getTooltip() const
    {
        return tr("Contains the component instantiations of the component");
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentInstantiationsItem::text()
    //-----------------------------------------------------------------------------
    QString SingleComponentInstantiationItem::text() const
    {
        return instantiation_->name();
    }

    //-----------------------------------------------------------------------------
    // Function: SingleComponentInstantiationItem::isValid()
    //-----------------------------------------------------------------------------
    bool SingleComponentInstantiationItem::isValid() const
    {
        return validator_->validateComponentInstantiation(instantiation_);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentInstantiationsItem::editor()
    //-----------------------------------------------------------------------------
    ItemEditor* SingleComponentInstantiationItem::editor()
    {
        if (!editor_)
        {
            editor_ = new ComponentInstantiationEditor(component_, libHandler_, instantiation_, parameterFinder_,
                expressionParser_, expressionFormatter_, instantiationInterface_, 0);
            editor_->setProtection(locked_);
     
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(editor_, &ItemEditor::signalContentChanged, this, &SingleComponentInstantiationItem::slotEditorChanged, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(editor_, &ItemEditor::signalChildAdded, this, &SingleComponentInstantiationItem::slotAddChild, Qt::UniqueConnection);
    // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
    connect(editor_, &ItemEditor::signalChildRemoved, this, &SingleComponentInstantiationItem::slotRemoveChild, Qt::UniqueConnection);

            connectItemEditorToReferenceCounter();
            connectReferenceTree();
        }
        return editor_;
    }

}; // end of 'namespace AL_UI'
