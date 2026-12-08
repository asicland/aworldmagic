//-----------------------------------------------------------------------------
// File: ViewsModel.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 12.6.2012
//
// Description:
// The model to manage the views summary.
//-----------------------------------------------------------------------------

#include <UI/BuildOptions.h>

#include "ViewsModel.h"
#include "ViewColumns.h"

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ViewsModel::ViewsModel()
    //-----------------------------------------------------------------------------
    ViewsModel::ViewsModel(QSharedPointer<AL_IPXACTModels::Component> component, QSharedPointer<AL_KactusAPI::Validator::ViewValidator> viewValidator,
        QObject* parent):
    QAbstractTableModel(parent),
    component_(component),
    views_(component->getViews()),
    viewValidator_(viewValidator)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ViewsModel::~ViewsModel()
    //-----------------------------------------------------------------------------
    ViewsModel::~ViewsModel()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ViewsModel::rowCount()
    //-----------------------------------------------------------------------------
    int ViewsModel::rowCount(QModelIndex const& parent) const
    {
	    if (parent.isValid())
        {
		    return 0;
	    }
        return views_->size();
    }

    //-----------------------------------------------------------------------------
    // Function: ViewsModel::columnCount()
    //-----------------------------------------------------------------------------
    int ViewsModel::columnCount(QModelIndex const& parent) const
    {
	    if (parent.isValid())
        {
		    return 0;
	    }
        return ViewColumns::COLUMN_COUNT;
    }

    //-----------------------------------------------------------------------------
    // Function: ViewsModel::flags()
    //-----------------------------------------------------------------------------
    Qt::ItemFlags ViewsModel::flags(QModelIndex const& index) const
    {
	    if (!index.isValid())
        {
		    return Qt::NoItemFlags;
	    }
	    // the type only displays the type of the view, it can not be edited.
	    else if (index.column() == ViewColumns::TYPE_COLUMN)
        {
		    return Qt::ItemIsSelectable | Qt::ItemIsEnabled;
	    }

	    // other columns can be edited
	    return Qt::ItemIsSelectable | Qt::ItemIsEnabled | Qt::ItemIsEditable;
    }

    //-----------------------------------------------------------------------------
    // Function: ViewsModel::headerData()
    //-----------------------------------------------------------------------------
    QVariant ViewsModel::headerData(int section, Qt::Orientation orientation, int role) const
    {
	    if (orientation != Qt::Horizontal)
        {
		    return QVariant();
        }

        if (Qt::DisplayRole == role)
        {
            if (section == ViewColumns::NAME_COLUMN)
            {
                return tr("Name");
            }
            else if (section == ViewColumns::TYPE_COLUMN)
            {
                return tr("View type");
            }
            else if (section == ViewColumns::DESCRIPTION_COLUMN)
            {
                return tr("Description");
            }
            else
            {
                return QVariant();
            }
        }
        else
        {
            return QVariant();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ViewsModel::data()
    //-----------------------------------------------------------------------------
    QVariant ViewsModel::data(QModelIndex const& index, int role) const
    {
	    if (!index.isValid() || index.row() < 0 || index.row() >= views_->size())
        {
            return QVariant();
        }

        QSharedPointer<AL_IPXACTModels::View> view = views_->at(index.row());

        if (role == Qt::EditRole && index.column() == ViewColumns::DESCRIPTION_COLUMN)
        {
            return view->description();
        }
        else if (role == Qt::DisplayRole || role == Qt::EditRole)
        {
            if (index.column() == ViewColumns::NAME_COLUMN)
            {
                if (!view->name().isEmpty())
                {
                    return views_->at(index.row())->name();
                }
                else
                {
                    return "unnamed";
                }
            }
            else if (index.column() == ViewColumns::TYPE_COLUMN)
            {
                if (view->isHierarchical())
                {
                    return tr("hierarchical");
                }
                else
                {
                    return tr("non-hierarchical");
                }
            }
            else if (index.column() == ViewColumns::DESCRIPTION_COLUMN)
            {
                return view->description().replace(QRegularExpression("\n.*$", 
                    QRegularExpression::DotMatchesEverythingOption), "...");
            }
            else
            {
                return QVariant();
            }
	    }   
	    else if (role == Qt::ForegroundRole)
        {
            if (index.column() == ViewColumns::TYPE_COLUMN)
            {
                return KactusColors::DISABLED_TEXT;
            }
            else if (index.column() == ViewColumns::NAME_COLUMN && !viewValidator_->hasValidName(view->name()))
            {
                return KactusColors::ERROR;
            }
            else
            {
                return KactusColors::REGULAR_TEXT;
            }
	    }
	    else if (role == Qt::BackgroundRole)
        {
            if (index.column() == ViewColumns::NAME_COLUMN)
            {
                return KactusColors::MANDATORY_FIELD;
            }
            else
            {
                return KactusColors::REGULAR_FIELD;
            }
        }
        else 
        {
		    return QVariant();
	    }
    }

    //-----------------------------------------------------------------------------
    // Function: ViewsModel::setData()
    //-----------------------------------------------------------------------------
    bool ViewsModel::setData(QModelIndex const& index, const QVariant& value, int role)
    {
	    if (!index.isValid() || index.row() < 0 || index.row() >= views_->size())
        {
		    return false;
	    }

        QSharedPointer<AL_IPXACTModels::View> view = views_->at(index.row());

	    if (role == Qt::EditRole)
        {
            if (index.column() == ViewColumns::NAME_COLUMN)
            {
                view->setName(value.toString());
            }
            else if (index.column() == ViewColumns::DESCRIPTION_COLUMN)
            {
                view->setDescription(value.toString());
            }
            // type is not edited directly, it is only shown
            else
            {
                return false;
            }

		    emit dataChanged(index, index);
		    // Changed: 14.10.2026 — Emit signalContentChanged after the signal rename.
		    emit signalContentChanged();
		    return true;
	    }
	    else 
        {
		    return false;
	    }
    }

    //-----------------------------------------------------------------------------
    // Function: ViewsModel::slotAddItem()
    // Changed: 14.10.2026 — Renamed from onAddItem to match the slot prefix rule.
    //-----------------------------------------------------------------------------
    void ViewsModel::slotAddItem(QModelIndex const& index)
    {
	    int row = views_->size();

	    // if the index is valid then add the item to the correct position
	    if (index.isValid())
        {
		    row = index.row();
	    }

	    beginInsertRows(QModelIndex(), row, row);
	    views_->insert(row, QSharedPointer<AL_IPXACTModels::View>(new AL_IPXACTModels::View()));
	    endInsertRows();

	    // Changed: 14.10.2026 — Emit signalViewAdded after the signal rename.
	    // inform navigation tree that file set is added
	    emit signalViewAdded(row);

	    // Changed: 14.10.2026 — Emit signalContentChanged after the signal rename.
	    // tell also parent widget that contents have been changed
	    // Changed: 14.10.2026 — Emit signalContentChanged after the ItemEditor signal rename.
	    emit signalContentChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: ViewsModel::slotRemoveItem()
    // Changed: 14.10.2026 — Renamed from onRemoveItem to match the slot prefix rule.
    //-----------------------------------------------------------------------------
    void ViewsModel::slotRemoveItem(QModelIndex const& index)
    {
	    // don't remove anything if index is invalid
	    if (!index.isValid() || index.row() < 0 || index.row() >= views_->size())
        {
		    return;
	    }

	    // remove the specified item
	    beginRemoveRows(QModelIndex(), index.row(), index.row());
	    views_->removeAt(index.row());
	    endRemoveRows();

	    // Changed: 14.10.2026 — Emit signalViewRemoved after the signal rename.
	    // inform navigation tree that file set has been removed
	    emit signalViewRemoved(index.row());

	    // Changed: 14.10.2026 — Emit signalContentChanged after the signal rename.
	    // tell also parent widget that contents have been changed
	    // Changed: 14.10.2026 — Emit signalContentChanged after the ItemEditor signal rename.
	    emit signalContentChanged();
    }

}; // end of 'namespace AL_UI'