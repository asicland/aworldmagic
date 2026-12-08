//-----------------------------------------------------------------------------
// File: ComponentInstanceConfigurableElementsFilter.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 23.08.2017
//
// Description:
// A filter class for component instance configurable elements.
//-----------------------------------------------------------------------------
#include <UI/BuildOptions.h>
#include <UI/Common/ComponentInstanceEditor/ConfigurableElementsColumns.h>

#include "ComponentInstanceConfigurableElementsFilter.h"

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ComponentInstanceConfigurableElementsFilter::ComponentInstanceConfigurableElementsFilter()
    //-----------------------------------------------------------------------------
    ComponentInstanceConfigurableElementsFilter::ComponentInstanceConfigurableElementsFilter(QObject* parent):
    QSortFilterProxyModel(parent),
    showImmediateValues_(false)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ComponentInstanceConfigurableElementsFilter::~ComponentInstanceConfigurableElementsFilter()
    //-----------------------------------------------------------------------------
    ComponentInstanceConfigurableElementsFilter::~ComponentInstanceConfigurableElementsFilter()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ComponentInstanceConfigurableElementsFilter::setShowImmediateValues()
    //-----------------------------------------------------------------------------
    void ComponentInstanceConfigurableElementsFilter::setShowImmediateValues(bool show)
    {
        showImmediateValues_ = show;
        invalidate();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentInstanceConfigurableElementsFilter::filterAcceptsRow()
    // Changed: 23.10.2026 — Read editability from the f(x) column.
    //-----------------------------------------------------------------------------
    bool ComponentInstanceConfigurableElementsFilter::filterAcceptsRow(int source_row,
        QModelIndex const& source_parent) const
    {
        if (!source_parent.isValid())
        {
            QModelIndex categoryIndex = sourceModel()->index(source_row, 0, QModelIndex());

            return sourceModel()->rowCount(categoryIndex) != 0 &&
                (indexContainsEditableChildren(categoryIndex) || showImmediateValues_);
        }

        else
        {
            // Changed: 23.10.2026 — Editability lives on f(x). Value is read-only, so testing it would hide every row.
            QModelIndex itemIndex = sourceModel()->index(source_row, ConfigurableElementsColumns::EXPRESSION, source_parent);
            return (showImmediateValues_ || itemIndex.flags().testFlag(Qt::ItemIsEditable));
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentInstanceConfigurableElementsFilter::indexContainsEditableChildren()
    // Changed: 23.10.2026 — Read editability from the f(x) column.
    //-----------------------------------------------------------------------------
    bool ComponentInstanceConfigurableElementsFilter::indexContainsEditableChildren(QModelIndex const& index) const
    {
        QModelIndex nameIndex = index.sibling(index.row(), ConfigurableElementsColumns::NAME);
        QString indexName = nameIndex.data(Qt::DisplayRole).toString();

        for (int i = 0; i < index.model()->rowCount(index); ++i)
        {
            // Changed: 23.10.2026 — A category stays visible when one child f(x) cell is editable.
            QModelIndex childIndex = sourceModel()->index(i, ConfigurableElementsColumns::EXPRESSION, index);
            if (childIndex.flags().testFlag(Qt::ItemIsEditable))
            {
                return true;
            }
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentInstanceConfigurableElementsFilter::onInvalidateFilter()
    //-----------------------------------------------------------------------------
    void ComponentInstanceConfigurableElementsFilter::onInvalidateFilter()
    {
        invalidate();
    }

}; // end of 'namespace AL_UI'