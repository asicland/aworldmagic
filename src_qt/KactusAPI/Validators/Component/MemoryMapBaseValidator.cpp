#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: MemoryMapBaseValidator.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Mikko Teuho
// Date: 25.11.2015
//
// Description:
// Validator for the memoryMap base class.
//-----------------------------------------------------------------------------

#include "MemoryMapBaseValidator.h"
















namespace AL_KactusAPI
{
namespace Validator
{

//-----------------------------------------------------------------------------
// Function: MemoryMapBaseValidator::MemoryMapBaseValidator()
//-----------------------------------------------------------------------------
MemoryMapBaseValidator::MemoryMapBaseValidator(QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
    QSharedPointer<AddressBlockValidator> addressBlockValidator,
    QSharedPointer<SubspaceMapValidator> subspaceValidator):
expressionParser_(expressionParser),
addressBlockValidator_(addressBlockValidator),
subspaceValidator_(subspaceValidator),
availableBusInterfaces_(),
availableSpaces_()
{

}

//-----------------------------------------------------------------------------
// Function: MemoryMapBaseValidator::componentChange()
//-----------------------------------------------------------------------------
void MemoryMapBaseValidator::componentChange(QSharedPointer<AL_IPXACTModels::Component> newComponent)
{
    addressBlockValidator_->componentChange(newComponent);
    subspaceValidator_->componentChange(newComponent);

    availableBusInterfaces_.clear();
    availableSpaces_.clear();

    if (newComponent)
    {
        availableBusInterfaces_ = newComponent->getBusInterfaces();
        availableSpaces_ = newComponent->getAddressSpaces();
    }
}

//-----------------------------------------------------------------------------
// Function: MemoryMapBaseValidator::getAddressBlockValidator()
//-----------------------------------------------------------------------------
QSharedPointer<AddressBlockValidator> MemoryMapBaseValidator::getAddressBlockValidator() const
{
    return addressBlockValidator_;
}

//-----------------------------------------------------------------------------
// Function: MemoryMapBaseValidator::getSubspaceValidator()
//-----------------------------------------------------------------------------
QSharedPointer<SubspaceMapValidator> MemoryMapBaseValidator::getSubspaceValidator() const
{
    return subspaceValidator_;
}

//-----------------------------------------------------------------------------
// Function: MemoryMapBaseValidator::validate()
//-----------------------------------------------------------------------------
bool MemoryMapBaseValidator::validate(QSharedPointer<AL_IPXACTModels::MemoryMapBase> memoryMapBase, QString const& addressUnitBits)
    const
{
    return hasValidName(memoryMapBase) && hasValidIsPresent(memoryMapBase) &&
        hasValidMemoryBlocks(memoryMapBase, addressUnitBits);
}

//-----------------------------------------------------------------------------
// Function: MemoryMapBaseValidator::hasValidName()
//-----------------------------------------------------------------------------
bool MemoryMapBaseValidator::hasValidName(QSharedPointer<AL_IPXACTModels::MemoryMapBase> memoryMapBase) const
{
    QRegularExpression whiteSpaceExpression;
    whiteSpaceExpression.setPattern(QStringLiteral("^\\s*$"));
    QRegularExpressionMatch whiteSpaceMatch = whiteSpaceExpression.match(memoryMapBase->name());

    if (memoryMapBase->name().isEmpty() || whiteSpaceMatch.hasMatch())
    {
        return false;
    }

    return true;
}

//-----------------------------------------------------------------------------
// Function: MemoryMapBaseValidator::hasValidIsPresent()
//-----------------------------------------------------------------------------
bool MemoryMapBaseValidator::hasValidIsPresent(QSharedPointer<AL_IPXACTModels::MemoryMapBase> memoryMapBase) const
{
    if (!memoryMapBase->getIsPresent().isEmpty())
    {
        QString solvedValue = expressionParser_->parseExpression(memoryMapBase->getIsPresent());

        bool toIntOk = true;
        int intValue = solvedValue.toInt(&toIntOk);

        if (!toIntOk || intValue < 0 || intValue > 1)
        {
            return false;
        }
    }

    return true;
}

//-----------------------------------------------------------------------------
// Function: MemoryMapBaseValidator::hasValidMemoryBlocks()
//-----------------------------------------------------------------------------
bool MemoryMapBaseValidator::hasValidMemoryBlocks(QSharedPointer<AL_IPXACTModels::MemoryMapBase> memoryMapBase,
    QString const& addressUnitBits) const
{
    if (!memoryMapBase->getMemoryBlocks()->isEmpty())
    {
        QStringList memoryBlockNames;
        for (int blockIndex = 0; blockIndex < memoryMapBase->getMemoryBlocks()->size(); ++blockIndex)
        {
            QSharedPointer<AL_IPXACTModels::MemoryBlockBase> blockData = memoryMapBase->getMemoryBlocks()->at(blockIndex);
            if (memoryBlockNames.contains(blockData->name()))
            {
                return false;
            }

            memoryBlockNames.append(blockData->name());

            QSharedPointer<AL_IPXACTModels::AddressBlock> addressBlock = blockData.dynamicCast<AL_IPXACTModels::AddressBlock>();
            if (addressBlock &&
                (!addressBlockValidator_->validate(addressBlock, addressUnitBits) ||
                    !addressBlockWidthIsMultiplicationOfAUB(addressUnitBits, addressBlock)))
            {
                return false;
            }
            else
            {
                QSharedPointer<AL_IPXACTModels::SubSpaceMap> subspace = blockData.dynamicCast<AL_IPXACTModels::SubSpaceMap>();
                if (subspace && !subspaceValidator_->validate(subspace))
                {
                    return false;
                }
            }

            if (memoryBlockOverlaps(blockData, memoryMapBase, blockIndex))
            {
                return false;
            }
        }
    }

    return true;
}

//-----------------------------------------------------------------------------
// Function: MemoryMapBaseValidator::addressUnitBitsIsValidForMemoryBlocks()
//-----------------------------------------------------------------------------
bool MemoryMapBaseValidator::addressBlockWidthIsMultiplicationOfAUB(QString const& addressUnitBits,
    QSharedPointer<AL_IPXACTModels::AddressBlock> addressBlock) const
{
    bool aubToIntOk = true;
    bool widthToIntOk = true;

    int addressUnitBitsInt = 8;
    if (!addressUnitBits.isEmpty())
    {
        addressUnitBitsInt = expressionParser_->parseExpression(addressUnitBits).toInt(&aubToIntOk);
    }

    int addressBlockWidth = expressionParser_->parseExpression(addressBlock->getWidth()).toInt(&widthToIntOk);

    return aubToIntOk && widthToIntOk && addressUnitBitsInt != 0 && addressBlockWidth % addressUnitBitsInt == 0;
}

//-----------------------------------------------------------------------------
// Function: MemoryMapBaseValidator::addressBlockOverlap()
//-----------------------------------------------------------------------------
bool MemoryMapBaseValidator::memoryBlockOverlaps(QSharedPointer<AL_IPXACTModels::MemoryBlockBase> memoryBlock,
    QSharedPointer<AL_IPXACTModels::MemoryMapBase> memoryMapBase, int memoryBlockIndex) const
{
    for (int blockIndex = memoryBlockIndex + 1; blockIndex < memoryMapBase->getMemoryBlocks()->size();
        ++blockIndex)
    {
        QSharedPointer<AL_IPXACTModels::MemoryBlockBase> comparisonBlock = memoryMapBase->getMemoryBlocks()->at(blockIndex);
        if (twoMemoryBlocksOverlap(memoryBlock, comparisonBlock))
        {
            return true;
        }
    }

    return false;
}

//-----------------------------------------------------------------------------
// Function: MemoryMapBaseValidator::twoAddressBlocksOverlap()
//-----------------------------------------------------------------------------
bool MemoryMapBaseValidator::twoMemoryBlocksOverlap(QSharedPointer<AL_IPXACTModels::MemoryBlockBase> memoryBlock,
    QSharedPointer<AL_IPXACTModels::MemoryBlockBase> comparedBlock) const
{
    bool blockPresent = memoryBlock->getIsPresent().isEmpty() ||
        expressionParser_->parseExpression(memoryBlock->getIsPresent()).toInt();
    bool comparedPresent = comparedBlock->getIsPresent().isEmpty() ||
        expressionParser_->parseExpression(comparedBlock->getIsPresent()).toInt();

    if (blockPresent && comparedPresent)
    {
        quint64 blockBegin = expressionParser_->parseExpression(memoryBlock->getBaseAddress()).toULongLong();
        quint64 blockEnd = blockBegin + getBlockRange(memoryBlock) - 1;

        quint64 compareBegin = expressionParser_->parseExpression(comparedBlock->getBaseAddress()).toULongLong();
        quint64 compareEnd = compareBegin + getBlockRange(comparedBlock) - 1;

        if (((blockBegin >= compareBegin && blockBegin <= compareEnd) ||
            (blockEnd >= compareBegin && blockEnd <= compareEnd)) ||
            ((compareBegin >= blockBegin && compareBegin <= blockEnd) ||
            (compareEnd >= blockBegin && compareEnd <= blockEnd)))
        {
            return true;
        }
    }

    return false;
}

//-----------------------------------------------------------------------------
// Function: MemoryMapBaseValidator::getBlockEnd()
//-----------------------------------------------------------------------------
quint64 MemoryMapBaseValidator::getBlockRange(QSharedPointer<AL_IPXACTModels::MemoryBlockBase> block) const
{
    quint64 memoryRange = 0;
    QSharedPointer<AL_IPXACTModels::AddressBlock> addressBlock = block.dynamicCast<AL_IPXACTModels::AddressBlock>();
    if (addressBlock)
    {
        memoryRange = expressionParser_->parseExpression(addressBlock->getRange()).toULongLong();
    }

    QSharedPointer<AL_IPXACTModels::SubSpaceMap> subspace = block.dynamicCast<AL_IPXACTModels::SubSpaceMap>();
    if (subspace)
    {
        memoryRange = 1;

        QSharedPointer<AL_IPXACTModels::AddressSpace> referencedSpace = getReferencedAddressSpace(subspace);
        if (referencedSpace)
        {
            QSharedPointer<AL_IPXACTModels::Segment> referencedSegment = getReferencedSegment(subspace, referencedSpace);

            if (referencedSegment)
            {
                memoryRange = expressionParser_->parseExpression(referencedSegment->getRange()).toULongLong();
            }
            else
            {
                memoryRange = expressionParser_->parseExpression(referencedSpace->getRange()).toULongLong();
            }
        }
    }

    return memoryRange;
}

//-----------------------------------------------------------------------------
// Function: MemoryMapBaseValidator::getReferencedAddressSpace()
//-----------------------------------------------------------------------------
QSharedPointer<AL_IPXACTModels::AddressSpace> MemoryMapBaseValidator::getReferencedAddressSpace(
    QSharedPointer<AL_IPXACTModels::SubSpaceMap> subspace) const
{
    for (auto bus : *availableBusInterfaces_)
    {
        if (subspace->getMasterReference() == bus->name())
        {
            for (auto space : *availableSpaces_)
            {
                if (bus->getAddressSpaceRef() == space->name())
                {
                    return space;
                }
            }
        }
    }

    return QSharedPointer<AL_IPXACTModels::AddressSpace>();
}

//-----------------------------------------------------------------------------
// Function: MemoryMapBaseValidator::getReferencedSegment()
//-----------------------------------------------------------------------------
QSharedPointer<AL_IPXACTModels::Segment> MemoryMapBaseValidator::getReferencedSegment(QSharedPointer<AL_IPXACTModels::SubSpaceMap> subspace,
    QSharedPointer<AL_IPXACTModels::AddressSpace> containingSpace) const
{
    for (auto segment : *containingSpace->getSegments())
    {
        if (segment->name() == subspace->getSegmentReference())
        {
            return segment;
        }
    }

    return QSharedPointer<AL_IPXACTModels::Segment>();
}

//-----------------------------------------------------------------------------
// Function: MemoryMapBaseValidator::findErrorsIn()
//-----------------------------------------------------------------------------
void MemoryMapBaseValidator::findErrorsIn(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::MemoryMapBase> memoryMapBase,
    QString const& addressUnitBits, QString const& context) const
{
    QString memoryMapContext = memoryMapBase->elementName();
    memoryMapContext.append(QLatin1Char(' '));
    memoryMapContext.append(memoryMapBase->name());

    findErrorsInName(errors, memoryMapBase, context);
    findErrorsInIsPresent(errors, memoryMapBase, context);
    findErrorsInAddressBlocks(errors, memoryMapBase, addressUnitBits, memoryMapContext);
}

//-----------------------------------------------------------------------------
// Function: MemoryMapBaseValidator::findErrorsInName()
//-----------------------------------------------------------------------------
void MemoryMapBaseValidator::findErrorsInName(QVector<QString>& errors,
    QSharedPointer<AL_IPXACTModels::MemoryMapBase> memoryMapBase, QString const& context) const
{
    if (!hasValidName(memoryMapBase))
    {
        errors.append(QObject::tr("Invalid name specified for %1 %2 within %3").arg(memoryMapBase->elementName())
            .arg(memoryMapBase->name()).arg(context));
    }
}

//-----------------------------------------------------------------------------
// Function: MemoryMapBaseValidator::findErrorsInIsPresent()
//-----------------------------------------------------------------------------
void MemoryMapBaseValidator::findErrorsInIsPresent(QVector<QString>& errors,
    QSharedPointer<AL_IPXACTModels::MemoryMapBase> memoryMapBase, QString const& context) const
{
    if (!hasValidIsPresent(memoryMapBase))
    {
        errors.append(QObject::tr("Invalid isPresent set for %1 %2 within %3").arg(memoryMapBase->elementName())
            .arg(memoryMapBase->name()).arg(context));
    }
}

//-----------------------------------------------------------------------------
// Function: MemoryMapBaseValidator::findErrorsInAddressBlocks()
//-----------------------------------------------------------------------------
void MemoryMapBaseValidator::findErrorsInAddressBlocks(QVector<QString>& errors,
    QSharedPointer<AL_IPXACTModels::MemoryMapBase> memoryMapBase, QString const& addressUnitBits, QString const& context) const
{
    if (!memoryMapBase->getMemoryBlocks()->isEmpty())
    {
        QStringList memoryBlockNames;
        for (int blockIndex = 0; blockIndex < memoryMapBase->getMemoryBlocks()->size(); ++blockIndex)
        {
            QSharedPointer<AL_IPXACTModels::MemoryBlockBase> memoryBlock = memoryMapBase->getMemoryBlocks()->at(blockIndex);
            if (memoryBlockNames.contains(memoryBlock->name()))
            {
                errors.append(QObject::tr("Name %1 of memory blocks in %2 is not unique")
                    .arg(memoryBlock->name()).arg(context));
            }

            memoryBlockNames.append(memoryBlock->name());

            QSharedPointer<AL_IPXACTModels::AddressBlock> addressBlock = memoryBlock.dynamicCast<AL_IPXACTModels::AddressBlock>();
            QSharedPointer<AL_IPXACTModels::SubSpaceMap> subspace = memoryBlock.dynamicCast<AL_IPXACTModels::SubSpaceMap>();
            if (addressBlock || subspace)
            {
                if (addressBlock)
                {
                    addressBlockValidator_->findErrorsIn(errors, addressBlock, addressUnitBits, context);
                    if (!addressBlockWidthIsMultiplicationOfAUB(addressUnitBits, addressBlock))
                    {
                        errors.append(QObject::tr(
                            "Width of address block %1 is not a multiple of the address unit bits of %2 %3")
                            .arg(addressBlock->name())
                            .arg(memoryMapBase->elementName())
                            .arg(memoryMapBase->name()));
                    }
                }
                else if (subspace)
                {
                    subspaceValidator_->findErrorsIn(errors, subspace, context);
                }

                findErrorsInOverlappingBlocks(errors, memoryMapBase, memoryBlock, blockIndex, context);
            }
        }
    }
}

//-----------------------------------------------------------------------------
// Function: MemoryMapBaseValidator::findErrorsInOverlappingBlocks()
//-----------------------------------------------------------------------------
void MemoryMapBaseValidator::findErrorsInOverlappingBlocks(QVector<QString>& errors,
    QSharedPointer<AL_IPXACTModels::MemoryMapBase> memoryMapBase, QSharedPointer<AL_IPXACTModels::MemoryBlockBase> memoryBlock, int blockIndex,
    QString const& context) const
{
    for (int comparisonIndex = blockIndex + 1; comparisonIndex < memoryMapBase->getMemoryBlocks()->size();
        ++comparisonIndex)
    {
        QSharedPointer<AL_IPXACTModels::MemoryBlockBase> comparisonBlock = memoryMapBase->getMemoryBlocks()->at(comparisonIndex);
        if (comparisonBlock)
        {
            if (twoMemoryBlocksOverlap(memoryBlock, comparisonBlock))
            {
                errors.append(QObject::tr("Memory blocks %1 and %2 overlap in %3")
                    .arg(memoryBlock->name()).arg(comparisonBlock->name()).arg(context));
            }
        }
    }
}

//-----------------------------------------------------------------------------
// Function: MemoryMapBaseValidator::getExpressionParser()
//-----------------------------------------------------------------------------
QSharedPointer<AL_KactusAPI::ExpressionParser> MemoryMapBaseValidator::getExpressionParser() const
{
    return expressionParser_;
}


} // namespace Validator
} // namespace AL_KactusAPI
