#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: VLNVDialer.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Antti Kamppi
// Date: 11.07.2011
//
// Description:
// VLNVDialer is used to set options that specify what objects to display in library.
//-----------------------------------------------------------------------------

#include "VLNVDialer.h"






#include <UI/Widgets/tagEditor/TagSelectorContainer.h>

namespace AL_UI
{

//-----------------------------------------------------------------------------
// Function: VLNVDialer::VLNVDialer()
//-----------------------------------------------------------------------------
VLNVDialer::VLNVDialer(QWidget *parent):
    QWidget(parent),
    hideButton_(QIcon(":/resources/Res/filter.png"), QString(), this),
    selectAllButton_(QIcon(":/resources/Res/check-all.png"), QString(), this),
    filters_(this),
    dialer_(this),
    tagGroup_(tr("Tags"), this),
    tagFilter_(new TagSelectorContainer(this))
{
    hideButton_.setToolTip(tr("Show/hide Filters"));
    hideButton_.setFlat(true);

    selectAllButton_.setToolTip(tr("Select all"));
    selectAllButton_.setFlat(true);

    tagGroup_.setFlat(true);

	// check if the filters were visible or not previously
	QSettings settings;
	hideFilters_ = !settings.value("FilterWidget/Hidden", false).toBool();
	onHideShowClick();

    connect(&hideButton_, SIGNAL(clicked(bool)), this, SLOT(onHideShowClick()), Qt::UniqueConnection);
    connect(&selectAllButton_, SIGNAL(clicked(bool)), this, SLOT(onSelectAll()), Qt::UniqueConnection);

	connect(&dialer_, SIGNAL(vendorChanged(const QString&)),
		this, SIGNAL(vendorChanged(const QString&)), Qt::UniqueConnection);
	connect(&dialer_, SIGNAL(libraryChanged(const QString&)),
		this, SIGNAL(libraryChanged(const QString&)), Qt::UniqueConnection);
	connect(&dialer_, SIGNAL(nameChanged(const QString&)),
		this, SIGNAL(nameChanged(const QString&)), Qt::UniqueConnection);
	connect(&dialer_, SIGNAL(versionChanged(const QString&)),
		this, SIGNAL(versionChanged(const QString&)), Qt::UniqueConnection);

	connect(&filters_, SIGNAL(firmnessChanged(const AL_KactusAPI::Utils::FirmnessOptions&)),
		this, SIGNAL(firmnessChanged(const AL_KactusAPI::Utils::FirmnessOptions&)), Qt::UniqueConnection);
	connect(&filters_, SIGNAL(implementationChanged(const AL_KactusAPI::Utils::ImplementationOptions&)),
		this, SIGNAL(implementationChanged(const AL_KactusAPI::Utils::ImplementationOptions&)), Qt::UniqueConnection);
	connect(&filters_, SIGNAL(typeChanged(const AL_KactusAPI::Utils::TypeOptions&)),
		this, SIGNAL(typeChanged(const AL_KactusAPI::Utils::TypeOptions&)), Qt::UniqueConnection);
	connect(&filters_, SIGNAL(hierarchyChanged(const AL_KactusAPI::Utils::HierarchyOptions&)),
		this, SIGNAL(hierarchyChanged(const AL_KactusAPI::Utils::HierarchyOptions&)), Qt::UniqueConnection);
    connect(&filters_, SIGNAL(optionsChanged(AL_KactusAPI::Utils::FilterOptions const&)),
        this, SIGNAL(filtersChanged(AL_KactusAPI::Utils::FilterOptions const&)), Qt::UniqueConnection);
    connect(tagFilter_, SIGNAL(contentChanged()), this, SLOT(onHandleTagFilterChange()), Qt::UniqueConnection);

    setupLayout();
}

//-----------------------------------------------------------------------------
// Function: VLNVDialer::setRootItem()
//-----------------------------------------------------------------------------
void VLNVDialer::setRootItem(const AL_KactusAPI::LibraryItem* rootItem)
{
    dialer_.setRootItem(rootItem);
}

//-----------------------------------------------------------------------------
// Function: VLNVDialer::loadFilterSettings()
//-----------------------------------------------------------------------------
void VLNVDialer::loadFilterSettings(QSettings& settings)
{
    AL_KactusAPI::Utils::FilterOptions filters;
    settings.beginGroup("LibraryFilters");
    settings.beginGroup("Type");
    filters.type.components_ = settings.value("ShowComponents", true).toBool();
    filters.type.buses_ = settings.value("ShowBuses", true).toBool();
    filters.type.catalogs_ = settings.value("ShowCatalogs", true).toBool();
    filters.type.apis_ = settings.value("ShowApis", true).toBool();
    filters.type.advanced_ = settings.value("ShowAdvanced", false).toBool();
    settings.endGroup();
    settings.beginGroup("Implementation");
    filters.implementation.hw_ = settings.value("ShowHW", true).toBool();
    filters.implementation.sw_ = settings.value("ShowSW", true).toBool();
    filters.implementation.system_ = settings.value("ShowSystem", true).toBool();
    settings.endGroup();
    // Changed: 26.11.2026 — Persist System/Platform product-hierarchy filter flags.
    settings.beginGroup("Hierarchy");
    filters.hierarchy.flat_ = settings.value("ShowGlobal", true).toBool();
    filters.hierarchy.product_ = settings.value("ShowProduct", true).toBool();
    filters.hierarchy.board_ = settings.value("ShowBoard", true).toBool();
    filters.hierarchy.chip_ = settings.value("ShowChip", true).toBool();
    filters.hierarchy.soc_ = settings.value("ShowSoC", true).toBool();
    filters.hierarchy.ip_ = settings.value("ShowIP", true).toBool();
    filters.hierarchy.system_ = settings.value("ShowSystem", true).toBool();
    filters.hierarchy.platform_ = settings.value("ShowPlatform", true).toBool();
    settings.endGroup();
    settings.beginGroup("Firmness");
    filters.firmness.templates_ = settings.value("ShowTemplates", true).toBool();
    filters.firmness.mutable_ = settings.value("ShowMutable", true).toBool();
    filters.firmness.fixed_ = settings.value("ShowFixed", true).toBool();
    settings.endGroup();

    filters_.setFilters(filters);
}

//-----------------------------------------------------------------------------
// Function: VLNVDialer::saveFilterSettings()
//-----------------------------------------------------------------------------
void VLNVDialer::saveFilterSettings(QSettings& settings) const
{
    AL_KactusAPI::Utils::FilterOptions filters = filters_.getFilters();

    // Save filters.
    settings.beginGroup("LibraryFilters");
    settings.beginGroup("Type");
    settings.setValue("ShowComponents", filters.type.components_);
    settings.setValue("ShowBuses", filters.type.buses_);
    settings.setValue("ShowCatalogs", filters.type.catalogs_);
    settings.setValue("ShowApis", filters.type.apis_);
    settings.setValue("ShowAdvanced", filters.type.advanced_);
    settings.endGroup();
    settings.beginGroup("Implementation");
    settings.setValue("ShowHW", filters.implementation.hw_);
    settings.setValue("ShowSW", filters.implementation.sw_);
    settings.setValue("ShowSystem", filters.implementation.system_);
    settings.endGroup();
    // Changed: 26.11.2026 — Persist System/Platform product-hierarchy filter flags.
    settings.beginGroup("Hierarchy");
    settings.setValue("ShowGlobal", filters.hierarchy.flat_);
    settings.setValue("ShowProduct", filters.hierarchy.product_);
    settings.setValue("ShowBoard", filters.hierarchy.board_);
    settings.setValue("ShowChip", filters.hierarchy.chip_);
    settings.setValue("ShowSoC", filters.hierarchy.soc_);
    settings.setValue("ShowIP", filters.hierarchy.ip_);
    settings.setValue("ShowSystem", filters.hierarchy.system_);
    settings.setValue("ShowPlatform", filters.hierarchy.platform_);
    settings.endGroup();
    settings.beginGroup("Firmness");
    settings.setValue("ShowTemplates", filters.firmness.templates_);
    settings.setValue("ShowMutable", filters.firmness.mutable_);
    settings.setValue("ShowFixed", filters.firmness.fixed_);
    settings.endGroup(); // Firmness
    settings.endGroup(); // LibraryFilters
}

//-----------------------------------------------------------------------------
// Function: VLNVDialer::refreshLibrary()
//-----------------------------------------------------------------------------
void VLNVDialer::refreshLibrary()
{
    dialer_.refreshVendors();
}

//-----------------------------------------------------------------------------
// Function: vlnvdialer::onHandleTagFilterChange()
//-----------------------------------------------------------------------------
void VLNVDialer::onHandleTagFilterChange()
{
    QVector<AL_IPXACTModels::TagData> filteredTags = tagFilter_->getTags();
    emit tagFiltersChanged(filteredTags);
}

//-----------------------------------------------------------------------------
// Function: VLNVDialer::onHideShowClick()
//-----------------------------------------------------------------------------
void VLNVDialer::onHideShowClick()
{
	hideFilters_ = !hideFilters_;

    filters_.setHidden(hideFilters_);
    dialer_.setHidden(hideFilters_);
    tagGroup_.setHidden(hideFilters_);

    if (hideFilters_)
    {
        hideButton_.setToolTip(tr("Show filters"));
    }
    else
    {
        hideButton_.setToolTip(tr("Hide filters"));
    }

    QSettings settings;
    settings.setValue("FilterWidget/Hidden", hideFilters_);
}

//-----------------------------------------------------------------------------
// Function: VLNVDialer::onSelectAll()
//-----------------------------------------------------------------------------
void VLNVDialer::onSelectAll()
{
    allSelected_ = !allSelected_;
    if (allSelected_)
    {
        selectAllButton_.setToolTip("Clear all");
        selectAllButton_.setIcon(QIcon(":/resources/Res/uncheck-all.png"));
    }
    else
    {
        selectAllButton_.setToolTip("Select all");
        selectAllButton_.setIcon(QIcon(":/resources/Res/check-all.png"));
    }

    filters_.selectAll(allSelected_);
}

//-----------------------------------------------------------------------------
// Function: VLNVDialer::setupLayout()
//-----------------------------------------------------------------------------
void VLNVDialer::setupLayout()
{
    QVBoxLayout* tagGroupLayout(new QVBoxLayout());
    tagGroupLayout->addWidget(tagFilter_);

    tagGroup_.setLayout(tagGroupLayout);

    QGridLayout* layout = new QGridLayout(this);
    layout->addWidget(new QLabel(tr("Library Filters"), this), 0, 0, 1, 1, Qt::AlignLeft);
    layout->addWidget(&hideButton_, 0, 1, 1, 1, Qt::AlignRight);
    layout->addWidget(&selectAllButton_, 0, 2, 1, 1, Qt::AlignRight);
    layout->addWidget(&dialer_, 1, 0, 1, 3);
    layout->addWidget(&filters_, 2, 0, 1, 3);
    layout->addWidget(&tagGroup_, 3, 0, 1, 3);

    layout->setColumnStretch(0, 1);
    layout->setSpacing(0);
    layout->setContentsMargins(4, 4, 4, 4);
}

}; // end of 'namespace AL_UI'
