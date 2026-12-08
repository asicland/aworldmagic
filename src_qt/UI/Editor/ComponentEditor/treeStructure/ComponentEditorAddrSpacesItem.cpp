#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ComponentEditorAddrSpacesItem.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 09.05.2012
//
// Description:
// The Address spaces-item in the component editor navigation tree.
//-----------------------------------------------------------------------------

#include "ComponentEditorAddrSpacesItem.h"
#include "ComponentEditorAddrSpaceItem.h"

#include <KactusAPI/ResetInterface.h>
#include <KactusAPI/FieldInterface.h>
#include <KactusAPI/RegisterInterface.h>
#include <KactusAPI/AddressBlockInterface.h>
#include <KactusAPI/BusInterfaceInterface.h>

#include <KactusAPI/ParametersInterface.h>

#include <IPXACTModels/Component/Component.h>
#include <IPXACTModels/Component/AddressSpace.h>

#include <KactusAPI/Validators/Component/AddressSpaceValidator.h>
#include <KactusAPI/Validators/Component/MemoryMapBaseValidator.h>
#include <KactusAPI/Validators/Component/AddressBlockValidator.h>
#include <KactusAPI/Validators/Component/SubspaceMapValidator.h>
#include <KactusAPI/Validators/Component/RegisterValidator.h>
#include <KactusAPI/Validators/Component/RegisterFileValidator.h>
#include <KactusAPI/Validators/Component/FieldValidator.h>
#include <KactusAPI/Validators/Component/EnumeratedValueValidator.h>
#include <KactusAPI/Validators/Component/PortMapValidator.h>
#include <KactusAPI/Validators/Component/BusInterfaceValidator.h>
#include <KactusAPI/Validators/common/ParameterValidator.h>

