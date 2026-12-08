#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: SubspaceMapInterface.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 25.01.2022
//
// Description:
// Interface for editing subspace maps.
//-----------------------------------------------------------------------------

#include "SubspaceMapInterface.h"







//#include <BusInterfaceInterface.h>
#include "BusInterfaceInterface.h"

using namespace std;

namespace
{
    std::string const SUBSPACEMAP_TYPE = "subspaceMap";
};

namespace AL_KactusAPI
{

    //-----------------------------------------------------------------------------
    // Function: SubspaceMapInterface::SubspaceMapInterface()
    //-----------------------------------------------------------------------------
    SubspaceMapInterface::SubspaceMapInterface(QSharedPointer<AL_KactusAPI::Validator::SubspaceMapValidator> subspaceValidator,
        QSharedPointer<ExpressionParser> expressionParser, QSharedPointer<ExpressionFormatter> expressionFormatter,
        BusInterfaceInterface* busInterface, ParametersInterface* parameterInterface):
    MemoryBlockInterface(expressionParser, expressionFormatter, busInterface, parameterInterface),
    validator_(subspaceValidator)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: SubspaceMapInterface::getValidator()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_KactusAPI::Validator::MemoryBlockValidator> SubspaceMapInterface::getValidator() const
    {
        return validator_;
    }

    //-----------------------------------------------------------------------------
    // Function: SubspaceMapInterface::getDefaultName()
    //-----------------------------------------------------------------------------
    std::string SubspaceMapInterface::getDefaultName() const
    {
        return SUBSPACEMAP_TYPE;
    }

