#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ParametersModel.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 4.4.2011
//
// Description:
// Table model that can be used to display parameters to be edited.
//-----------------------------------------------------------------------------

#include "ParametersModel.h"
#include "ParameterColumns.h"





using namespace std;

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ParametersModel::ParametersModel()
    //-----------------------------------------------------------------------------
    ParametersModel::ParametersModel(AL_KactusAPI::ParametersInterface* parameterInterface,
        QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
        QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder, QObject *parent) :
    AbstractParameterModel(parameterInterface, expressionParser, parameterFinder, parent)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ParametersModel::columnCount()
    //-----------------------------------------------------------------------------
    int ParametersModel::columnCount(QModelIndex const& parent) const
    {
	    if (parent.isValid())
        {
		    return 0;
	    }

	    return ParameterColumns::COLUMN_COUNT;
    }

    //-----------------------------------------------------------------------------
    // Function: parametersmodel::resetModel()
    //-----------------------------------------------------------------------------
    void ParametersModel::resetModelItems()
    {
        beginResetModel();
        endResetModel();
    }

    //-----------------------------------------------------------------------------
    // Function: ParametersModel::onAddItem()
    //-----------------------------------------------------------------------------
    void ParametersModel::onAddItem(QModelIndex const& index)
    {
        int row = getInterface()->itemCount();

        // if the index is valid then add the item to the correct position
        if (index.isValid())
        {
            row = index.row();
        }

        AL_KactusAPI::ParametersInterface* parameterInterface = dynamic_cast<AL_KactusAPI::ParametersInterface*>(getInterface());
        if (parameterInterface)
        {
            beginInsertRows(QModelIndex(), row, row);
            parameterInterface->addParameter(row);
            endInsertRows();

            // tell also parent widget that contents have been changed
            emit contentChanged();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ParametersModel::onRemoveItem()
    //-----------------------------------------------------------------------------
    void ParametersModel::onRemoveItem(QModelIndex const& index ) 
    {
	    // don't remove anything if index is invalid
 	    if (!index.isValid() || index.row() < 0 || index.row() >= rowCount()) 
        {
		    return;
	    }

        if (canRemoveRow(index.row()))
        {
            AL_KactusAPI::ParametersInterface* parameterInterface = dynamic_cast<AL_KactusAPI::ParametersInterface*>(getInterface());
            if (parameterInterface)
            {
                string parameterName = getInterface()->getIndexedItemName(index.row());

                // remove the specified item
                beginRemoveRows(QModelIndex(), index.row(), index.row());
                parameterInterface->removeParameter(parameterName);
                endRemoveRows();

                // tell also parent widget that contents have been changed
                emit contentChanged();
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ParametersModel::onRemoveAllItems()
    // Date: 10.09.2026
    // Bulk-clear all parameters once (Remove all rows / Import clear; no per-row dialogs).
    //-----------------------------------------------------------------------------
    void ParametersModel::onRemoveAllItems()
    {
        AL_KactusAPI::ParametersInterface* parameterInterface =
            dynamic_cast<AL_KactusAPI::ParametersInterface*>(getInterface());
        if (!parameterInterface)
        {
            return;
        }

        int const count = parameterInterface->itemCount();
        if (count <= 0)
        {
            return;
        }

        beginResetModel();

        // Force-remove every row; caller already confirmed Replace / Remove all. Added: 10.09.2026
        for (int row = count - 1; row >= 0; --row)
        {
            string const parameterName = getInterface()->getIndexedItemName(row);
            parameterInterface->removeParameter(parameterName);
        }

        endResetModel();
        emit contentChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: ParametersModel::nameColumn()
    //-----------------------------------------------------------------------------
    int ParametersModel::nameColumn() const
    {
        return ParameterColumns::NAME;
    }

    //-----------------------------------------------------------------------------
    // Function: ParametersModel::displayNameColumn()
    //-----------------------------------------------------------------------------
    int ParametersModel::displayNameColumn() const
    {
        return ParameterColumns::DISPLAY_NAME;
    }

    //-----------------------------------------------------------------------------
    // Function: ParameterDelegate::choiceColumn()
    //-----------------------------------------------------------------------------
    int ParametersModel::choiceColumn() const
    {
        return ParameterColumns::CHOICE;
    }

    //-----------------------------------------------------------------------------
    // Function: ParameterDelegate::formatColumn()
    //-----------------------------------------------------------------------------
    int ParametersModel::typeColumn() const
    {
        return ParameterColumns::TYPE;
    }

    //-----------------------------------------------------------------------------
    // Function: parametersmodel::bitWidthLeftColumn()
    //-----------------------------------------------------------------------------
    int ParametersModel::bitWidthLeftColumn() const
    {
        return ParameterColumns::BITWIDTH_LEFT;
    }

    //-----------------------------------------------------------------------------
    // Function: parametersmodel::bitWidthRightColumn()
    //-----------------------------------------------------------------------------
    int ParametersModel::bitWidthRightColumn() const
    {
        return ParameterColumns::BITWIDTH_RIGHT;
    }

    //-----------------------------------------------------------------------------
    // Function: ParameterDelegate::minimumColumn()
    //-----------------------------------------------------------------------------
    int ParametersModel::minimumColumn() const
    {
        return ParameterColumns::MINIMUM;
    }

    //-----------------------------------------------------------------------------
    // Function: ParameterDelegate::maximumColumn()
    //-----------------------------------------------------------------------------
    int ParametersModel::maximumColumn() const
    {
        return ParameterColumns::MAXIMUM;
    }

    //-----------------------------------------------------------------------------
    // Function: ParameterDelegate::valueColumn()
    //-----------------------------------------------------------------------------
    int ParametersModel::valueColumn() const
    {
        return ParameterColumns::VALUE;
    }

    //-----------------------------------------------------------------------------
    // Function: ParameterDelegate::resolveColumn()
    //-----------------------------------------------------------------------------
    int ParametersModel::resolveColumn() const
    {
        return ParameterColumns::RESOLVE;
    }

    //-----------------------------------------------------------------------------
    // Function: parametersmodel::arrayLeftColumn()
    //-----------------------------------------------------------------------------
    int ParametersModel::arrayLeftColumn() const
    {
        return ParameterColumns::ARRAY_LEFT;
    }

    //-----------------------------------------------------------------------------
    // Function: parametersmodel::arrayRightColumn()
    //-----------------------------------------------------------------------------
    int ParametersModel::arrayRightColumn() const
    {
        return ParameterColumns::ARRAY_RIGHT;
    }

    //-----------------------------------------------------------------------------
    // Function: ParametersModel::descriptionColumn()
    //-----------------------------------------------------------------------------
    int ParametersModel::descriptionColumn() const
    {
        return ParameterColumns::DESCRIPTION;
    }

    //-----------------------------------------------------------------------------
    // Function: parametersmodel::idColumn()
    //-----------------------------------------------------------------------------
    int ParametersModel::idColumn() const
    {
        return ParameterColumns::ID;
    }

    //-----------------------------------------------------------------------------
    // Function: parametersmodel::usageCountColumn()
    //-----------------------------------------------------------------------------
    int ParametersModel::usageCountColumn() const
    {
        return ParameterColumns::USAGE_COUNT;
    }

}; // end of 'namespace AL_UI'