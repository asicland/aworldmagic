#include <UI/BuildOptions.h>

#include "segmentsmodel.h"
#include "SegmentColumns.h"
#include <KactusAPI/ExpressionFormatter.h>
#include <UI/Editor/ComponentEditor/memoryMaps/memoryMapsExpressionCalculators/ReferenceCalculator.h>
#include <IPXACTModels/Component/Segment.h>
#include <KactusAPI/KactusColors.h>

namespace AL_UI
{

//-----------------------------------------------------------------------------
// File: segmentsmodel.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 22.02.2012
//
// Description:
// The model that can be used to display the segments to be edited.
//-----------------------------------------------------------------------------







//-----------------------------------------------------------------------------
// Function: SegmentsModel::SegmentsModel()
//-----------------------------------------------------------------------------
SegmentsModel::SegmentsModel(QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Segment> > > segments,
    QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder, QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
    QObject *parent):
ReferencingTableModel(parameterFinder, parent),
ParameterizableTable(parameterFinder),
segments_(segments),
expressionFormatter_(expressionFormatter)
{
	Q_ASSERT(segments_);
}

//-----------------------------------------------------------------------------
// Function: SegmentsModel::rowCount()
//-----------------------------------------------------------------------------
int SegmentsModel::rowCount(QModelIndex const& parent) const
{
	if (parent.isValid())
    {
		return 0;
	}
	return segments_->count();
}

//-----------------------------------------------------------------------------
// Function: SegmentsModel::columnCount()
//-----------------------------------------------------------------------------
int SegmentsModel::columnCount(QModelIndex const& parent) const
{
	if (parent.isValid())
    {
		return 0;
	}
	return SegmentColumns::COLUMN_COUNT;
}

//-----------------------------------------------------------------------------
// Function: SegmentsModel::setData()
//-----------------------------------------------------------------------------
QVariant SegmentsModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation != Qt::Horizontal)
    {
        return QVariant();
    }

    if (role == Qt::DisplayRole)
    {
        if (section == SegmentColumns::NAME)
        {
            return tr("Name");
        }
        else if (section == SegmentColumns::OFFSET)
        {
            return tr("Offset [AUB]") + getExpressionSymbol();
        }
        else if (section == SegmentColumns::RANGE)
        {
            return tr("Range [AUB]") + getExpressionSymbol();
        }
        else if (section == SegmentColumns::IS_PRESENT)
        {
            return tr("Is present") + getExpressionSymbol();
        }
        else if (section == SegmentColumns::DESCRIPTION)
        {
            return tr("Description");
        }
        else
        {
            return QVariant();
        }
    }
    else // if unsupported role
    {
        return QVariant();
    }
}

//-----------------------------------------------------------------------------
// Function: SegmentsModel::data()
//-----------------------------------------------------------------------------
QVariant SegmentsModel::data( QModelIndex const& index, int role) const
{
	if (!index.isValid() || index.row() < 0 || index.row() >= segments_->size())
    {
		return QVariant();
    }

    if (role == Qt::DisplayRole)
    {
        if (isValidExpressionColumn(index))
        {
            return expressionFormatter_->formatReferringExpression(expressionOrValueForIndex(index).toString());
        }

        return expressionOrValueForIndex(index);
    }
    else if (role == Qt::EditRole)
    {
        return expressionOrValueForIndex(index);
    }
    else if (role == Qt::ToolTipRole)
    {
        if (isValidExpressionColumn(index))
        {
            return formattedValueFor(expressionOrValueForIndex(index).toString());
        }

        return expressionOrValueForIndex(index);
    }

    // Changed: 26.10.2026 — AWM has no TableModelBase; paint mandatory and invalid cells here.
    if (role == Qt::BackgroundRole)
    {
        if (indexIsMandatory(index))
        {
            return KactusColors::MANDATORY_FIELD;
        }
        else if (index.flags() == (Qt::ItemIsSelectable | Qt::ItemIsEnabled))
        {
            return KactusColors::DISABLED_FIELD;
        }

        return KactusColors::REGULAR_FIELD;
    }
    else if (role == Qt::ForegroundRole)
    {
        return blackForValidOrRedForInvalidIndex(index);
    }

    return QVariant();
}