#include <UI/Editor/ComponentEditor/treeStructure/ComponentEditorTreeModel.h>
#include <UI/Editor/ComponentEditor/addressSpaces/addressspaceseditor.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorAddrSpacesItem::ComponentEditorAddrSpacesItem()
    //-----------------------------------------------------------------------------
    ComponentEditorAddrSpacesItem::ComponentEditorAddrSpacesItem(ComponentEditorTreeModel* model,
    AL_KactusAPI::LibraryInterface* libHandler, QSharedPointer<AL_IPXACTModels::Component> component,
    QSharedPointer<ReferenceCounter> referenceCounter, QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
    QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter, 
    QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser, ComponentEditorItem* parent):
    ComponentEditorItem(model, libHandler, component, parent),
    addressSpaces_(component->getAddressSpaces()),
    expressionParser_(expressionParser),
    spaceValidator_(),
    blockInterface_()
    {
        createAddressSpaceValidator();

        setReferenceCounter(referenceCounter);
        setParameterFinder(parameterFinder);
        setExpressionFormatter(expressionFormatter);

        createAddressBlockInterface();

        foreach (QSharedPointer<AL_IPXACTModels::AddressSpace> addrSpace, *addressSpaces_)
        {
            QSharedPointer<ComponentEditorAddrSpaceItem> addrItem(
                new ComponentEditorAddrSpaceItem(addrSpace, model, libHandler, component, referenceCounter_,
                parameterFinder_, expressionFormatter_, expressionParser_, spaceValidator_, blockInterface_, this));	
            childItems_.append(addrItem);
        };
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorAddrSpacesItem::~ComponentEditorAddrSpacesItem()
    //-----------------------------------------------------------------------------
    ComponentEditorAddrSpacesItem::~ComponentEditorAddrSpacesItem()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorAddrSpacesItem::getFont()
    //-----------------------------------------------------------------------------
    QFont ComponentEditorAddrSpacesItem::getFont() const
    {
        QFont font(ComponentEditorItem::getFont());
        font.setBold(!addressSpaces_->empty());
        return font;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorAddrSpacesItem::text()
    //-----------------------------------------------------------------------------
    QString ComponentEditorAddrSpacesItem::text() const
    {
        return tr("Address spaces");
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorAddrSpacesItem::editor()
    //-----------------------------------------------------------------------------
    ItemEditor* ComponentEditorAddrSpacesItem::editor()
    {
        if (!editor_)
        {
            editor_ = new AddressSpacesEditor(component_, libHandler_, parameterFinder_, expressionFormatter_,
                expressionParser_, spaceValidator_);
            editor_->setProtection(locked_);

            // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM slot.
            // Changed: 26.10.2026 — AddressSpacesEditor emits the renamed ItemEditor and editor signals.
            connect(editor_, &AddressSpacesEditor::signalContentChanged, this, &ComponentEditorItem::slotEditorChanged, Qt::UniqueConnection);
            connect(editor_, &AddressSpacesEditor::signalChildAdded, this, &ComponentEditorItem::slotAddChild, Qt::UniqueConnection);
            connect(editor_, &AddressSpacesEditor::signalChildRemoved, this, &ComponentEditorItem::slotRemoveChild, Qt::UniqueConnection);
            connect(editor_, SIGNAL(signalSelectBusInterface(const QString&)),
                model_, SLOT(onSelectBusInterface(const QString&)), Qt::UniqueConnection);

            connect(editor_, SIGNAL(signalAubChangedOnRow(int)),
                this, SLOT(addressUnitBitsChangedInRow(int)), Qt::UniqueConnection);

            connectItemEditorToReferenceCounter();
        }
        return editor_;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorAddrSpacesItem::getTooltip()
    //-----------------------------------------------------------------------------
    QString ComponentEditorAddrSpacesItem::getTooltip() const
    {
        return tr("Contains the address spaces specified for the component");
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorAddrSpacesItem::createChild()
    //-----------------------------------------------------------------------------
    void ComponentEditorAddrSpacesItem::createChild( int index )
    {
        QSharedPointer<ComponentEditorAddrSpaceItem> addrItem(new ComponentEditorAddrSpaceItem(
            addressSpaces_->at(index), model_, libHandler_, component_, referenceCounter_, parameterFinder_,
            expressionFormatter_, expressionParser_, spaceValidator_, blockInterface_, this));
        addrItem->setLocked(locked_);
        childItems_.insert(index, addrItem);
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditoraddrspacesitem::createAddressSpaceValidator()
    //-----------------------------------------------------------------------------
    void ComponentEditorAddrSpacesItem::createAddressSpaceValidator()
    {
        QSharedPointer<AL_KactusAPI::Validator::ParameterValidator> parameterValidator (new AL_KactusAPI::Validator::ParameterValidator(expressionParser_,
            component_->getChoices()));
        QSharedPointer<AL_KactusAPI::Validator::EnumeratedValueValidator> enumValidator (new AL_KactusAPI::Validator::EnumeratedValueValidator(expressionParser_));
        QSharedPointer<AL_KactusAPI::Validator::FieldValidator> fieldValidator (
            new AL_KactusAPI::Validator::FieldValidator(expressionParser_, enumValidator, parameterValidator));
        QSharedPointer<AL_KactusAPI::Validator::RegisterValidator> registerValidator(
            new AL_KactusAPI::Validator::RegisterValidator(expressionParser_, fieldValidator, parameterValidator));

        QSharedPointer<AL_KactusAPI::Validator::RegisterFileValidator> registerFileValidator(
            new AL_KactusAPI::Validator::RegisterFileValidator(expressionParser_, registerValidator, parameterValidator));


        QSharedPointer<AL_KactusAPI::Validator::AddressBlockValidator> blockValidator(
            new AL_KactusAPI::Validator::AddressBlockValidator(expressionParser_, registerValidator,registerFileValidator, parameterValidator));
        QSharedPointer<AL_KactusAPI::Validator::SubspaceMapValidator> subspaceValidator(
            new AL_KactusAPI::Validator::SubspaceMapValidator(expressionParser_, parameterValidator));

        QSharedPointer<AL_KactusAPI::Validator::MemoryMapBaseValidator> localMapValidator(
            new AL_KactusAPI::Validator::MemoryMapBaseValidator(expressionParser_, blockValidator, subspaceValidator));

        QSharedPointer<AL_KactusAPI::Validator::AddressSpaceValidator> addressSpaceValidator(
            new AL_KactusAPI::Validator::AddressSpaceValidator(expressionParser_, localMapValidator, parameterValidator));

        spaceValidator_ = addressSpaceValidator;
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditoraddrspacesitem::addressUnitBitsChangedInRow()
    //-----------------------------------------------------------------------------
    void ComponentEditorAddrSpacesItem::addressUnitBitsChangedInRow(int spaceIndex)
    {
        QSharedPointer<ComponentEditorAddrSpaceItem> childSpace = 
            qobject_cast<QSharedPointer<ComponentEditorAddrSpaceItem> > ( child(spaceIndex) );

        if (!childSpace.isNull())
        {
            childSpace->changeAdressUnitBitsOnAddressBlocks();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditoraddrspacesitem::createAddressBlockInterface()
    //-----------------------------------------------------------------------------
    void ComponentEditorAddrSpacesItem::createAddressBlockInterface()
    {
        QSharedPointer<AL_KactusAPI::Validator::AddressBlockValidator> blockValidator =
            spaceValidator_->getLocalMemoryMapValidator()->getAddressBlockValidator();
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

        blockInterface_ = new AL_KactusAPI::AddressBlockInterface(blockValidator, expressionParser_, expressionFormatter_,
            busInterface, registerInterface, parameterInterface);
    }


    //-----------------------------------------------------------------------------
    // Function: ComponentEditorAddrSpacesItem::createInterfaceForBus()
    //-----------------------------------------------------------------------------
    AL_KactusAPI::BusInterfaceInterface* ComponentEditorAddrSpacesItem::createInterfaceForBus(
    QSharedPointer<AL_KactusAPI::Validator::ParameterValidator> parameterValidator)
    {
        QSharedPointer<AL_KactusAPI::Validator::PortMapValidator> portMapValidator(
            new AL_KactusAPI::Validator::PortMapValidator(expressionParser_, component_->getPorts(), libHandler_));
        QSharedPointer<AL_KactusAPI::Validator::BusInterfaceValidator> busValidator(new AL_KactusAPI::Validator::BusInterfaceValidator(expressionParser_,
            component_->getChoices(), component_->getViews(), component_->getPorts(), component_->getAddressSpaces(),
            component_->getMemoryMaps(), component_->getBusInterfaces(), component_->getFileSets(),
            component_->getRemapStates(), portMapValidator, parameterValidator, libHandler_));

        AL_KactusAPI::BusInterfaceInterface* busInterface(
            new AL_KactusAPI::BusInterfaceInterface(busValidator, expressionParser_, expressionFormatter_));

        return busInterface;
    }

}; // end of 'namespace AL_UI'
