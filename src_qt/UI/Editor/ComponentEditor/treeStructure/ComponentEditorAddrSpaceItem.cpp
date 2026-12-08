#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ComponentEditorAddrSpaceItem.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 10.05.2012
//
// Description:
// The item for a single address space in the component editor's navigation tree.
//-----------------------------------------------------------------------------

#include "ComponentEditorAddrSpaceItem.h"
#include "ComponentEditorAddrBlockItem.h"

#include <KactusAPI/ExpressionParser.h>
#include <KactusAPI/AddressBlockInterface.h>

#include <IPXACTModels/Component/Component.h>
#include <IPXACTModels/Component/AddressSpace.h>
#include <IPXACTModels/Component/MemoryMapBase.h>
#include <IPXACTModels/Component/MemoryBlockBase.h>
#include <IPXACTModels/Component/AddressBlock.h>

#include <KactusAPI/Validators/Component/AddressSpaceValidator.h>
#include <KactusAPI/Validators/Component/MemoryMapBaseValidator.h>
#include <KactusAPI/Validators/Component/AddressBlockValidator.h>

#include <UI/Editor/ComponentEditor/addressSpaces/localMemoryMap/localMemoryMapGraphItem.h>
#include <UI/Editor/ComponentEditor/addressSpaces/addressSpaceVisualizer/addressspacevisualizer.h>
#include <UI/Editor/ComponentEditor/memoryMaps/memoryMapsVisualizer/MemoryMapsVisualizer.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorAddrSpaceItem::ComponentEditorAddrSpaceItem()
    //-----------------------------------------------------------------------------
    ComponentEditorAddrSpaceItem::ComponentEditorAddrSpaceItem(QSharedPointer<AL_IPXACTModels::AddressSpace> addrSpace,
    ComponentEditorTreeModel* model, AL_KactusAPI::LibraryInterface* libHandler, QSharedPointer<AL_IPXACTModels::Component> component,
    QSharedPointer<ReferenceCounter> referenceCounter, QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
    QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter, QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
    QSharedPointer<AL_KactusAPI::Validator::AddressSpaceValidator> addressSpaceValidator, AL_KactusAPI::AddressBlockInterface* blockInterface,
    ComponentEditorItem* parent):
    ComponentEditorItem(model, libHandler, component, parent),
    addrSpace_(addrSpace),
    localMemMapVisualizer_(new MemoryMapsVisualizer()),
    addrSpaceVisualizer_(new AddressSpaceVisualizer(addrSpace, expressionParser)),
    expressionParser_(expressionParser),
    spaceValidator_(addressSpaceValidator),
    blockInterface_(blockInterface)
    {
        setReferenceCounter(referenceCounter);
        setParameterFinder(parameterFinder);
        setExpressionFormatter(expressionFormatter);

        setObjectName(tr("ComponentEditorAddrSpaceItem"));

        QSharedPointer<AL_IPXACTModels::MemoryMapBase> localMap = addrSpace->getLocalMemoryMap();
        if (localMap)
        {
            graphItem_ = new LocalMemoryMapGraphItem(addrSpace_, localMap, expressionParser_);
            localMemMapVisualizer_->addMemoryMapItem(graphItem_);
            graphItem_->updateDisplay();

            for (QSharedPointer<AL_IPXACTModels::MemoryBlockBase> block : *localMap->getMemoryBlocks())
            {
                // if the item is for address block then create child for it
                QSharedPointer<AL_IPXACTModels::AddressBlock> addrBlock = block.dynamicCast<AL_IPXACTModels::AddressBlock>();
                if (addrBlock)
                {
                    QSharedPointer<ComponentEditorAddrBlockItem> addrBlockItem(new ComponentEditorAddrBlockItem(
                        localMap, addrBlock, model, libHandler, component, referenceCounter_, parameterFinder_,
                        expressionFormatter_, expressionParser_,
                        spaceValidator_->getLocalMemoryMapValidator()->getAddressBlockValidator(), blockInterface_,
                        this));

                    int addressUnitBits =
                        expressionParser_->parseExpression(addrSpace_->getAddressUnitBits()).toInt();
                    addrBlockItem->addressUnitBitsChanged(addressUnitBits);

                    addrBlockItem->setVisualizer(localMemMapVisualizer_);
                    childItems_.append(addrBlockItem);
                }
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorAddrSpaceItem::~ComponentEditorAddrSpaceItem()
    //-----------------------------------------------------------------------------
    ComponentEditorAddrSpaceItem::~ComponentEditorAddrSpaceItem()
    {
        if (localMemMapVisualizer_)
        {
            delete localMemMapVisualizer_;
            localMemMapVisualizer_ = 0;
        }
        if (addrSpaceVisualizer_)
        {
            delete addrSpaceVisualizer_;
            addrSpaceVisualizer_ = 0;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorAddrSpaceItem::text()
    //-----------------------------------------------------------------------------
    QString ComponentEditorAddrSpaceItem::text() const
    {
        return addrSpace_->name();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorAddrSpaceItem::isValid()
    //-----------------------------------------------------------------------------
    bool ComponentEditorAddrSpaceItem::isValid() const
    {
        return spaceValidator_->validate(addrSpace_);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorAddrSpaceItem::editor()
    //-----------------------------------------------------------------------------
    ItemEditor* ComponentEditorAddrSpaceItem::editor()
    {
        if (!editor_)
        {
            editor_ = new AddressSpaceEditor(component_, libHandler_, addrSpace_, parameterFinder_,
                expressionFormatter_, expressionParser_, blockInterface_);
            editor_->setProtection(locked_);

            // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM slot.
            // Changed: 26.10.2026 — AddressSpaceEditor emits the renamed ItemEditor and editor signals.
            connect(editor_, &AddressSpaceEditor::signalContentChanged, this, &ComponentEditorItem::slotEditorChanged, Qt::UniqueConnection);
            connect(editor_, SIGNAL(graphicsChanged()), this, SLOT(onGraphicsChanged()), Qt::UniqueConnection);
            connect(editor_, SIGNAL(signalChildGraphicsChanged(int)), this, SLOT(onChildGraphicsChanged(int)), Qt::UniqueConnection);
            connect(editor_, SIGNAL(signalAddressingChanged()), this, SLOT(onAddressingChanged()), Qt::UniqueConnection);
            connect(editor_, SIGNAL(signalChildAddressingChanged(int)), this, SLOT(onChildAddressingChanged(int)), Qt::UniqueConnection);

            connect(editor_, &AddressSpaceEditor::signalChildAdded, this, &ComponentEditorItem::slotAddChild, Qt::UniqueConnection);
            connect(editor_, &AddressSpaceEditor::signalChildRemoved, this, &ComponentEditorItem::slotRemoveChild, Qt::UniqueConnection);
            connect(editor_, SIGNAL(errorMessage(QString const&)), this, SIGNAL(errorMessage(QString const&)));

            connect(this, SIGNAL(assignNewAddressUnitBits(QString const&)),
                editor_, SIGNAL(signalAssignNewAddressUnitBits(QString const&)), Qt::UniqueConnection);

            connect(editor_, SIGNAL(signalNewAddressUnitBitsForAddressSpaceChildItems()),
                this, SLOT(changeAdressUnitBitsOnAddressBlocks()), Qt::UniqueConnection);

            connectItemEditorToReferenceCounter();
        }
        return editor_;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorAddrSpaceItem::getTooltip()
    //-----------------------------------------------------------------------------
    QString ComponentEditorAddrSpaceItem::getTooltip() const
    {
        return tr("Address space defines a logical address space seen by a master bus interface");
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorAddrSpaceItem::createChild()
    //-----------------------------------------------------------------------------
    void ComponentEditorAddrSpaceItem::createChild(int index)
    {
        QSharedPointer<AL_IPXACTModels::MemoryMapBase> localMap = addrSpace_->getLocalMemoryMap();
        if (!graphItem_)
        {
            graphItem_ = new LocalMemoryMapGraphItem(addrSpace_, localMap, expressionParser_);
            localMemMapVisualizer_->addMemoryMapItem(graphItem_);
            graphItem_->updateDisplay();
        }

        QSharedPointer<AL_IPXACTModels::MemoryBlockBase> block = localMap->getMemoryBlocks()->at(index);
        QSharedPointer<AL_IPXACTModels::AddressBlock> addrBlock = block.dynamicCast<AL_IPXACTModels::AddressBlock>();
        if (addrBlock)
        {
            QSharedPointer<ComponentEditorAddrBlockItem> addressBlockItem(new ComponentEditorAddrBlockItem(localMap,
                addrBlock, model_, libHandler_, component_, referenceCounter_, parameterFinder_, expressionFormatter_,
                expressionParser_, spaceValidator_->getLocalMemoryMapValidator()->getAddressBlockValidator(),
                blockInterface_, this));
            addressBlockItem->setLocked(locked_);

            int addressUnitBits = expressionParser_->parseExpression(addrSpace_->getAddressUnitBits()).toInt();
            addressBlockItem->addressUnitBitsChanged(addressUnitBits);

            if (localMemMapVisualizer_)
            {
                addressBlockItem->setVisualizer(localMemMapVisualizer_);
                graphItem_->addChild(static_cast<MemoryVisualizationItem*>(addressBlockItem->getGraphicsItem()));
                
                onAddressingChanged();
            }
            childItems_.insert(index, addressBlockItem);

            connect(addressBlockItem.data(), SIGNAL(addressingChanged()), this, SLOT(onAddressingChanged()));
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorAddrSpaceItem::getGraphicsItem()
    //-----------------------------------------------------------------------------
    QGraphicsItem* ComponentEditorAddrSpaceItem::getGraphicsItem()
    {
        return graphItem_;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorAddrSpaceItem::updateGraphics()
    //-----------------------------------------------------------------------------
    void ComponentEditorAddrSpaceItem::updateGraphics()
    {
        graphItem_->updateDisplay();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorAddrSpaceItem::removeGraphicsItem()
    //-----------------------------------------------------------------------------
    void ComponentEditorAddrSpaceItem::removeGraphicsItem()
    {
        if (graphItem_)
        {
            // remove the graph item from the scene
            localMemMapVisualizer_->removeMemoryMapItem(graphItem_);

            disconnect(graphItem_, SIGNAL(selectEditor()), this, SLOT(onSelectRequest()));

            // delete the graph item
            delete graphItem_;
            graphItem_ = NULL;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorAddrSpaceItem::visualizer()
    //-----------------------------------------------------------------------------
    ItemVisualizer* ComponentEditorAddrSpaceItem::visualizer()
    {
        return addrSpaceVisualizer_;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorAddrSpaceItem::onGraphicsChanged()
    //-----------------------------------------------------------------------------
    void ComponentEditorAddrSpaceItem::onGraphicsChanged()
    {
        addrSpaceVisualizer_->refresh();

        if (graphItem_ != nullptr)
        {
            graphItem_->updateDisplay();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorAddrSpaceItem::onChildGraphicsChanged()
    //-----------------------------------------------------------------------------
    void ComponentEditorAddrSpaceItem::onChildGraphicsChanged(int index)
    {
        if (graphItem_ != nullptr)
        {
            childItems_.at(index)->updateGraphics();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorAddrSpaceItem::onAddressingChanged()
    //-----------------------------------------------------------------------------
    void ComponentEditorAddrSpaceItem::onAddressingChanged()
    {
        if (graphItem_ != nullptr)
        {
            graphItem_->redoChildLayout();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorAddrSpaceItem::onChildAddressingChanged()
    //-----------------------------------------------------------------------------
    void ComponentEditorAddrSpaceItem::onChildAddressingChanged(int /*index*/)
    {
        addrSpaceVisualizer_->refresh();
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditoraddrspaceitem::changeAddressUnitBits()
    //-----------------------------------------------------------------------------
    void ComponentEditorAddrSpaceItem::changeAdressUnitBitsOnAddressBlocks()
    {
        QString addressUnitBits = addrSpace_->getAddressUnitBits();

        for (QSharedPointer<ComponentEditorItem> childItem : childItems_)
        {
            QSharedPointer<ComponentEditorAddrBlockItem> castChildItem = 
                qobject_cast<QSharedPointer<ComponentEditorAddrBlockItem> >(childItem);

            int newAddressUnitBits = expressionParser_->parseExpression(addressUnitBits).toInt();
            castChildItem->addressUnitBitsChanged(newAddressUnitBits);
        }


        emit assignNewAddressUnitBits(addressUnitBits);
    }

}; // end of 'namespace AL_UI'