//-----------------------------------------------------------------------------
// Function: SegmentsModel::setData()
//-----------------------------------------------------------------------------
bool SegmentsModel::setData(QModelIndex const& index, QVariant const& value, int role)
{
	if (!index.isValid() || index.row() < 0 || index.row() >= segments_->size())
    {
		return false;
    }

    if (role == Qt::EditRole) 
    {
        QSharedPointer<AL_IPXACTModels::Segment> targetSegment = segments_->at(index.row());
        if (index.column() ==  SegmentColumns::NAME)
        {
            QString oldName = targetSegment->name();
            targetSegment->setName(value.toString());

            emit segmentRenamed(oldName, value.toString());
        }
        else if (index.column() == SegmentColumns::OFFSET)
        {
            targetSegment->setOffset(value.toString());
            emit segmentChanged(targetSegment);
        }
        else if (index.column() == SegmentColumns::RANGE)
        {
            targetSegment->setRange(value.toString());
            emit segmentChanged(targetSegment);
        }
        else if (index.column() == SegmentColumns::IS_PRESENT)
        {
            targetSegment->setIsPresent(value.toString());
            emit segmentChanged(targetSegment);
        }
        else if (index.column() == SegmentColumns::DESCRIPTION)
        {
            targetSegment->setDescription(value.toString());
        }
        else
        {
            return false;
        }

        emit dataChanged(index, index);
        return true;
    }
	else // is unsupported role
    {
		return false;
	}
}

//-----------------------------------------------------------------------------
// Function: SegmentsModel::flags()
//-----------------------------------------------------------------------------
Qt::ItemFlags SegmentsModel::flags( QModelIndex const& index ) const
{
	if (!index.isValid())
    {
		return Qt::NoItemFlags;
    }

	return Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsEditable;
}

//-----------------------------------------------------------------------------
// Function: SegmentsModel::slotAddItem()
//-----------------------------------------------------------------------------
void SegmentsModel::slotAddItem(QModelIndex const& index)
{
	int row = segments_->size();

	// if the index is valid then add the item to the correct position
	if (index.isValid())
    {
		row = index.row();
	}

	// the last segmented address
	quint64 previousEnd = 0;
    
	// if this is the first item to add then do not increase address
	if (!segments_->isEmpty())
    {
		previousEnd = getLastSegmentedAddress() + 1;
	}

	// convert the address to hexadecimal form
	QString newBase = QString::number(previousEnd, 16);
	newBase = newBase.toUpper();
	newBase.prepend("'h");

	QSharedPointer<AL_IPXACTModels::Segment> segment(new AL_IPXACTModels::Segment());
	segment->setOffset(newBase);

	beginInsertRows(QModelIndex(), row, row);
	segments_->insert(row, segment);
	endInsertRows();

	// tell also parent widget that contents have been changed
	emit signalContentChanged();

	emit segmentAdded(segment);
}

//-----------------------------------------------------------------------------
// Function: SegmentsModel::slotRemoveItem()
//-----------------------------------------------------------------------------
void SegmentsModel::slotRemoveItem(QModelIndex const& index)
{
	// don't remove anything if index is invalid
	if (!index.isValid() || index.row() < 0 || index.row() >= segments_->size())
    {
		return;
	}

    removeReferencesInItemOnRow(index.row());

	emit segmentRemoved(segments_->at(index.row())->name());

	// remove the specified item
	beginRemoveRows(QModelIndex(), index.row(), index.row());
	segments_->removeAt(index.row());
	endRemoveRows();

	// tell also parent widget that contents have been changed
	emit signalContentChanged();
}

