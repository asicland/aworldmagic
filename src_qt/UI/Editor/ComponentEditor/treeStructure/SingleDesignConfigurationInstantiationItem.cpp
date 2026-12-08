#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: SingleDesignConfigurationInstantiationItem.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 25.01.2016
//
// Description:
// The item for one design configuration instantiation-item in the component editor's navigation tree.
//-----------------------------------------------------------------------------

#include "SingleDesignConfigurationInstantiationItem.h"




#include <UI/Editor/ComponentEditor/instantiations/DesignConfigurationInstantiationEditor.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ComponentInstantiationsItem::ComponentInstantiationsItem()
    //-----------------------------------------------------------------------------
    SingleDesignConfigurationInstantiationItem::SingleDesignConfigurationInstantiationItem(
        ComponentEditorTreeModel* model, AL_KactusAPI::LibraryInterface* libHandler, QSharedPointer<AL_IPXACTModels::Component> component,
        QSharedPointer<ReferenceCounter> referenceCounter,
        QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation> instantiation,
        QSharedPointer<AL_KactusAPI::Validator::InstantiationsValidator> validator, QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
        QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter, ComponentEditorItem* parent):
    ParameterizableItem(model, libHandler, component, parent),
        instantiation_(instantiation),
        validator_(validator),
        parameterFinder_(parameterFinder),
        expressionFormatter_(expressionFormatter)
    {
        setObjectName(tr("ComponentInstantiationsItem"));
        setReferenceCounter(referenceCounter);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentInstantiationsItem::getTooltip()
    //-----------------------------------------------------------------------------
    QString SingleDesignConfigurationInstantiationItem::getTooltip() const
    {
        return tr("Contains the component instantiations of the component");
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentInstantiationsItem::text()
    //-----------------------------------------------------------------------------
    QString SingleDesignConfigurationInstantiationItem::text() const
    {
        return instantiation_->name();
    }

    //-----------------------------------------------------------------------------
    // Function: SingleDesignConfigurationInstantiationItem::isValid()
    //-----------------------------------------------------------------------------
    bool SingleDesignConfigurationInstantiationItem::isValid() const
    {
        return validator_->validateDesignConfigurationInstantiation(instantiation_);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentInstantiationsItem::editor()
    //-----------------------------------------------------------------------------
    ItemEditor* SingleDesignConfigurationInstantiationItem::editor()
    {
        if (!editor_)
        {
            editor_ = new DesignConfigurationInstantiationEditor(component_, instantiation_, parameterFinder_,
                expressionFormatter_, libHandler_, 0);
            editor_->setProtection(locked_);
     
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(editor_, &ItemEditor::signalContentChanged, this, &SingleDesignConfigurationInstantiationItem::slotEditorChanged, Qt::UniqueConnection);
            connectItemEditorToReferenceCounter();
            connectReferenceTree();
        }
        return editor_;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentInstantiationsItem::createChild()
    //-----------------------------------------------------------------------------
    void SingleDesignConfigurationInstantiationItem::createChild(int)
    {
        // No children allowed.
    }

}; // end of 'namespace AL_UI'
