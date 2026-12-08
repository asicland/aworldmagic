#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ComponentEditorFieldItem.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 28.08.2012
//
// Description:
// The item for single field in component editor's navigation tree
//-----------------------------------------------------------------------------

#include "ComponentEditorFieldItem.h"











#include <UI/Editor/ComponentEditor/memoryMaps/SingleFieldEditor.h>
#include <UI/Editor/ComponentEditor/memoryMaps/memoryMapsVisualizer/MemoryMapsVisualizer.h>
#include <UI/Editor/ComponentEditor/memoryMaps/memoryMapsVisualizer/FieldGraphItem.h>

#include <UI/Editor/ComponentEditor/visualization/MemoryVisualizationItem.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFieldItem::ComponentEditorFieldItem()
    //-----------------------------------------------------------------------------
    ComponentEditorFieldItem::ComponentEditorFieldItem(QSharedPointer<AL_IPXACTModels::Register> reg, QSharedPointer<AL_IPXACTModels::Field> field,
    ComponentEditorTreeModel* model, AL_KactusAPI::LibraryInterface* libHandler, QSharedPointer<AL_IPXACTModels::Component> component,
    QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder, QSharedPointer<ReferenceCounter> referenceCounter,
    QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser, QSharedPointer<AL_KactusAPI::ExpressionFormatter> formatter,
    QSharedPointer<AL_KactusAPI::Validator::FieldValidator> fieldValidator, AL_KactusAPI::FieldInterface* fieldInterface, ComponentEditorItem* parent):
    ComponentEditorItem(model, libHandler, component, parent),
    reg_(reg),
    field_(field),
    expressionParser_(expressionParser),
    fieldValidator_(fieldValidator),
    fieldInterface_(fieldInterface)
    {
        Q_ASSERT(field_);

        setParameterFinder(parameterFinder);
        setReferenceCounter(referenceCounter);
        setExpressionFormatter(formatter);

        setObjectName(tr("ComponentEditorFieldItem"));
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditorfielditem::getTooltip()
    //-----------------------------------------------------------------------------
    QString ComponentEditorFieldItem::getTooltip() const
    {
        return tr("Contains details of a single field within a register.");
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFieldItem::text()
    //-----------------------------------------------------------------------------
    QString ComponentEditorFieldItem::text() const
    {
        return field_->name();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFieldItem::isValid()
    //-----------------------------------------------------------------------------
    bool ComponentEditorFieldItem::isValid() const 
    {
        return fieldValidator_->validate(field_);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFieldItem::editor()
    //-----------------------------------------------------------------------------
    ItemEditor* ComponentEditorFieldItem::editor()
    {
        if (!editor_)
        {
            editor_ = new SingleFieldEditor(field_, component_, libHandler_, parameterFinder_, expressionParser_,
                fieldValidator_, fieldInterface_, reg_);
            editor_->setProtection(locked_);

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(editor_, &ItemEditor::signalContentChanged, this, &ComponentEditorFieldItem::slotEditorChanged, Qt::UniqueConnection);
            connect(editor_, SIGNAL(graphicsChanged()), this, SLOT(onGraphicsChanged()), Qt::UniqueConnection);
            connect(editor_, SIGNAL(addressingChanged()), this, SIGNAL(addressingChanged()), Qt::UniqueConnection);

            connect(this, SIGNAL(fieldNameChanged(QString const&, QString const&)),
                editor_, SLOT(onFieldNameChanged(QString const&, QString const&)), Qt::UniqueConnection);

            connectItemEditorToReferenceCounter();
        }
        return editor_;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFieldItem::visualizer()
    //-----------------------------------------------------------------------------
    ItemVisualizer* ComponentEditorFieldItem::visualizer()
    {
        return visualizer_;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFieldItem::setVisualizer()
    //-----------------------------------------------------------------------------
    void ComponentEditorFieldItem::setVisualizer( MemoryMapsVisualizer* visualizer )
    {
        visualizer_ = visualizer;

        graphItem_ = new FieldGraphItem(field_, expressionParser_, nullptr);

        connect(graphItem_, SIGNAL(selectEditor()), this, SLOT(onSelectRequest()), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFieldItem::getGraphicsItem()
    //-----------------------------------------------------------------------------
    QGraphicsItem* ComponentEditorFieldItem::getGraphicsItem()
    {
        return graphItem_;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFieldItem::removeGraphicsItem()
    //-----------------------------------------------------------------------------
    void ComponentEditorFieldItem::removeGraphicsItem()
    {
        if (graphItem_)
        {
            disconnect(graphItem_, SIGNAL(selectEditor()), this, SLOT(onSelectRequest()));

            // delete the graph item
            delete graphItem_;
            graphItem_ = NULL;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFieldItem::updateGraphics()
    //-----------------------------------------------------------------------------
    void ComponentEditorFieldItem::updateGraphics()
    {
        onGraphicsChanged();
    }

    //-----------------------------------------------------------------------------
    // Changed: 14.10.2026 — Renamed from onEditorChanged to match the slot prefix rule.
    // Function: ComponentEditorFieldItem::slotEditorChanged()
    //-----------------------------------------------------------------------------
    void ComponentEditorFieldItem::slotEditorChanged()
    {
        emit contentChanged(this);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFieldItem::onGraphicsChanged()
    //-----------------------------------------------------------------------------
    void ComponentEditorFieldItem::onGraphicsChanged()
    {
        if (graphItem_)
        {
            graphItem_->updateDisplay();
        }
    }

}; // end of 'namespace AL_UI'
