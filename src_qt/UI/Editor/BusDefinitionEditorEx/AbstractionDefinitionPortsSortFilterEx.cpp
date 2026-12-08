#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: AbstractionDefinitionPortsSortFilterEx.cpp
//-----------------------------------------------------------------------------
// Project: AWM
// Author: P.H.G
// Date: 19.06.2024
//
// Description:
// Sort filter proxy model for abstraction definition ports.
//-----------------------------------------------------------------------------



#include "AbstractionPortsModelEx.h"
#include "LogicalPortColumns.h"

#include "AbstractionDefinitionPortsSortFilterEx.h"

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: AbstractionDefinitionPortsSortFilterEx::AbstractionDefinitionPortsSortFilterEx()
    //-----------------------------------------------------------------------------
    AbstractionDefinitionPortsSortFilterEx::AbstractionDefinitionPortsSortFilterEx(
         AL_KactusAPI::PortAbstractionInterface* portInterface, QObject *parent) :
    QSortFilterProxyModel(parent),
    portInterface_(portInterface)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionDefinitionPortsSortFilterEx::setSourceModel()
    //-----------------------------------------------------------------------------
    void AbstractionDefinitionPortsSortFilterEx::setSourceModel(QAbstractItemModel* sourceModel)
    {
        if (this->sourceModel() == sourceModel)
        {
            return;
        }

        if (QAbstractItemModel* previousModel = this->sourceModel())
        {
            disconnect(previousModel, nullptr, this, nullptr);
        }

        QSortFilterProxyModel::setSourceModel(sourceModel);
        invalidateRowStripeCache();

        if (sourceModel != nullptr)
        {
            connect(sourceModel, &QAbstractItemModel::modelReset, this,
                [this]() { invalidateRowStripeCache(); });
            connect(sourceModel, &QAbstractItemModel::rowsInserted, this,
                [this]() { invalidateRowStripeCache(); });
            connect(sourceModel, &QAbstractItemModel::rowsRemoved, this,
                [this]() { invalidateRowStripeCache(); });
            connect(sourceModel, &QAbstractItemModel::layoutChanged, this,
                [this]() { invalidateRowStripeCache(); });
            connect(sourceModel, &QAbstractItemModel::dataChanged, this,
                [this](QModelIndex const& topLeft, QModelIndex const& bottomRight) {
                    for (int column = topLeft.column(); column <= bottomRight.column(); ++column)
                    {
                        if (column == LogicalPortColumns::NAME ||
                            column == LogicalPortColumns::MODE ||
                            column == LogicalPortColumns::SYSTEM_GROUP)
                        {
                            invalidateRowStripeCache();
                            return;
                        }
                    }
                });
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionDefinitionPortsSortFilterEx::data()
    //-----------------------------------------------------------------------------
    QVariant AbstractionDefinitionPortsSortFilterEx::data(const QModelIndex &index, int role) const
    {
        if (role == Qt::BackgroundRole)
        {
            return getBackgroundColorForIndex(index);
        }
        else
        {
            return QSortFilterProxyModel::data(index, role);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionDefinitionPortsSortFilterEx::getBackgroundColorForIndex()
    //-----------------------------------------------------------------------------
    QColor AbstractionDefinitionPortsSortFilterEx::getBackgroundColorForIndex(QModelIndex const& index) const
    {
        if (_RowStripeByProxyRow.size() != rowCount())
        {
            rebuildRowStripeCache();
        }

        bool systemGroupIsMandatory = isSystemGroupMandatory(index);
        if (index.column() == LogicalPortColumns::NAME || systemGroupIsMandatory)
        {
            return KactusColors::MANDATORY_FIELD;
        }
        else if ((index.column() == LogicalPortColumns::SYSTEM_GROUP && !systemGroupIsMandatory) ||
            undefinedMode(index))
        {
            return KactusColors::DISABLED_FIELD;
        }

        if (index.row() < 0 || index.row() >= _RowStripeByProxyRow.size())
        {
            return KactusColors::REGULAR_FIELD;
        }

        return _RowStripeByProxyRow.at(index.row());
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionDefinitionPortsSortFilterEx::isSystemGroupMandatory()
    //-----------------------------------------------------------------------------
    bool AbstractionDefinitionPortsSortFilterEx::isSystemGroupMandatory(QModelIndex const& index) const
    {
        if (index.column() == LogicalPortColumns::SYSTEM_GROUP)
        {
            QModelIndex modeIndex = index.sibling(index.row(), LogicalPortColumns::MODE);
            QString portMode = modeIndex.data(Qt::DisplayRole).toString();
            if (portMode.compare(QStringLiteral("system"), Qt::CaseInsensitive) == 0)
            {
                return true;
            }
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionDefinitionPortsSortFilterEx::undefinedMode()
    //-----------------------------------------------------------------------------
    bool AbstractionDefinitionPortsSortFilterEx::undefinedMode(QModelIndex const& index) const
    {
        if (index.column() == LogicalPortColumns::PRESENCE || index.column() == LogicalPortColumns::DIRECTION ||
            index.column() == LogicalPortColumns::WIDTH || index.column() == LogicalPortColumns::DEFAULT_VALUE ||
            index.column() == LogicalPortColumns::INITIATIVE || index.column() == LogicalPortColumns::KIND ||
            index.column() == LogicalPortColumns::BUSWIDTH || index.column() == LogicalPortColumns::PROTOCOLTYPE ||
            index.column() == LogicalPortColumns::PAYLOADNAME || index.column() == LogicalPortColumns::PAYLOADTYPE ||
            index.column() == LogicalPortColumns::PAYLOADEXTENSION)
        {
            QModelIndex sourceIndex = mapToSource(index);
            if (!sourceIndex.isValid())
            {
                return false;
            }

            return isModeInvalidForSourceRow(sourceIndex.row());
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionDefinitionPortsSortFilterEx::isModeInvalidForSourceRow()
    //-----------------------------------------------------------------------------
    bool AbstractionDefinitionPortsSortFilterEx::isModeInvalidForSourceRow(int sourceRow) const
    {
        if (sourceRow < 0 || sourceRow >= portInterface_->itemCount())
        {
            return false;
        }

        std::string portName = portInterface_->getIndexedItemName(sourceRow);
        General::InterfaceMode portMode = portInterface_->getMode(sourceRow);
        std::string portModeString = portInterface_->getModeString(sourceRow);

        return portMode == General::INTERFACE_MODE_COUNT ||
            portInterface_->portHasMultiplesOfMasterOrSlave(portName, portModeString);
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionDefinitionPortsSortFilterEx::rebuildRowStripeCache()
    //-----------------------------------------------------------------------------
    void AbstractionDefinitionPortsSortFilterEx::rebuildRowStripeCache() const
    {
        int const proxyRowCount = rowCount();
        _RowStripeByProxyRow.resize(proxyRowCount);

        QColor previousStripe = KactusColors::REGULAR_FIELD;
        QString previousName;

        for (int proxyRow = 0; proxyRow < proxyRowCount; ++proxyRow)
        {
            QModelIndex nameIndex = index(proxyRow, LogicalPortColumns::NAME);
            QString name = nameIndex.data(Qt::DisplayRole).toString();

            if (proxyRow == 0 || name.compare(previousName) != 0)
            {
                if (proxyRow == 0)
                {
                    previousStripe = KactusColors::REGULAR_FIELD;
                }
                else
                {
                    previousStripe = (previousStripe == KactusColors::REGULAR_FIELD) ?
                        KactusColors::FIELD_COLOR : KactusColors::REGULAR_FIELD;
                }
            }

            _RowStripeByProxyRow[proxyRow] = previousStripe;
            previousName = name;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionDefinitionPortsSortFilterEx::invalidateRowStripeCache()
    //-----------------------------------------------------------------------------
    void AbstractionDefinitionPortsSortFilterEx::invalidateRowStripeCache()
    {
        _RowStripeByProxyRow.clear();
    }


}; // end of 'namespace AL_UI'