//-----------------------------------------------------------------------------
// Function: SegmentsModel::isValidExpressionColumn()
//-----------------------------------------------------------------------------
bool SegmentsModel::isValidExpressionColumn(QModelIndex const& index) const
{
    return index.column() == SegmentColumns::OFFSET || index.column() == SegmentColumns::RANGE ||
        index.column() == SegmentColumns::IS_PRESENT;
}

//-----------------------------------------------------------------------------
// Function: SegmentsModel::expressionOrValueForIndex()
//-----------------------------------------------------------------------------
QVariant SegmentsModel::expressionOrValueForIndex(QModelIndex const& index) const
{
    if (index.column() == SegmentColumns::NAME)
    {
        return segments_->at(index.row())->name();
    }
    else if (index.column() == SegmentColumns::OFFSET)
    {
        return segments_->at(index.row())->getAddressOffset();
    }
    else if (index.column() ==  SegmentColumns::RANGE)
    {
        return segments_->at(index.row())->getRange();
    }
    else if (index.column() ==  SegmentColumns::IS_PRESENT)
    {
        return segments_->at(index.row())->getIsPresent();
    }
    else if (index.column() ==  SegmentColumns::DESCRIPTION)
    {
        return segments_->at(index.row())->description();
    }
    else 
    {
        return QVariant();
    }
}

//-----------------------------------------------------------------------------
// Function: SegmentsModel::validateIndex()
//-----------------------------------------------------------------------------
bool SegmentsModel::validateIndex(QModelIndex const& index) const
{
    if (index.column() == SegmentColumns::NAME)
    {
        QStringList segmentNames;
        for (QSharedPointer<AL_IPXACTModels::Segment> segment : *segments_)
        {
            segmentNames.append(segment->name());
        }

        return segmentNames.count(segments_->at(index.row())->name()) == 1;
    }
    else if (index.column() == SegmentColumns::OFFSET)
    {
        QString offset = segments_->at(index.row())->getAddressOffset();
        return isValidExpression(offset);
    }
    else if (index.column() ==  SegmentColumns::RANGE)
    {
        QString range = segments_->at(index.row())->getRange();
        return isValidExpression(range);
    }
    else if (index.column() ==  SegmentColumns::IS_PRESENT)
    {
        QString isPresent = segments_->at(index.row())->getIsPresent();
        int value = parseExpressionToDecimal(isPresent).toInt();
        return isPresent.isEmpty() || value == 1 || value == 0;
    }
    else if (index.column() ==  SegmentColumns::DESCRIPTION)
    {
        return true;
    }

    return false;
}

//-----------------------------------------------------------------------------
// Function: SegmentsModel::getAllReferencesToIdInItemOnRow()
//-----------------------------------------------------------------------------
int SegmentsModel::getAllReferencesToIdInItemOnRow(const int& row, QString const& valueID) const
{
    int referencesInOffset = segments_->at(row)->getAddressOffset().count(valueID);
    int referencesInRange = segments_->at(row)->getRange().count(valueID);
    int referencesInPresence = segments_->at(row)->getIsPresent().count(valueID);

    return referencesInOffset + referencesInRange + referencesInPresence;
}

//-----------------------------------------------------------------------------
// Function: SegmentsModel::getLastSegmentedAddress()
//-----------------------------------------------------------------------------
quint64 SegmentsModel::getLastSegmentedAddress() const
{
    quint64 lastAddress = 0;
    for (QSharedPointer<AL_IPXACTModels::Segment> segment : *segments_)
    {
        quint64 segmentOffset = parseExpressionToDecimal(segment->getAddressOffset()).toUInt();
        quint64 segmentSize = qMax(parseExpressionToDecimal(segment->getRange()).toUInt(), uint(1));
        
        lastAddress = qMax(lastAddress, segmentOffset + segmentSize - 1);
    }

    return lastAddress;
}

