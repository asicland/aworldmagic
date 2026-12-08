#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: InstantiationsItem.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 25.01.2016
//
// Description:
// The Instantiations-item in the component editor's navigation tree.
//-----------------------------------------------------------------------------

#include "InstantiationsItem.h"

#include "ComponentInstantiationsItem.h"
#include "DesignInstantiationsItem.h"
#include "DesignConfigurationInstantiationsItem.h"

#include <KactusAPI/IPXactSystemVerilogParser.h>
#include <KactusAPI/MultipleParameterFinder.h>
#include <KactusAPI/ComponentInstantiationParameterFinder.h>
#include <KactusAPI/ParametersInterface.h>
#include <KactusAPI/FileBuilderInterface.h>
#include <KactusAPI/FileSetInterface.h>
#include <KactusAPI/FileInterface.h>
#include <KactusAPI/ComponentInstantiationInterface.h>
#include <KactusAPI/ModuleParameterInterface.h>

// Changed: 06.10.2026 — Validators moved from IPXACTModels to KactusAPI.
#include <KactusAPI/Validators/common/ParameterValidator.h>
#include <IPXACTModels/Component/Component.h>
#include <KactusAPI/Validators/Component/InstantiationsValidator.h>
#include <KactusAPI/Validators/Component/FileValidator.h>
#include <KactusAPI/Validators/Component/FileSetValidator.h>