    //-----------------------------------------------------------------------------
    // Function: SubspaceMapInterface::acceptBlock()
    //-----------------------------------------------------------------------------
    bool SubspaceMapInterface::acceptBlock(std::string const& blockName) const
    {
        QSharedPointer<AL_IPXACTModels::SubSpaceMap> block = getSubspaceMap(blockName);
        if (block)
        {
            return true;
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: SubspaceMapInterface::getSubspaceMap()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::SubSpaceMap> SubspaceMapInterface::getSubspaceMap(std::string const& itemName) const
    {
        QSharedPointer<AL_IPXACTModels::MemoryBlockBase> memoryBlock = getBlock(itemName);
        if (memoryBlock)
        {
            QSharedPointer<AL_IPXACTModels::SubSpaceMap> subspaceBlock = memoryBlock.dynamicCast<AL_IPXACTModels::SubSpaceMap>();
            if (subspaceBlock)
            {
                return subspaceBlock;
            }
        }

        return QSharedPointer<AL_IPXACTModels::SubSpaceMap>();
    }

    //-----------------------------------------------------------------------------
    // Function: SubspaceMapInterface::getMasterReference()
    //-----------------------------------------------------------------------------
    std::string SubspaceMapInterface::getMasterReference(std::string const& itemName) const
    {
        QSharedPointer<AL_IPXACTModels::SubSpaceMap> editedItem = getSubspaceMap(itemName);
        if (editedItem)
        {
            return editedItem->getMasterReference().toStdString();
        }

        return string("");
    }

    //-----------------------------------------------------------------------------
    // Function: SubspaceMapInterface::setMasterReference()
    //-----------------------------------------------------------------------------
    bool SubspaceMapInterface::setMasterReference(std::string const& itemName, std::string const& newMasterReference)
    {
        QSharedPointer<AL_IPXACTModels::SubSpaceMap> editedItem = getSubspaceMap(itemName);
        if (!editedItem)
        {
            return false;
        }

        editedItem->setMasterReference(QString::fromStdString(newMasterReference));
        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: SubspaceMapInterface::getSegmentReference()
    //-----------------------------------------------------------------------------
    std::string SubspaceMapInterface::getSegmentReference(std::string const& itemName) const
    {
        QSharedPointer<AL_IPXACTModels::SubSpaceMap> editedItem = getSubspaceMap(itemName);
        if (editedItem)
        {
            return editedItem->getSegmentReference().toStdString();
        }

        return string("");
    }

    //-----------------------------------------------------------------------------
    // Function: SubspaceMapInterface::setSegmentReference()
    //-----------------------------------------------------------------------------
    bool SubspaceMapInterface::setSegmentReference(std::string const& itemName, std::string const& newSegmentReference)
    {
        QSharedPointer<AL_IPXACTModels::SubSpaceMap> editedItem = getSubspaceMap(itemName);
        if (!editedItem)
        {
            return false;
        }

        editedItem->setSegmentReference(QString::fromStdString(newSegmentReference));
        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: SubspaceMapInterface::getWidthValue()
    //-----------------------------------------------------------------------------
    std::string SubspaceMapInterface::getWidthValue(std::string const& subspaceName, int const& baseNumber) const
    {
        QSharedPointer<AL_IPXACTModels::AddressSpace> space =
            getReferencedAddressSpace(QString::fromStdString(getMasterReference(subspaceName)));
        if (space)
        {
            return parseExpressionToBaseNumber(space->getWidth(), baseNumber).toStdString();
        }

        return std::string("");
    }

    //-----------------------------------------------------------------------------
    // Function: SubspaceMapInterface::validateItems()
    //-----------------------------------------------------------------------------
    bool SubspaceMapInterface::validateItems() const
    {
        for (auto currentItemName : getItemNames())
        {
            QSharedPointer<AL_IPXACTModels::SubSpaceMap> block = getSubspaceMap(currentItemName);
            if (block)
            {
                if (!validator_->validate(block))
                {
                    return false;
                }
            }
        }

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: SubspaceMapInterface::hasValidMasterReference()
    //-----------------------------------------------------------------------------
    bool SubspaceMapInterface::hasValidMasterReference(std::string const& itemName) const
    {
        QSharedPointer<AL_IPXACTModels::SubSpaceMap> subMap = getSubspaceMap(itemName);
        if (subMap)
        {
            return validator_->hasValidMasterReference(subMap);
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: SubspaceMapInterface::hasValidSegmentReference()
    //-----------------------------------------------------------------------------
    bool SubspaceMapInterface::hasValidSegmentReference(std::string const& itemName) const
    {
        QSharedPointer<AL_IPXACTModels::SubSpaceMap> subMap = getSubspaceMap(itemName);
        if (subMap)
        {
            return validator_->hasValidSegmentReference(subMap);
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: SubspaceMapInterface::addBlock()
    //-----------------------------------------------------------------------------
    void SubspaceMapInterface::addBlock(int const& row, std::string const& newBlockName)
    {
        QString newBase = getNewBlockBaseAddress();

        QSharedPointer<AL_IPXACTModels::SubSpaceMap> newSubMap(new AL_IPXACTModels::SubSpaceMap());
        newSubMap->setBaseAddress(newBase);
        newSubMap->setName(getUniqueName(newBlockName, SUBSPACEMAP_TYPE));

        getBlocksData()->insert(row, newSubMap);
    }

    //-----------------------------------------------------------------------------
    // Function: SubspaceMapInterface::getExpressionsInSelectedItems()
    //-----------------------------------------------------------------------------
    std::vector<std::string> SubspaceMapInterface::getExpressionsInSelectedItems(std::vector<std::string> itemNames)
        const
    {
        std::vector<std::string> expressionList;

        for (auto name : itemNames)
        {
            QSharedPointer<AL_IPXACTModels::SubSpaceMap> currentSubMap = getSubspaceMap(name);
            if (currentSubMap)
            {
                expressionList.push_back(currentSubMap->getBaseAddress().toStdString());
                expressionList.push_back(currentSubMap->getIsPresent().toStdString());
            }
        }

        return expressionList;
    }

    //-----------------------------------------------------------------------------
    // Function: SubspaceMapInterface::getCopiedBlocks()
    //-----------------------------------------------------------------------------
    QList<QSharedPointer<AL_IPXACTModels::MemoryBlockBase> > SubspaceMapInterface::getCopiedBlocks(std::vector<int> selectedRows) const
    {
        QList<QSharedPointer<AL_IPXACTModels::MemoryBlockBase> > copiedBlocks;
        for (auto index : selectedRows)
        {
            QSharedPointer<AL_IPXACTModels::SubSpaceMap> block = getSubspaceMap(getIndexedItemName(index));
            if (block)
            {
                copiedBlocks.append(block);
            }
        }

        return copiedBlocks;
    }

    //-----------------------------------------------------------------------------
    // Function: SubspaceMapInterface::getMimeType()
    //-----------------------------------------------------------------------------
    QString SubspaceMapInterface::getMimeType() const
    {
        return QString("text/xml/ipxact:subspaceMap");
    }

    //-----------------------------------------------------------------------------
    // Function: SubspaceMapInterface::createCopyBlock()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::MemoryBlockBase> SubspaceMapInterface::createCopyBlock(QSharedPointer<AL_IPXACTModels::MemoryBlockBase> copiedItem)
    const
    {
        QSharedPointer<AL_IPXACTModels::SubSpaceMap> copiedBlock = copiedItem.dynamicCast<AL_IPXACTModels::SubSpaceMap>();
        if (copiedBlock)
        {
            QSharedPointer<AL_IPXACTModels::SubSpaceMap> newBlock(new AL_IPXACTModels::SubSpaceMap(*copiedBlock.data()));
            newBlock->setName(getUniqueName(newBlock->name().toStdString(), SUBSPACEMAP_TYPE));

            return newBlock;
        }

        return QSharedPointer<AL_IPXACTModels::MemoryBlockBase>();
    }

    //-----------------------------------------------------------------------------
    // Function: SubspaceMapInterface::()
    //-----------------------------------------------------------------------------
    int SubspaceMapInterface::countItems(QList<QSharedPointer<AL_IPXACTModels::MemoryBlockBase> > itemList) const
    {
        int itemCount = 0;
        for (auto blockItem : itemList)
        {
            QSharedPointer<AL_IPXACTModels::SubSpaceMap> subspaceMapItem = blockItem.dynamicCast<AL_IPXACTModels::SubSpaceMap>();
            if (subspaceMapItem)
            {
                itemCount++;
            }
        }

        return itemCount;
    }

}; // end of 'namespace AL_KactusAPI'