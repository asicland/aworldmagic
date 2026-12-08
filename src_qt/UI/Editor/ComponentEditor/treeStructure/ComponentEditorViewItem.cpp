#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ComponentEditorViewItem.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 14.05.2012
//
// Description:
// The item for a single view in the component editor's navigation tree.
//-----------------------------------------------------------------------------

#include "ComponentEditorViewItem.h"












#include <UI/Editor/ComponentEditor/views/ViewEditor.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorViewItem::ComponentEditorViewItem()
    //-----------------------------------------------------------------------------
ComponentEditorViewItem::ComponentEditorViewItem(QSharedPointer<AL_IPXACTModels::View> view, ComponentEditorTreeModel* model,
    AL_KactusAPI::LibraryInterface* libHandler, QSharedPointer<AL_IPXACTModels::Component> component,
    QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder, QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
    QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser, QSharedPointer<AL_KactusAPI::Validator::ViewValidator> viewValidator,
    AL_KactusAPI::ModuleParameterInterface* moduleParameterInterface, ComponentEditorItem* parent):
    ComponentEditorItem(model, libHandler, component, parent),
    view_(view),
    editAction_(new QAction(tr("Edit"), this)),
    expressionParser_(expressionParser),
    viewValidator_(viewValidator),
    moduleParameterInterface_(moduleParameterInterface)
    {
        setParameterFinder(parameterFinder);
        setExpressionFormatter(expressionFormatter);

        Q_ASSERT(view_);

        setObjectName(tr("ComponentEditorViewItem: %1").arg(view->name()));

        connect(editAction_, SIGNAL(triggered(bool)), this, SLOT(openItem()), Qt::UniqueConnection); 
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorViewItem::text()
    //-----------------------------------------------------------------------------
    QString ComponentEditorViewItem::text() const
    {
        return view_->name();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorViewItem::isValid()
    //-----------------------------------------------------------------------------
    bool ComponentEditorViewItem::isValid() const
    {
        return viewValidator_->validate(view_);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorViewItem::editor()
    //-----------------------------------------------------------------------------
    ItemEditor* ComponentEditorViewItem::editor()
    {
        if (!editor_)
        {
            editor_ = new ViewEditor(
                component_, view_, libHandler_, parameterFinder_, expressionFormatter_, moduleParameterInterface_);
            editor_->setProtection(locked_);
    // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
    connect(editor_, &ItemEditor::signalContentChanged, this, &ComponentEditorViewItem::slotEditorChanged, Qt::UniqueConnection);
        }
        return editor_;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorViewItem::getTooltip()
    //-----------------------------------------------------------------------------
    QString ComponentEditorViewItem::getTooltip() const
    {
        return tr("Specifies a representation level of the component");
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorViewItem::canBeOpened()
    //-----------------------------------------------------------------------------
    bool ComponentEditorViewItem::canBeOpened() const
    {
        return ( !view_->getDesignInstantiationRef().isEmpty() &&
            viewValidator_->hasValidDesignInstantiationReference(view_) ) ||
            ( !view_->getDesignConfigurationInstantiationRef().isEmpty() &&
            viewValidator_->hasValidDesignConfigurationInstantiationReference(view_) );
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorViewItem::actions()
    //-----------------------------------------------------------------------------
    QList<QAction*> ComponentEditorViewItem::actions() const
    {
        QList<QAction*> actionList;
        actionList.append(editAction_);

        return actionList;   
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorViewItem::openItem()
    //-----------------------------------------------------------------------------
    void ComponentEditorViewItem::openItem()
    {
        if (canBeOpened())
        {
            emit openDesign(component_->getVlnv(), view_->name());
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorViewItem::isHierarchical()
    //-----------------------------------------------------------------------------
    bool ComponentEditorViewItem::isHierarchical() const
    {
        return view_->isHierarchical();       
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorViewItem::hasIcon()
    //-----------------------------------------------------------------------------
    bool ComponentEditorViewItem::hasIcon() const
    {
        return view_->isHierarchical();       
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorViewItem::getIcon()
    //-----------------------------------------------------------------------------
    QIcon ComponentEditorViewItem::getIcon() const
    {
        if (view_->isHierarchical())
        {
            return QIcon(":/resources/Res/hierarchy.png");
        }
        else
        {
            return QIcon();
        }
    }

}; // end of 'namespace AL_UI'