#include <UI/Editor/ComponentEditor/instantiations/InstantiationsEditor.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: InstantiationsItem::InstantiationsItem()
    // Changed: 06.10.2026 — Qualify AWM library, component, and validator types so this
    // parent matches the already-ported child instantiation items.
    //-----------------------------------------------------------------------------
    InstantiationsItem::InstantiationsItem(ComponentEditorTreeModel* model,
        AL_KactusAPI::LibraryInterface* libHandler,
        QSharedPointer<AL_IPXACTModels::Component> component,
        QSharedPointer<ReferenceCounter> referenceCounter,
        QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
        QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
        QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
        ComponentEditorItem* parent) :
    ComponentEditorItem(model, libHandler, component, parent),
        expressionParser_(expressionParser),
        validator_(new AL_KactusAPI::Validator::InstantiationsValidator(expressionParser, component->getFileSets(),
            QSharedPointer<AL_KactusAPI::Validator::ParameterValidator>(
                new AL_KactusAPI::Validator::ParameterValidator(expressionParser, component->getChoices())),
            libHandler)),
        componentInstantiationsItem_(0),
        designConfigurationInstantiationsItem_(
            new DesignConfigurationInstantiationsItem(model, libHandler, component, validator_, referenceCounter,
                parameterFinder, expressionFormatter, expressionParser, this)),
        designInstantiationsItem_(new DesignInstantiationsItem(model, libHandler, component, validator_, parameterFinder,
            referenceCounter, this)),
        componentInstantiationInterface_()
    {
        setParameterFinder(parameterFinder);
        setExpressionFormatter(expressionFormatter);

        setObjectName(tr("InstantiationsItem"));

        setReferenceCounter(referenceCounter);

        constructInterfaces();

        componentInstantiationsItem_ = QSharedPointer<ComponentInstantiationsItem>(new ComponentInstantiationsItem(
            model, libHandler, component, validator_, referenceCounter, parameterFinder, expressionFormatter,
            expressionParser, componentInstantiationInterface_, this));

        connect(componentInstantiationsItem_.data(), SIGNAL(openReferenceTree(QString const&, QString const&)),
            this, SIGNAL(openReferenceTree(QString const&, QString const&)), Qt::UniqueConnection);

        connect(designConfigurationInstantiationsItem_.data(), SIGNAL(openReferenceTree(QString const&, QString const&)),
            this, SIGNAL(openReferenceTree(QString const&, QString const&)), Qt::UniqueConnection);

        childItems_.append(componentInstantiationsItem_);
        childItems_.append(designConfigurationInstantiationsItem_);
        childItems_.append(designInstantiationsItem_);
    }

    //-----------------------------------------------------------------------------
    // Function: InstantiationsItem::~InstantiationsItem()
    //-----------------------------------------------------------------------------
    InstantiationsItem::~InstantiationsItem()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: InstantiationsItem::getTooltip()
    //-----------------------------------------------------------------------------
    QString InstantiationsItem::getTooltip() const
    {
        return tr("Contains the instantiations of the component");
    }

    //-----------------------------------------------------------------------------
    // Function: InstantiationsItem::getFont()
    //-----------------------------------------------------------------------------
    QFont InstantiationsItem::getFont() const
    {
        QFont font(ComponentEditorItem::getFont());
        font.setBold(!component_->getComponentInstantiations()->isEmpty() || 
            !component_->getDesignConfigurationInstantiations()->isEmpty() ||
            !component_->getDesignInstantiations()->isEmpty());
        return font;
    }

    //-----------------------------------------------------------------------------
    // Function: InstantiationsItem::text()
    //-----------------------------------------------------------------------------
    QString InstantiationsItem::text() const
    {
        return tr("Instantiations");
    }

    //-----------------------------------------------------------------------------
    // Function: InstantiationsItem::editor()
    //-----------------------------------------------------------------------------
    ItemEditor* InstantiationsItem::editor()
    {
        if (!editor_)
        {
            editor_ = new InstantiationsEditor(
                component_, parameterFinder_, libHandler_, validator_, componentInstantiationInterface_);
            editor_->setProtection(locked_);
     
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(editor_, &ItemEditor::signalContentChanged, this, &InstantiationsItem::slotEditorChanged, Qt::UniqueConnection);

            // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM slot.
            connect(static_cast<InstantiationsEditor*>(editor_), &InstantiationsEditor::componentInstanceAdded,
                componentInstantiationsItem_.data(), &ComponentEditorItem::slotAddChild);
            // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM slot.
            connect(static_cast<InstantiationsEditor*>(editor_), &InstantiationsEditor::componentInstanceRemoved,
                componentInstantiationsItem_.data(), &ComponentEditorItem::slotRemoveChild);

            // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM slot.
            connect(static_cast<InstantiationsEditor*>(editor_), &InstantiationsEditor::designConfigurationInstanceAdded,
                designConfigurationInstantiationsItem_.data(), &ComponentEditorItem::slotAddChild);
            // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM slot.
            connect(static_cast<InstantiationsEditor*>(editor_), &InstantiationsEditor::designConfigurationInstanceRemoved,
                designConfigurationInstantiationsItem_.data(), &ComponentEditorItem::slotRemoveChild);

            // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM slot.
            connect(static_cast<InstantiationsEditor*>(editor_), &InstantiationsEditor::designInstanceAdded,
                designInstantiationsItem_.data(), &ComponentEditorItem::slotAddChild);
            // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM slot.
            connect(static_cast<InstantiationsEditor*>(editor_), &InstantiationsEditor::designInstanceRemoved,
                designInstantiationsItem_.data(), &ComponentEditorItem::slotRemoveChild);

            connectItemEditorToReferenceCounter();
        }
        return editor_;
    }

    //-----------------------------------------------------------------------------
    // Function: InstantiationsItem::createChild()
    //-----------------------------------------------------------------------------
    void InstantiationsItem::createChild(int)
    {
        // No new children allowed.
    }

    //-----------------------------------------------------------------------------
    // Function: InstantiationsItem::constructInterfaces()
    // Changed: 06.10.2026 — Use AL_KactusAPI interfaces and AL_KactusAPI::Validator
    // types. ParameterValidator stays the two-argument AWM constructor.
    //-----------------------------------------------------------------------------
    void InstantiationsItem::constructInterfaces()
    {
        QSharedPointer<AL_KactusAPI::ComponentInstantiationParameterFinder> instantiationParameterFinder(
            new AL_KactusAPI::ComponentInstantiationParameterFinder(
                QSharedPointer<AL_IPXACTModels::ComponentInstantiation>()));

        QSharedPointer<AL_KactusAPI::MultipleParameterFinder> cimpFinder =
            QSharedPointer<AL_KactusAPI::MultipleParameterFinder>(new AL_KactusAPI::MultipleParameterFinder);
        cimpFinder->addFinder(parameterFinder_);
        cimpFinder->addFinder(instantiationParameterFinder);

        QSharedPointer<AL_KactusAPI::IPXactSystemVerilogParser> cimpParser =
            QSharedPointer<AL_KactusAPI::IPXactSystemVerilogParser>(
                new AL_KactusAPI::IPXactSystemVerilogParser(cimpFinder));

        QSharedPointer<AL_KactusAPI::Validator::ParameterValidator> validator(
            new AL_KactusAPI::Validator::ParameterValidator(cimpParser, component_->getChoices()));

        QSharedPointer<AL_KactusAPI::ExpressionFormatter> moduleFormatter(
            new AL_KactusAPI::ExpressionFormatter(cimpFinder));

        AL_KactusAPI::ParametersInterface* parameterInterface =
            new AL_KactusAPI::ParametersInterface(validator, cimpParser, moduleFormatter);


        AL_KactusAPI::ModuleParameterInterface* moduleParameterInterface =
            new AL_KactusAPI::ModuleParameterInterface(
                validator, cimpParser, moduleFormatter, instantiationParameterFinder);

        AL_KactusAPI::FileBuilderInterface* fileBuilderInterface =
            new AL_KactusAPI::FileBuilderInterface(cimpParser, moduleFormatter);

        QSharedPointer<AL_KactusAPI::Validator::FileValidator> fileValidator(
            new AL_KactusAPI::Validator::FileValidator(expressionParser_));
        AL_KactusAPI::FileInterface* fileInterface =
            new AL_KactusAPI::FileInterface(fileValidator, expressionParser_, moduleFormatter);

        QSharedPointer<AL_KactusAPI::Validator::FileSetValidator> fileSetValidator(
            new AL_KactusAPI::Validator::FileSetValidator(fileValidator, expressionParser_));
        AL_KactusAPI::FileSetInterface* fileSetInterface = new AL_KactusAPI::FileSetInterface(
            fileSetValidator, expressionParser_, moduleFormatter, fileInterface, fileBuilderInterface);

        fileSetInterface->setFileSets(component_->getFileSets());

        componentInstantiationInterface_ = new AL_KactusAPI::ComponentInstantiationInterface(validator_, cimpParser,
            moduleFormatter, parameterInterface, moduleParameterInterface, fileBuilderInterface, fileSetInterface);
    }

}; // end of 'namespace AL_UI'
