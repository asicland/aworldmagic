#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: AdHocVisibilityEditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Joni-Matti Maatta
// Date: 16.2.2012
//
// Description:
// Ad-hoc visibility editor.
//-----------------------------------------------------------------------------

#include "AdHocVisibilityEditor.h"
#include "AdHocVisibilityDelegate.h"
#include "AdHocVisibilityColumns.h"




#include <UI/Common/IEditProvider.h>

#include <UI/HWDesign/AdHocEnabled.h>
#include <UI/HWDesign/HWComponentItem.h>
#include <UI/HWDesign/HWChangeCommands.h>
#include <UI/HWDesign/AdhocEditor/AdHocVisibilityPolicy.h>





namespace AL_UI
{
    namespace
    {
        bool isDataSourceItemAlive(const QPointer<HWComponentItem>& item)
        {
            return !item.isNull() && item->scene() != nullptr;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocVisibilityEditor::AdHocVisibilityEditor()
    //-----------------------------------------------------------------------------
    AdHocVisibilityEditor::AdHocVisibilityEditor(QWidget *parent):
    QWidget(parent),
    dataSource_(nullptr),
    _DataSourceItem(nullptr),
    visibilityPolicy_(new AdHocVisibilityPolicy()),
    nameLabel_(this),
    portAdHocTable_(this),
    adHocModel_(visibilityPolicy_, this)
    {
	    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Expanding);

        // Set settings for the table view.
        portAdHocTable_.setSortingEnabled(true);
        portAdHocTable_.setSelectionMode(QAbstractItemView::SingleSelection);
        portAdHocTable_.setItemDelegate(new AdHocVisibilityDelegate(this));
        portAdHocTable_.verticalHeader()->hide();

        QSortFilterProxyModel* proxy = new QSortFilterProxyModel(this);
        proxy->setSourceModel(&adHocModel_);
        portAdHocTable_.setModel(proxy);

        // Sort the table.
        portAdHocTable_.sortByColumn(0, Qt::AscendingOrder);

        portAdHocTable_.setColumnWidth(AdHocVisibilityColumns::ADHOC_COL_DIRECTION, 70);
        portAdHocTable_.setColumnWidth(AdHocVisibilityColumns::ADHOC_COL_VISIBILITY, 70);
        portAdHocTable_.horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        portAdHocTable_.horizontalHeader()->setSectionResizeMode(
            AdHocVisibilityColumns::ADHOC_COL_DIRECTION, QHeaderView::Fixed);
        portAdHocTable_.horizontalHeader()->setSectionResizeMode(
            AdHocVisibilityColumns::ADHOC_COL_VISIBILITY, QHeaderView::Fixed);

        QVBoxLayout* layout = new QVBoxLayout(this);
        layout->addWidget(&nameLabel_);
        layout->addWidget(&portAdHocTable_, 1);
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocVisibilityEditor::~AdHocVisibilityEditor()
    //-----------------------------------------------------------------------------
    AdHocVisibilityEditor::~AdHocVisibilityEditor()
    {
        clear();
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocVisibilityEditor::setDataSource()
    //-----------------------------------------------------------------------------
    void AdHocVisibilityEditor::setDataSource(AdHocEnabled* dataSource, QSharedPointer<AL_IPXACTModels::Design> design,
        QSharedPointer<IEditProvider> editProvider, bool lockEditor)
    {
        HWComponentItem* newItem = dataSource != nullptr ? dynamic_cast<HWComponentItem*>(dataSource) : nullptr;
        if (newItem == nullptr || newItem->scene() == nullptr || design.isNull())
        {
            clear();
            return;
        }

	    // If a previous data source has been specified, detach it from the editor.
	    if (dataSource_ != nullptr && dataSource_ != dataSource)
        {
            if (isDataSourceItemAlive(_DataSourceItem))
            {
                dataSource_->detach(this);
            }
            else
            {
                dataSource_ = nullptr;
                _DataSourceItem.clear();
            }
	    }

	    dataSource_ = dataSource;
        _DataSourceItem = newItem;

        nameLabel_.setText(tr("Component: %1").arg(dataSource_->adHocIdentifier()));

        portAdHocTable_.setEnabled(!lockEditor);

        visibilityPolicy_->setDataSource(dataSource, design->getAdHocConnections());

        adHocModel_.setDataSource(dataSource_, editProvider);
        portAdHocTable_.resizeRowsToContents();
        portAdHocTable_.show();
        nameLabel_.show();

        // Attach the data source to the editor.
        dataSource_->attach(this);
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocVisibilityEditor::clear()
    //-----------------------------------------------------------------------------
    void AdHocVisibilityEditor::clear()
    {
        if (isDataSourceItemAlive(_DataSourceItem) && dataSource_ != nullptr)
        {
            dataSource_->detach(this);
        }

	    dataSource_ = nullptr;
        _DataSourceItem.clear();
        adHocModel_.setDataSource(nullptr, nullptr);

        visibilityPolicy_->setDataSource(nullptr, nullptr);

        nameLabel_.hide();
        portAdHocTable_.hide();
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocVisibilityEditor::onContentChanged()
    //-----------------------------------------------------------------------------
    void AdHocVisibilityEditor::onContentChanged()
    {
        adHocModel_.updateVisibilities();
    }

}; // end of 'namespace AL_UI'
