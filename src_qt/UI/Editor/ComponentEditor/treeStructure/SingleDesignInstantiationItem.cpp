#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ComponentInstantiationsItem.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 25.01.2016
//
// Description:
// The item for one design instantiation-item in the component editor's navigation tree.
//-----------------------------------------------------------------------------

#include "SingleDesignInstantiationItem.h"




#include <UI/Editor/ComponentEditor/instantiations/DesignInstantiationEditor.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: SingleDesignInstantiationItem::SingleDesignInstantiationItem()
    //-----------------------------------------------------------------------------
    SingleDesignInstantiationItem::SingleDesignInstantiationItem(ComponentEditorTreeModel* model,
        AL_KactusAPI::LibraryInterface* libHandler, QSharedPointer<AL_IPXACTModels::Component> component,
        QSharedPointer<AL_IPXACTModels::DesignInstantiation> instantiation, QSharedPointer<AL_KactusAPI::Validator::InstantiationsValidator> validator,
        QSharedPointer<AL_KactusAPI::ParameterFinder> componentParameterFinder, QSharedPointer<ReferenceCounter> referenceCounter,
        ComponentEditorItem* parent):
    ComponentEditorItem(model, libHandler, component, parent),
        instantiation_(instantiation),
        validator_(validator),
        componentParameterFinder_(componentParameterFinder)
    {
        setObjectName(tr("ComponentInstantiationsItem"));
        setReferenceCounter(referenceCounter);
    }

    //-----------------------------------------------------------------------------
    // Function: SingleDesignInstantiationItem::~SingleDesignInstantiationItem()
    //-----------------------------------------------------------------------------
    SingleDesignInstantiationItem::~SingleDesignInstantiationItem()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: SingleDesignInstantiationItem::getTooltip()
    //-----------------------------------------------------------------------------
    QString SingleDesignInstantiationItem::getTooltip() const
    {
        return tr("Contains the component instantiations of the component");
    }

    //-----------------------------------------------------------------------------
    // Function: SingleDesignInstantiationItem::text()
    //-----------------------------------------------------------------------------
    QString SingleDesignInstantiationItem::text() const
    {
        return instantiation_->name();
    }

    //-----------------------------------------------------------------------------
    // Function: SingleDesignInstantiationItem::isValid()
    //-----------------------------------------------------------------------------
    bool SingleDesignInstantiationItem::isValid() const
    {
        return validator_->validateDesignInstantiation(instantiation_);
    }

    //-----------------------------------------------------------------------------
    // Function: SingleDesignInstantiationItem::editor()
    //-----------------------------------------------------------------------------
    ItemEditor* SingleDesignInstantiationItem::editor()
    {
        if (!editor_)
        {
            editor_ =
                new DesignInstantiationEditor(component_, instantiation_, libHandler_, componentParameterFinder_, 0);
            editor_->setProtection(locked_);
     
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(editor_, &ItemEditor::signalContentChanged, this, &SingleDesignInstantiationItem::slotEditorChanged, Qt::UniqueConnection);
            connectItemEditorToReferenceCounter();
        }
        return editor_;
    }

    //-----------------------------------------------------------------------------
    // Function: SingleDesignInstantiationItem::createChild()
    //-----------------------------------------------------------------------------
    void SingleDesignInstantiationItem::createChild(int)
    {
        // No children allowed.
    }

}; // end of 'namespace AL_UI'
