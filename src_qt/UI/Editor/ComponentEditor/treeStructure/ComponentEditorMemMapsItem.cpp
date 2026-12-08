#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ComponentEditorMemMapsItem.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 09.05.2012
//
// Description:
// The Memory maps-item in the component navigation tree.
//-----------------------------------------------------------------------------

#include "ComponentEditorMemMapsItem.h"
#include "ComponentEditorMemMapItem.h"

#include <KactusAPI/ResetInterface.h>
#include <KactusAPI/FieldInterface.h>
#include <KactusAPI/RegisterInterface.h>
#include <KactusAPI/AddressBlockInterface.h>
#include <KactusAPI/MemoryMapInterface.h>
#include <KactusAPI/SubspaceMapInterface.h>
#include <KactusAPI/ParametersInterface.h>
#include <KactusAPI/BusInterfaceInterface.h>

#include <IPXACTModels/Component/MemoryMap.h>
#include <KactusAPI/Validators/Component/BusInterfaceValidator.h>
#include <KactusAPI/Validators/Component/PortMapValidator.h>
#include <KactusAPI/Validators/Component/SubspaceMapValidator.h>
#include <KactusAPI/Validators/Component/MemoryMapValidator.h>
#include <KactusAPI/Validators/Component/AddressBlockValidator.h>
#include <KactusAPI/Validators/Component/RegisterValidator.h>
#include <KactusAPI/Validators/Component/RegisterFileValidator.h>
#include <KactusAPI/Validators/Component/FieldValidator.h>
#include <KactusAPI/Validators/Component/EnumeratedValueValidator.h>
#include <KactusAPI/Validators/common/ParameterValidator.h>

