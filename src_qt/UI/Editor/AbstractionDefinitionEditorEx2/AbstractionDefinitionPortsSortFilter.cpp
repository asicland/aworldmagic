#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: AbstractionDefinitionPortsSortFilter.cpp
//-----------------------------------------------------------------------------
// Project: AWorldMagic (AbstractionDefinitionEditorEx2)
// Author: Mikko Teuho
// Date: 21.11.2017
//
// Description:
// Sort filter proxy model for abstraction definition ports.
//-----------------------------------------------------------------------------

#include "AbstractionDefinitionPortsSortFilter.h"



#include "AbstractionPortsModel.h"
#include "LogicalPortColumns.h"

namespace AL_UI_ABSDEF_EDITOR
{

    //-----------------------------------------------------------------------------
    // Function: AbstractionDefinitionPortsSortFilter::AbstractionDefinitionPortsSortFilter()
    //-----------------------------------------------------------------------------
    AbstractionDefinitionPortsSortFilter::AbstractionDefinitionPortsSortFilter(
         AL_KactusAPI::PortAbstractionInterface* portInterface, QObject *parent) :
    QSortFilterProxyModel(parent),
    portInterface_(portInterface),
    _BuildingStripeCache(false)
    {
        // Changed: 29.10.2026 — Sort and name-filter invalidateFilter() emit these.
        connect(this, &QAbstractItemModel::layoutChanged, this,
            [this]() { invalidateRowStripeCache(); });
        connect(this, &QAbstractItemModel::modelReset, this,
            [this]() { invalidateRowStripeCache(); });
    }

    //-----
    // Function: AbstractionDefinitionPortsSortFilter::setSourceModel()
    // Date: 29.10.2026
    // Follow the source model and drop stripes when its rows or names change.
    //-----
    void AbstractionDefinitionPortsSortFilter::setSourceModel(QAbstractItemModel* sourceModel)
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

        if (!sourceModel)
        {
            return;
        }

        connect(sourceModel, &QAbstractItemModel::modelReset, this,
            [this]() { invalidateRowStripeCache(); });
        connect(sourceModel, &QAbstractItemModel::rowsInserted, this,
            [this]() { invalidateRowStripeCache(); });
        connect(sourceModel, &QAbstractItemModel::rowsRemoved, this,
            [this]() { invalidateRowStripeCache(); });
        connect(sourceModel, &QAbstractItemModel::layoutChanged, this,
            [this]() { invalidateRowStripeCache(); });
        connect(sourceModel, &QAbstractItemModel::dataChanged, this,
            [this](QModelIndex const& topLeft, QModelIndex const& bottomRight)
            {
                if (topLeft.column() <= LogicalPortColumns::NAME &&
                    bottomRight.column() >= LogicalPortColumns::NAME)
                {
                    invalidateRowStripeCache();
                }
            });
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionDefinitionPortsSortFilter::data()
    //-----------------------------------------------------------------------------
    QVariant AbstractionDefinitionPortsSortFilter::data(const QModelIndex &index, int role) const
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

    //-----
    // Function: AbstractionDefinitionPortsSortFilter::getBackgroundColorForIndex()
    // Changed: 29.10.2026 — Read the precomputed stripe. Do not query the previous
    // row's BackgroundRole (that recursion overflowed after a long scroll).
    //-----
    QColor AbstractionDefinitionPortsSortFilter::getBackgroundColorForIndex(QModelIndex const& index) const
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

    //-----
    // Function: AbstractionDefinitionPortsSortFilter::rebuildRowStripeCache()
    // Date: 29.10.2026
    // One pass over proxy rows: same logical name keeps the colour, a new name flips it.
    //-----
    void AbstractionDefinitionPortsSortFilter::rebuildRowStripeCache() const
    {
        // Changed: 29.10.2026 — Ignore cache clears raised by signals during this pass.
        _BuildingStripeCache = true;

        const int proxyRowCount = rowCount();
        _RowStripeByProxyRow.resize(proxyRowCount);

        QColor previousStripe = KactusColors::REGULAR_FIELD;
        QString previousName;

        for (int proxyRow = 0; proxyRow < proxyRowCount; ++proxyRow)
        {
            const QModelIndex nameIndex = index(proxyRow, LogicalPortColumns::NAME);
            const QString name = nameIndex.data(Qt::DisplayRole).toString();

            if (proxyRow == 0)
            {
                previousStripe = KactusColors::REGULAR_FIELD;
            }
            else if (name.compare(previousName) != 0)
            {
                previousStripe = (previousStripe == KactusColors::REGULAR_FIELD) ?
                    KactusColors::FIELD_COLOR : KactusColors::REGULAR_FIELD;
            }

            _RowStripeByProxyRow[proxyRow] = previousStripe;
            previousName = name;
        }

        _BuildingStripeCache = false;
    }

    //-----
    // Function: AbstractionDefinitionPortsSortFilter::invalidateRowStripeCache()
    // Date: 29.10.2026
    // Clear stripes after sort, name filter, or a source name change.
    //-----
    void AbstractionDefinitionPortsSortFilter::invalidateRowStripeCache()
    {
        if (_BuildingStripeCache)
        {
            return;
        }

        _RowStripeByProxyRow.clear();
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionDefinitionPortsSortFilter::isSystemGroupMandatory()
    //-----------------------------------------------------------------------------
    bool AbstractionDefinitionPortsSortFilter::isSystemGroupMandatory(QModelIndex const& index) const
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
    // Function: AbstractionDefinitionPortsSortFilter::undefinedMode()
    //-----------------------------------------------------------------------------
    bool AbstractionDefinitionPortsSortFilter::undefinedMode(QModelIndex const& index) const
    {
        if (index.column() == LogicalPortColumns::PRESENCE || index.column() == LogicalPortColumns::DIRECTION ||
            index.column() == LogicalPortColumns::WIDTH || index.column() == LogicalPortColumns::DEFAULT_VALUE ||
            index.column() == LogicalPortColumns::INITIATIVE || index.column() == LogicalPortColumns::KIND ||
            index.column() == LogicalPortColumns::BUSWIDTH || index.column() == LogicalPortColumns::PROTOCOLTYPE ||
            index.column() == LogicalPortColumns::PAYLOADNAME || index.column() == LogicalPortColumns::PAYLOADTYPE ||
            index.column() == LogicalPortColumns::PAYLOADEXTENSION)
        {
            QModelIndex modeIndex = index.sibling(index.row(), LogicalPortColumns::MODE);

            QVariant modeData = modeIndex.data(Qt::ForegroundRole);
            QColor modeColor = modeData.value<QColor>();
            if (modeColor == KactusColors::ERROR)
            {
                return true;
            }
        }

        return false;
    }


} // namespace AL_UI_ABSDEF_EDITOR