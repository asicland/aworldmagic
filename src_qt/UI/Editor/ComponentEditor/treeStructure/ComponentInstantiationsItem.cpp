#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ComponentInstantiationsItem.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 25.01.2016
//
// Description:
// The component instantiations-item in the component editor's navigation tree.
//-----------------------------------------------------------------------------

#include "ComponentInstantiationsItem.h"
#include "SingleComponentInstantiationItem.h"
#include <UI/Editor/ComponentEditor/instantiations/ComponentInstantiationsEditor.h>
#include <UI/Editor/ComponentEditor/referenceCounter/ParameterReferenceCounter.h>

namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: ComponentInstantiationsItem::ComponentInstantiationsItem()
    //-----------------------------------------------------------------------------
    ComponentInstantiationsItem::ComponentInstantiationsItem(ComponentEditorTreeModel* model,
        AL_KactusAPI::LibraryInterface* libHandler, QSharedPointer<AL_IPXACTModels::Component> component,
        QSharedPointer<AL_KactusAPI::Validator::InstantiationsValidator> validator, QSharedPointer<ReferenceCounter> referenceCounter,
        QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder, QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
        QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser, AL_KactusAPI::ComponentInstantiationInterface* instantiationInterface,
        ComponentEditorItem* parent):
    ComponentEditorItem(model, libHandler, component, parent),
    validator_(validator),
    expressionParser_(expressionParser),
    instantiationInterface_(instantiationInterface)
    {
        setParameterFinder(parameterFinder);
        setExpressionFormatter(expressionFormatter);

        setObjectName(tr("ComponentInstantiationsItem"));

        setReferenceCounter(referenceCounter);

        foreach(QSharedPointer<AL_IPXACTModels::ComponentInstantiation> instantiation, *component->getComponentInstantiations())
        {
            QSharedPointer<SingleComponentInstantiationItem> componentInstantiationItem =
                createChildItem(instantiation);

            childItems_.append(componentInstantiationItem);

            connect(componentInstantiationItem.data(), SIGNAL(openReferenceTree(QString const&, QString const&)),
                this, SIGNAL(openReferenceTree(QString const&, QString const&)), Qt::UniqueConnection);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentInstantiationsItem::~ComponentInstantiationsItem()
    //-----------------------------------------------------------------------------
    ComponentInstantiationsItem::~ComponentInstantiationsItem()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ComponentInstantiationsItem::getTooltip()
    //-----------------------------------------------------------------------------
    QString ComponentInstantiationsItem::getTooltip() const
    {
        return tr("Contains the component instantiations of the component");
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentInstantiationsItem::text()
    //-----------------------------------------------------------------------------
    QString ComponentInstantiationsItem::text() const
    {
	    return tr("Component instantiations");
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentInstantiationsItem::editor()
    //-----------------------------------------------------------------------------
    ItemEditor* ComponentInstantiationsItem::editor()
    {
	    if (!editor_)
        {
            editor_ = new ComponentInstantiationsEditor(
                component_, libHandler_, parameterFinder_, instantiationInterface_, 0);
            editor_->setProtection(locked_);

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(editor_, &ItemEditor::signalContentChanged, this, &ComponentInstantiationsItem::slotEditorChanged, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(editor_, &ItemEditor::signalChildAdded, this, &ComponentInstantiationsItem::slotAddChild, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(editor_, &ItemEditor::signalChildRemoved, this, &ComponentInstantiationsItem::slotRemoveChild, Qt::UniqueConnection);
            connectItemEditorToReferenceCounter();
	    }
	    return editor_;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentInstantiationsItem::createChild()
    //-----------------------------------------------------------------------------
    void ComponentInstantiationsItem::createChild( int index )
    {
        QSharedPointer<AL_IPXACTModels::ComponentInstantiation> instantiation = component_->getComponentInstantiations()->at(index);
    
        QSharedPointer<SingleComponentInstantiationItem> childItem = createChildItem(instantiation);

        childItem->setLocked(locked_);

        connect(childItem.data(), SIGNAL(openReferenceTree(QString const&, QString const&)),
            this, SIGNAL(openReferenceTree(QString const&, QString const&)), Qt::UniqueConnection);

        childItems_.append(childItem);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentInstantiationsItem::createSingleComponentInstantiationItem()
    //-----------------------------------------------------------------------------
    QSharedPointer<SingleComponentInstantiationItem> ComponentInstantiationsItem::createChildItem(
        QSharedPointer<AL_IPXACTModels::ComponentInstantiation> instantiation)
    {
        QSharedPointer<AL_KactusAPI::MultipleParameterFinder> cimpFinder =
            QSharedPointer<AL_KactusAPI::MultipleParameterFinder>(new AL_KactusAPI::MultipleParameterFinder);
        cimpFinder->addFinder(parameterFinder_);
        cimpFinder->addFinder(QSharedPointer<AL_KactusAPI::ComponentInstantiationParameterFinder>
            (new AL_KactusAPI::ComponentInstantiationParameterFinder(instantiation)));

        QSharedPointer<ParameterReferenceCounter> cimpCounter =
            QSharedPointer<ParameterReferenceCounter>(new ParameterReferenceCounter(cimpFinder));
        QSharedPointer<AL_KactusAPI::ExpressionFormatter> cimpFormatter =
            QSharedPointer<AL_KactusAPI::ExpressionFormatter>(new AL_KactusAPI::ExpressionFormatter(cimpFinder));

        QSharedPointer<AL_KactusAPI::IPXactSystemVerilogParser> cimpParser =
            QSharedPointer<AL_KactusAPI::IPXactSystemVerilogParser>(new AL_KactusAPI::IPXactSystemVerilogParser(cimpFinder));

        QSharedPointer<AL_KactusAPI::Validator::InstantiationsValidator> cimpValidator = QSharedPointer<AL_KactusAPI::Validator::InstantiationsValidator>(
            new AL_KactusAPI::Validator::InstantiationsValidator(cimpParser, component_->getFileSets(),
                QSharedPointer<AL_KactusAPI::Validator::ParameterValidator>(
                    new AL_KactusAPI::Validator::ParameterValidator(cimpParser, component_->getChoices())), libHandler_));

        QSharedPointer<SingleComponentInstantiationItem> componentInstantiationItem(
            new SingleComponentInstantiationItem(model_, libHandler_, component_, instantiation, cimpValidator,
                cimpCounter, cimpFinder, cimpFormatter, cimpParser, instantiationInterface_, this));

        return componentInstantiationItem;
    }

}; // end of 'namespace AL_UI'