#include <UI/Editor/ComponentEditor/treeStructure/ComponentEditorTreeModel.h>
#include <UI/Editor/ComponentEditor/memoryMaps/memorymapseditor.h>
#include <UI/Editor/ComponentEditor/memoryMaps/memoryMapsVisualizer/MemoryMapsVisualizer.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: componenteditormemmapsitem::ComponentEditorMemMapsItem()
    //-----------------------------------------------------------------------------
    ComponentEditorMemMapsItem::ComponentEditorMemMapsItem(ComponentEditorTreeModel* model,
        AL_KactusAPI::LibraryInterface* libHandler, QSharedPointer<AL_IPXACTModels::Component> component,
        QSharedPointer<ReferenceCounter> referenceCounter, QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
        QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter, QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
        ComponentEditorItem* parent ):
    ComponentEditorItem(model, libHandler, component, parent),
        memoryMaps_(component->getMemoryMaps()),
        visualizer_(nullptr),
        expressionParser_(expressionParser),
        memoryMapValidator_(),
        mapInterface_()
    {
        createMemoryMapValidator();

        setReferenceCounter(referenceCounter);
        setParameterFinder(parameterFinder);
        setExpressionFormatter(expressionFormatter);

        createMemoryMapInterface();

        setObjectName(tr("ComponentEditorMemMapsItem"));

        const int childCount = memoryMaps_->count();
        for (int i = 0; i < childCount; ++i)
        {
            ComponentEditorMemMapsItem::createChild(i);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditormemmapsitem::getFont()
    //-----------------------------------------------------------------------------
    QFont ComponentEditorMemMapsItem::getFont() const
    {
        QFont font(ComponentEditorItem::getFont());
        font.setBold(!memoryMaps_->isEmpty());
        return font;
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditormemmapsitem::text()
    //-----------------------------------------------------------------------------
    QString ComponentEditorMemMapsItem::text() const
    {
        return tr("Memory maps");
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditormemmapsitem::editor()
    //-----------------------------------------------------------------------------
    ItemEditor* ComponentEditorMemMapsItem::editor()
    {
        if (!editor_)
        {
            editor_ =
                new MemoryMapsEditor(mapInterface_, component_, parameterFinder_, expressionParser_, libHandler_);
            editor_->setProtection(locked_);
            // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM slot.
            // Changed: 26.10.2026 — MemoryMapsEditor emits the renamed ItemEditor and editor signals.
            connect(editor_, &MemoryMapsEditor::signalContentChanged, this, &ComponentEditorItem::slotEditorChanged, Qt::UniqueConnection);
            connect(editor_, SIGNAL(graphicsChanged()), this, SLOT(onGraphicsChanged()), Qt::UniqueConnection);
            connect(editor_, &MemoryMapsEditor::signalChildAdded, this, &ComponentEditorItem::slotAddChild, Qt::UniqueConnection);
            connect(editor_, &MemoryMapsEditor::signalChildRemoved, this, &ComponentEditorItem::slotRemoveChild, Qt::UniqueConnection);
            connect(editor_, SIGNAL(signalSelectBusInterface(const QString&)),
                model_, SLOT(onSelectBusInterface(const QString&)), Qt::UniqueConnection);

            connect(editor_, SIGNAL(signalChangeInAddressUnitBitsOnRow(int)), 
                this, SLOT(addressUnitBitsChangedOnMemoryMap(int)), Qt::UniqueConnection);

            connect(editor_, SIGNAL(signalMemoryRemapAdded(int, QString const&)),
                this, SIGNAL(memoryRemapAdded(int, QString const&)), Qt::UniqueConnection);

            connect(editor_, SIGNAL(signalMemoryRemapRemoved(int, QString const&)),
                this, SIGNAL(memoryRemapRemoved(int, QString const&)), Qt::UniqueConnection);

            connect(editor_, SIGNAL(signalMemoryMapNameChanged(QString const&, QString const&)),
                this, SIGNAL(memoryMapNameChanged(QString const&, QString const&)), Qt::UniqueConnection);
            connect(editor_, SIGNAL(signalMemoryRemapNameChanged(QString const&, QString const&, QString const&)),
                this, SIGNAL(memoryRemapNameChanged(QString const&, QString const&, QString const&)),
                Qt::UniqueConnection);

            connectItemEditorToReferenceCounter();
        }
        return editor_;
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditormemmapsitem::getTooltip()
    //-----------------------------------------------------------------------------
    QString ComponentEditorMemMapsItem::getTooltip() const
    {
        return tr("Contains the memory maps of the component");
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditormemmapsitem::createChild()
    //-----------------------------------------------------------------------------
    void ComponentEditorMemMapsItem::createChild( int index )
    {
        QSharedPointer<ComponentEditorMemMapItem> memoryMapItem(new ComponentEditorMemMapItem(memoryMaps_->at(index),
            model_, libHandler_, component_, referenceCounter_, parameterFinder_, expressionFormatter_,
            expressionParser_, memoryMapValidator_, mapInterface_, this));
        memoryMapItem->setLocked(locked_);
        childItems_.insert(index, memoryMapItem);
        
        connect(this, SIGNAL(memoryRemapAdded(int, QString const&)),
            memoryMapItem.data(), SLOT(onMemoryRemapAdded(int, QString const&)), Qt::UniqueConnection);

        connect(this, SIGNAL(memoryRemapRemoved(int, QString const&)),
            memoryMapItem.data(), SLOT(onMemoryRemapRemoved(int, QString const&)), Qt::UniqueConnection);

        connect(this, SIGNAL(memoryMapNameChanged(QString const&, QString const&)),
            memoryMapItem.data(), SIGNAL(memoryMapNameChanged(QString const&, QString const&)),
            Qt::UniqueConnection);
        connect(this, SIGNAL(memoryRemapNameChanged(QString const&, QString const&, QString const&)),
            memoryMapItem.data(), SIGNAL(memoryRemapNameChanged(QString const&, QString const&, QString const&)),
            Qt::UniqueConnection);

    }

    //-----------------------------------------------------------------------------
    // Function: componenteditormemmapsitem::visualizer()
    //-----------------------------------------------------------------------------
    ItemVisualizer* ComponentEditorMemMapsItem::visualizer()
    {
        return nullptr;
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditormemmapsitem::addressUnitBitsChangedOnMemoryMap()
    //-----------------------------------------------------------------------------
    void ComponentEditorMemMapsItem::addressUnitBitsChangedOnMemoryMap(int memoryMapIndex)
    {
        QSharedPointer<ComponentEditorMemMapItem> childMemoryMap = 
            qobject_cast<QSharedPointer<ComponentEditorMemMapItem> > ( child(memoryMapIndex) );
        
        if (!childMemoryMap.isNull())
        {
            childMemoryMap->changeAdressUnitBitsOnAddressBlocks();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditormemmapsitem::createMemoryMapValidator()
    //-----------------------------------------------------------------------------
    void ComponentEditorMemMapsItem::createMemoryMapValidator()
    {
        QSharedPointer<AL_KactusAPI::Validator::ParameterValidator> parameterValidator (
            new AL_KactusAPI::Validator::ParameterValidator(expressionParser_, component_->getChoices()));
        QSharedPointer<AL_KactusAPI::Validator::EnumeratedValueValidator> enumValidator (new AL_KactusAPI::Validator::EnumeratedValueValidator(expressionParser_));
        QSharedPointer<AL_KactusAPI::Validator::FieldValidator> fieldValidator (
            new AL_KactusAPI::Validator::FieldValidator(expressionParser_, enumValidator, parameterValidator));
        QSharedPointer<AL_KactusAPI::Validator::RegisterValidator> registerValidator (
            new AL_KactusAPI::Validator::RegisterValidator(expressionParser_, fieldValidator, parameterValidator));
        QSharedPointer<AL_KactusAPI::Validator::RegisterFileValidator> registerFileValidator (
            new AL_KactusAPI::Validator::RegisterFileValidator(expressionParser_, registerValidator, parameterValidator));

        QSharedPointer<AL_KactusAPI::Validator::AddressBlockValidator> addressBlockValidator (
            new AL_KactusAPI::Validator::AddressBlockValidator(expressionParser_, registerValidator,registerFileValidator, parameterValidator));

        QSharedPointer<AL_KactusAPI::Validator::SubspaceMapValidator> subspaceValidator(
            new AL_KactusAPI::Validator::SubspaceMapValidator(expressionParser_, parameterValidator));

        QSharedPointer<AL_KactusAPI::Validator::MemoryMapValidator> memoryMapValidator(new AL_KactusAPI::Validator::MemoryMapValidator(
            expressionParser_, addressBlockValidator, subspaceValidator, component_));

        memoryMapValidator_ = memoryMapValidator;

        memoryMapValidator_->componentChange(component_);
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditormemmapsitem::createMemoryMapInterface()
    //-----------------------------------------------------------------------------
    void ComponentEditorMemMapsItem::createMemoryMapInterface()
    {
        QSharedPointer<AL_KactusAPI::Validator::SubspaceMapValidator> subspaceValidator = memoryMapValidator_->getSubspaceValidator();
        QSharedPointer<AL_KactusAPI::Validator::AddressBlockValidator> blockValidator = memoryMapValidator_->getAddressBlockValidator();
        QSharedPointer<AL_KactusAPI::Validator::RegisterValidator> registerValidator = blockValidator->getRegisterValidator();
        QSharedPointer<AL_KactusAPI::Validator::FieldValidator> fieldValidator = registerValidator->getFieldValidator();

        QSharedPointer<AL_KactusAPI::Validator::ParameterValidator> parameterValidator(new AL_KactusAPI::Validator::ParameterValidator(expressionParser_,
            component_->getChoices()));

        AL_KactusAPI::ParametersInterface* parameterInterface(
            new AL_KactusAPI::ParametersInterface(parameterValidator, expressionParser_, expressionFormatter_));

        AL_KactusAPI::ResetInterface* resetInterface(new AL_KactusAPI::ResetInterface(fieldValidator, expressionParser_, expressionFormatter_));
        AL_KactusAPI::FieldInterface* fieldInterface(
            new AL_KactusAPI::FieldInterface(fieldValidator, expressionParser_, expressionFormatter_, resetInterface));
        AL_KactusAPI::RegisterInterface* registerInterface(
            new AL_KactusAPI::RegisterInterface(registerValidator, expressionParser_, expressionFormatter_, fieldInterface));

        AL_KactusAPI::BusInterfaceInterface* busInterface = createInterfaceForBus(parameterValidator);

        AL_KactusAPI::AddressBlockInterface* blockInterface(new AL_KactusAPI::AddressBlockInterface(blockValidator, expressionParser_,
            expressionFormatter_, busInterface, registerInterface, parameterInterface));
        AL_KactusAPI::SubspaceMapInterface* subspaceInterface(new AL_KactusAPI::SubspaceMapInterface(
            subspaceValidator, expressionParser_, expressionFormatter_, busInterface, parameterInterface));

        mapInterface_ =
            new AL_KactusAPI::MemoryMapInterface(memoryMapValidator_, expressionParser_, expressionFormatter_);
        mapInterface_->setAddressBlockInterface(blockInterface);
        mapInterface_->setSubspaceMapInterface(subspaceInterface);
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditormemmapsitem::createInterfaceForBus()
    //-----------------------------------------------------------------------------
    AL_KactusAPI::BusInterfaceInterface* ComponentEditorMemMapsItem::createInterfaceForBus(
        QSharedPointer<AL_KactusAPI::Validator::ParameterValidator> parameterValidator)
    {
        QSharedPointer<AL_KactusAPI::Validator::PortMapValidator> portMapValidator(
            new AL_KactusAPI::Validator::PortMapValidator(expressionParser_, component_->getPorts(), libHandler_));
        QSharedPointer<AL_KactusAPI::Validator::BusInterfaceValidator> busValidator(new AL_KactusAPI::Validator::BusInterfaceValidator(expressionParser_,
            component_->getChoices(), component_->getViews(), component_->getPorts(), component_->getAddressSpaces(),
            memoryMaps_, component_->getBusInterfaces(), component_->getFileSets(), component_->getRemapStates(),
            portMapValidator, parameterValidator, libHandler_));

        AL_KactusAPI::BusInterfaceInterface* busInterface(
            new AL_KactusAPI::BusInterfaceInterface(busValidator, expressionParser_, expressionFormatter_));

        return busInterface;
    }

}; // end of 'namespace AL_UI'
