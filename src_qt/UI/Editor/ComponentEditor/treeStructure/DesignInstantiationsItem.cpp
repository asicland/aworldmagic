#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: DesignInstantiationsItem.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 25.01.2016
//
// Description:
// The design instantiations-item in the component editor's navigation tree.
//-----------------------------------------------------------------------------

#include "DesignInstantiationsItem.h"

#include "SingleDesignInstantiationItem.h"



#include <UI/Editor/ComponentEditor/instantiations/DesignInstantiationsEditor.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: DesignInstantiationsItem::DesignInstantiationsItem()
    //-----------------------------------------------------------------------------
    DesignInstantiationsItem::DesignInstantiationsItem(ComponentEditorTreeModel* model, AL_KactusAPI::LibraryInterface* libHandler,
        QSharedPointer<AL_IPXACTModels::Component> component, QSharedPointer<AL_KactusAPI::Validator::InstantiationsValidator> validator,
        QSharedPointer<AL_KactusAPI::ParameterFinder> componentParameterFinder, QSharedPointer<ReferenceCounter> referenceCounter,
        ComponentEditorItem* parent):
    ComponentEditorItem(model, libHandler, component, parent),
        validator_(validator),
        componentParameterFinder_(componentParameterFinder)
    {
        setObjectName(tr("DesignInstantiationsItem"));
        setReferenceCounter(referenceCounter);

        foreach(QSharedPointer<AL_IPXACTModels::DesignInstantiation> instantiation, *component->getDesignInstantiations())
        {
            childItems_.append(QSharedPointer<SingleDesignInstantiationItem>(new SingleDesignInstantiationItem(model,
                libHandler, component, instantiation, validator, componentParameterFinder, referenceCounter, this)));
        }
    }

    //-----------------------------------------------------------------------------
    // Function: DesignInstantiationsItem::~DesignInstantiationsItem()
    //-----------------------------------------------------------------------------
    DesignInstantiationsItem::~DesignInstantiationsItem()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: DesignInstantiationsItem::getTooltip()
    //-----------------------------------------------------------------------------
    QString DesignInstantiationsItem::getTooltip() const
    {
        return tr("Contains the design instantiations of the component");
    }

    //-----------------------------------------------------------------------------
    // Function: DesignInstantiationsItem::text()
    //-----------------------------------------------------------------------------
    QString DesignInstantiationsItem::text() const
    {
        return tr("Design instantiations");
    }

    //-----------------------------------------------------------------------------
    // Function: DesignInstantiationsItem::editor()
    //-----------------------------------------------------------------------------
    ItemEditor* DesignInstantiationsItem::editor()
    {
        if (!editor_)
        {
            editor_ = new DesignInstantiationsEditor(component_, libHandler_, validator_, 0);
            editor_->setProtection(locked_);

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(editor_, &ItemEditor::signalContentChanged, this, &DesignInstantiationsItem::slotEditorChanged, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(editor_, &ItemEditor::signalChildAdded, this, &DesignInstantiationsItem::slotAddChild, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(editor_, &ItemEditor::signalChildRemoved, this, &DesignInstantiationsItem::slotRemoveChild, Qt::UniqueConnection);
        }
        return editor_;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignInstantiationsItem::createChild()
    //-----------------------------------------------------------------------------
    void DesignInstantiationsItem::createChild(int index)
    {
        QSharedPointer<AL_IPXACTModels::DesignInstantiation> instantiation = component_->getDesignInstantiations()->at(index);

        QSharedPointer<SingleDesignInstantiationItem> child(QSharedPointer<SingleDesignInstantiationItem>(
            new SingleDesignInstantiationItem(model_, libHandler_, component_, instantiation, validator_,
            componentParameterFinder_, referenceCounter_, this)));
        child->setLocked(locked_);

        childItems_.insert(index, child);
    }

}; // end of 'namespace AL_UI'
