
//-----------------------------------------------------------------------------
// File: ComponentEditorViewsItem.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 09.05.2012
//
// Description:
// The Views-item in the component editor's navigation tree.
//-----------------------------------------------------------------------------
#include <UI/BuildOptions.h>

#include "ComponentEditorViewsItem.h"
#include "ComponentEditorViewItem.h"
#include <UI/Editor/ComponentEditor/views/ViewsEditor.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
// Function: componenteditorviewsitem::ComponentEditorViewsItem()
//-----------------------------------------------------------------------------
    ComponentEditorViewsItem::ComponentEditorViewsItem(ComponentEditorTreeModel* model, AL_KactusAPI::LibraryInterface* libHandler,
        QSharedPointer<AL_IPXACTModels::Component> component, QSharedPointer<ReferenceCounter> referenceCounter,
        QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder, QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
        QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser, ComponentEditorItem* parent):
        ComponentEditorItem(model, libHandler, component, parent),
        views_(component->getViews()),
        expressionParser_(expressionParser),
        viewValidator_(new AL_KactusAPI::Validator::ViewValidator(expressionParser, component->getModel())),
        moduleParameterInterface_(0)
    {
        setParameterFinder(parameterFinder);
        setExpressionFormatter(expressionFormatter);

        createInterfaces();

        setObjectName(tr("ComponentEditorViewsItem"));

        setReferenceCounter(referenceCounter);

        foreach (QSharedPointer<AL_IPXACTModels::View> view, *views_)
        {
            QSharedPointer<ComponentEditorViewItem> viewItem(new ComponentEditorViewItem(view, model, libHandler,
                component, parameterFinder_, expressionFormatter_, expressionParser, viewValidator_,
                moduleParameterInterface_, this));

            viewItem->setReferenceCounter(referenceCounter);
            childItems_.append(viewItem);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditorviewsitem::getTooltip()
    //-----------------------------------------------------------------------------
    QString ComponentEditorViewsItem::getTooltip() const
    {
        return tr("Contains the views of the component");
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorViewsItem::getFont()
    //-----------------------------------------------------------------------------
    QFont ComponentEditorViewsItem::getFont() const
    {
        QFont font(ComponentEditorItem::getFont());
        font.setBold(!views_->isEmpty());
        return font;
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditorviewsitem::text()
    //-----------------------------------------------------------------------------
    QString ComponentEditorViewsItem::text() const
    {
        return tr("Views");
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditorviewsitem::editor()
    //-----------------------------------------------------------------------------
    ItemEditor* ComponentEditorViewsItem::editor()
    {
        if (!editor_)
        {
            editor_ = new ViewsEditor(component_, libHandler_, viewValidator_);
            editor_->setProtection(locked_);

            // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
            connect(editor_, &ItemEditor::signalContentChanged, this, &ComponentEditorViewsItem::slotEditorChanged, Qt::UniqueConnection);
            // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
            connect(editor_, &ItemEditor::signalChildAdded, this, &ComponentEditorViewsItem::slotAddChild, Qt::UniqueConnection);
            // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
            connect(editor_, &ItemEditor::signalChildRemoved, this, &ComponentEditorViewsItem::slotRemoveChild, Qt::UniqueConnection);
        }
        return editor_;
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditorviewsitem::createChild()
    //-----------------------------------------------------------------------------
    void ComponentEditorViewsItem::createChild( int index )
    {
        QSharedPointer<ComponentEditorViewItem> viewItem(
            new ComponentEditorViewItem(views_->at(index), model_, libHandler_, component_, parameterFinder_,
                expressionFormatter_, expressionParser_, viewValidator_, moduleParameterInterface_, this));
        viewItem->setLocked(locked_);

        viewItem->setReferenceCounter(referenceCounter_);
        childItems_.insert(index, viewItem);
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditorviewsitem::createInterfaces()
    //-----------------------------------------------------------------------------
    void ComponentEditorViewsItem::createInterfaces()
    {
        QSharedPointer<AL_KactusAPI::Validator::ParameterValidator> validator(
            new AL_KactusAPI::Validator::ParameterValidator(expressionParser_, component_->getChoices()));

        QSharedPointer<AL_KactusAPI::ComponentInstantiationParameterFinder> instantiationParameterFinder(
            new AL_KactusAPI::ComponentInstantiationParameterFinder(QSharedPointer<AL_IPXACTModels::ComponentInstantiation>()));

        QSharedPointer<AL_KactusAPI::MultipleParameterFinder> combinedInstantiationFinder =
            QSharedPointer<AL_KactusAPI::MultipleParameterFinder>(new AL_KactusAPI::MultipleParameterFinder);
        combinedInstantiationFinder->addFinder(parameterFinder_);
        combinedInstantiationFinder->addFinder(instantiationParameterFinder);

        QSharedPointer<AL_KactusAPI::IPXactSystemVerilogParser> instantiationParser(
            new AL_KactusAPI::IPXactSystemVerilogParser(combinedInstantiationFinder));

        QSharedPointer<AL_KactusAPI::ExpressionFormatter> instantiationFormatter(
            new AL_KactusAPI::ExpressionFormatter(combinedInstantiationFinder));

        moduleParameterInterface_ = new AL_KactusAPI::ModuleParameterInterface(
            validator, instantiationParser, instantiationFormatter, instantiationParameterFinder);
    }

}; // end of 'namespace AL_UI'
