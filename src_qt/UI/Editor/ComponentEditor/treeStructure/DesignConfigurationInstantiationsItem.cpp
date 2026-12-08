#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: DesignConfigurationInstantiationsItem.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 25.01.2016
//
// Description:
// The Instantiations-item in the component editor's navigation tree.
//-----------------------------------------------------------------------------

#include "DesignConfigurationInstantiationsItem.h"

#include "SingleDesignConfigurationInstantiationItem.h"









#include <UI/Editor/ComponentEditor/common/DesignConfigurationInstantiationParameterFinder.h>
#include <UI/Editor/ComponentEditor/instantiations/DesignConfigurationInstantiationsEditor.h>
#include <UI/Editor/ComponentEditor/referenceCounter/ParameterReferenceCounter.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: DesignConfigurationInstantiationsItem::DesignConfigurationInstantiationsItem()
    //-----------------------------------------------------------------------------
    DesignConfigurationInstantiationsItem::DesignConfigurationInstantiationsItem(ComponentEditorTreeModel* model,
        AL_KactusAPI::LibraryInterface* libHandler, QSharedPointer<AL_IPXACTModels::Component> component,
        QSharedPointer<AL_KactusAPI::Validator::InstantiationsValidator> validator, QSharedPointer<ReferenceCounter> referenceCounter,
        QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder, QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
        QSharedPointer<AL_KactusAPI::ExpressionParser> /*expressionParser*/, ComponentEditorItem* parent):
    ComponentEditorItem(model, libHandler, component, parent),
        validator_(validator)
    {
        setParameterFinder(parameterFinder);
        setExpressionFormatter(expressionFormatter);

        setObjectName(tr("DesignConfigurationInstantiationsItem"));

        setReferenceCounter(referenceCounter);

        foreach(QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation> instantiation,
            *component->getDesignConfigurationInstantiations())
        {
            QSharedPointer<AL_KactusAPI::MultipleParameterFinder> instantiationMultiFinder =
                QSharedPointer<AL_KactusAPI::MultipleParameterFinder>(new AL_KactusAPI::MultipleParameterFinder);
            instantiationMultiFinder->addFinder(parameterFinder);
            instantiationMultiFinder->addFinder(QSharedPointer<DesignConfigurationInstantiationParameterFinder>
                (new DesignConfigurationInstantiationParameterFinder(instantiation)));

            QSharedPointer<ParameterReferenceCounter> instantiationReferenceCounter =
                QSharedPointer<ParameterReferenceCounter>(new ParameterReferenceCounter(instantiationMultiFinder));
            QSharedPointer<AL_KactusAPI::ExpressionFormatter> instantiationFormatter =
                QSharedPointer<AL_KactusAPI::ExpressionFormatter>(new AL_KactusAPI::ExpressionFormatter(instantiationMultiFinder));

            QSharedPointer<ComponentEditorItem> childItem(new SingleDesignConfigurationInstantiationItem(model,
                libHandler, component, instantiationReferenceCounter, instantiation, validator,
                instantiationMultiFinder, instantiationFormatter, this));
            childItems_.append(childItem);

            connect(childItem.data(), SIGNAL(openReferenceTree(QString const&, QString const&)),
                this, SIGNAL(openReferenceTree(QString const&, QString const&)), Qt::UniqueConnection);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: DesignConfigurationInstantiationsItem::~DesignConfigurationInstantiationsItem()
    //-----------------------------------------------------------------------------
    DesignConfigurationInstantiationsItem::~DesignConfigurationInstantiationsItem()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: DesignConfigurationInstantiationsItem::getTooltip()
    //-----------------------------------------------------------------------------
    QString DesignConfigurationInstantiationsItem::getTooltip() const
    {
        return tr("Contains the design configuration instantiations of the component");
    }

    //-----------------------------------------------------------------------------
    // Function: DesignConfigurationInstantiationsItem::text()
    //-----------------------------------------------------------------------------
    QString DesignConfigurationInstantiationsItem::text() const
    {
        return tr("Design configuration instantiations");
    }

    //-----------------------------------------------------------------------------
    // Function: DesignConfigurationInstantiationsItem::editor()
    //-----------------------------------------------------------------------------
    ItemEditor* DesignConfigurationInstantiationsItem::editor()
    {
        if (!editor_)
        {
            editor_ = new DesignConfigurationInstantiationsEditor(component_, libHandler_, validator_, 0);
            editor_->setProtection(locked_);

            // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
            connect(editor_, &ItemEditor::signalContentChanged, this, &DesignConfigurationInstantiationsItem::slotEditorChanged, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(editor_, &ItemEditor::signalChildAdded, this, &DesignConfigurationInstantiationsItem::slotAddChild, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(editor_, &ItemEditor::signalChildRemoved, this, &DesignConfigurationInstantiationsItem::slotRemoveChild, Qt::UniqueConnection);
        }
        return editor_;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignConfigurationInstantiationsItem::createChild()
    //-----------------------------------------------------------------------------
    void DesignConfigurationInstantiationsItem::createChild(int index)
    {
#ifdef __AL_AWM_MODIFY__
        Q_ASSERT(false);
#else
        QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation> instantiation = 
            component_->getDesignConfigurationInstantiations()->at(index);

        QSharedPointer<AL_KactusAPI::MultipleParameterFinder> instantiationMultiFinder =
            QSharedPointer<AL_KactusAPI::MultipleParameterFinder>(new AL_KactusAPI::MultipleParameterFinder);
        instantiationMultiFinder->addFinder(parameterFinder_);
        instantiationMultiFinder->addFinder(QSharedPointer<DesignConfigurationInstantiationParameterFinder>
            (new DesignConfigurationInstantiationParameterFinder(instantiation)));

        QSharedPointer<ParameterReferenceCounter> instantiationCounter =
            QSharedPointer<ParameterReferenceCounter>(new ParameterReferenceCounter(instantiationMultiFinder));
        QSharedPointer<AL_KactusAPI::ExpressionFormatter> instantiationFormatter =
            QSharedPointer<AL_KactusAPI::ExpressionFormatter>(new AL_KactusAPI::ExpressionFormatter(instantiationMultiFinder));

        QSharedPointer<SingleDesignConfigurationInstantiationItem> child(
            QSharedPointer<SingleDesignConfigurationInstantiationItem>(new SingleDesignConfigurationInstantiationItem(
            model_, libHandler_, component_, instantiationCounter, instantiation, validator_, instantiationMultiFinder,
            instantiationFormatter, this)));
        child->setLocked(locked_);

        connect(child.data(), SIGNAL(openReferenceTree(QString const&, QString const&)),
            this, SIGNAL(openReferenceTree(QString const&, QString const&)), Qt::UniqueConnection);

        childItems_.insert(index, child);
#endif
    }

}; // end of 'namespace AL_UI'