//-----------------------------------------------------------------------------
// Function: SegmentsModel::slotCopyRows()
//-----------------------------------------------------------------------------
void SegmentsModel::slotCopyRows(QModelIndexList indexList)
{
    QList<QSharedPointer<AL_IPXACTModels::Segment> > copiedSegments;
    for (QModelIndex const& index : indexList)
    {
        QSharedPointer<AL_IPXACTModels::Segment> segment = segments_->at(index.row());
        copiedSegments.append(segment);
    }

    QVariant addressSpaceVariant;
    addressSpaceVariant.setValue(copiedSegments);

    QMimeData* newMimeData = new QMimeData();
    newMimeData->setData("text/xml/ipxact:segment", QByteArray());
    newMimeData->setImageData(addressSpaceVariant);

    QApplication::clipboard()->setMimeData(newMimeData);
}

//-----------------------------------------------------------------------------
// Function: SegmentsModel::slotPasteRows()
//-----------------------------------------------------------------------------
void SegmentsModel::slotPasteRows()
{
    const QMimeData* pasteData = QApplication::clipboard()->mimeData();

    if (pasteData->hasImage())
    {
        QVariant pasteVariant = pasteData->imageData();
        if (pasteVariant.canConvert<QList<QSharedPointer<AL_IPXACTModels::Segment> > >())
        {
            ReferenceCalculator referenceCalculator(getParameterFinder());

            QList<QSharedPointer<AL_IPXACTModels::Segment> > newSegments = pasteVariant.value<QList<QSharedPointer<AL_IPXACTModels::Segment> > >();

            int rowBegin = segments_->size();
            int rowEnd = rowBegin + newSegments.size() - 1;

            beginInsertRows(QModelIndex(), rowBegin, rowEnd);

            for (QSharedPointer<AL_IPXACTModels::Segment> copySegment : newSegments)
            {
                QSharedPointer<AL_IPXACTModels::Segment> newSegment (new AL_IPXACTModels::Segment(*copySegment));
                newSegment->setName(getUniqueName(newSegment->name(), getCurrentItemNames()));

                segments_->append(newSegment);

                increaseReferencesInPastedSegment(newSegment, referenceCalculator);

                emit segmentAdded(newSegment);
            }

            endInsertRows();

            emit signalContentChanged();
        }
    }
}

bool SegmentsModel::indexIsMandatory(QModelIndex const& index) const
{
    return index.column() == SegmentColumns::NAME || index.column() == SegmentColumns::OFFSET ||
        index.column() == SegmentColumns::RANGE;
}

//-----------------------------------------------------------------------------
// Function: SegmentsModel::getCurrentItemNames()
//-----------------------------------------------------------------------------
QStringList SegmentsModel::getCurrentItemNames()
{
    QStringList names;
    for (QSharedPointer<AL_IPXACTModels::Segment> segment : *segments_)
    {
        names.append(segment->name());
    }

    return names;
}

//-----------------------------------------------------------------------------
// Function: SegmentsModel::increaseReferencesInPastedSegment()
//-----------------------------------------------------------------------------
void SegmentsModel::increaseReferencesInPastedSegment(QSharedPointer<AL_IPXACTModels::Segment> pastedSegment,
    ReferenceCalculator& referenceCalculator)
{
    QStringList segmentExpressions;
    segmentExpressions.append(pastedSegment->getAddressOffset());
    segmentExpressions.append(pastedSegment->getRange());

    QMap<QString, int> referencedParameters = referenceCalculator.getReferencedParameters(segmentExpressions);

    QMapIterator<QString, int> refParameterIterator (referencedParameters);
    while (refParameterIterator.hasNext())
    {
        refParameterIterator.next();
        for (int i = 0; i < refParameterIterator.value(); ++i)
        {
            emit increaseReferences(refParameterIterator.key());
        }
    }
}

//-----------------------------------------------------------------------------
// Function: SegmentsModel::mimeTypes()
//-----------------------------------------------------------------------------
QStringList SegmentsModel::mimeTypes() const
{
    QStringList types(QAbstractItemModel::mimeTypes());

    types << "text/xml/ipxact:segment";

    return types;
}

} // namespace AL_UI
