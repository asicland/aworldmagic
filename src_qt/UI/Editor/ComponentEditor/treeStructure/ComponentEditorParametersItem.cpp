#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ComponentEditorParametersItem.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 09.05.2012
//
// Description:
// The parameters-item in the component editor navigation tree.
//-----------------------------------------------------------------------------
#include "ComponentEditorParametersItem.h"
#include <UI/Editor/ComponentEditor/parameters/ParametersEditor.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorParametersItem::ComponentEditorParametersItem()
    //-----------------------------------------------------------------------------
    ComponentEditorParametersItem::ComponentEditorParametersItem(ComponentEditorTreeModel* model,
    AL_KactusAPI::LibraryInterface* libHandler, QSharedPointer<AL_IPXACTModels::Component> component, QSharedPointer<ReferenceCounter> refCounter,
    QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder, QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
    QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter, ComponentEditorItem* parent):
    ParameterizableItem(model, libHandler, component, parent),
    expressionParser_(expressionParser),
    validator_(new AL_KactusAPI::Validator::ParameterValidator(expressionParser, component->getChoices())),
    parameterInterface_(new AL_KactusAPI::ParametersInterface(validator_, expressionParser, expressionFormatter))
    {
        parameterInterface_->setParameters(component->getParameters());
        parameterInterface_->setChoices(component->getChoices());

        setReferenceCounter(refCounter);
        setParameterFinder(parameterFinder);
        setExpressionFormatter(expressionFormatter);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorParametersItem::getFont()
    //-----------------------------------------------------------------------------
    QFont ComponentEditorParametersItem::getFont() const
    {
        QFont font(ComponentEditorItem::getFont());    
        font.setBold(component_->hasParameters());    
        return font;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorParametersItem::text()
    //-----------------------------------------------------------------------------
    QString ComponentEditorParametersItem::text() const
    {
        return tr("Parameters");
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorParametersItem::isValid()
    //-----------------------------------------------------------------------------
    bool ComponentEditorParametersItem::isValid() const
    {
        return parameterInterface_->validateItems();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorParametersItem::editor()
    //-----------------------------------------------------------------------------
    ItemEditor* ComponentEditorParametersItem::editor()
    {
        if (!editor_)
        {
            editor_ = new ParametersEditor(component_, libHandler_, validator_, parameterFinder_, expressionParser_,
                expressionFormatter_, parameterInterface_);
            editor_->setProtection(locked_);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(editor_, &ItemEditor::signalContentChanged, this, &ComponentEditorParametersItem::slotEditorChanged, Qt::UniqueConnection);

            connectItemEditorToReferenceCounter();
            connectReferenceTree();
        }

        return editor_;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorParametersItem::getTooltip()
    //-----------------------------------------------------------------------------
    QString ComponentEditorParametersItem::getTooltip() const
    {
        return tr("Contains the configurable elements of the component");
    }

}; // end of 'namespace AL_UI'
