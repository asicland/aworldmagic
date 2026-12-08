#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: HierarchyGroup.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Antti Kamppi
// Date: 11.07.2011
//
// Description:
// Contains the check boxes to set the hierarchy options for VLNVDialer.
//-----------------------------------------------------------------------------

#include "HierarchyGroup.h"



#include <UI/Widgets/tagEditor/FlowLayout.h>

namespace AL_UI
{

//-----------------------------------------------------------------------------
// Function: HierarchyGroup::HierarchyGroup()
// Changed: 26.11.2026 — Add System/Platform filter buttons (default checked).
//-----------------------------------------------------------------------------
HierarchyGroup::HierarchyGroup(QWidget *parent):
	FilterGroup(tr("Product Hierarchy"), parent),
flatBox_(QIcon(":resources/Res/square.png"), QString(), this),
productBox_(QIcon(":resources/Res/box.png"), QString(), this),
boardBox_(QIcon(":resources/Res/circuit.png"), QString(), this),
chipBox_(QIcon(":resources/Res/chip.png"), QString(), this),
socBox_(QIcon(":resources/Res/soc.png"), QString(), this),
ipBox_(QIcon(":resources/Res/capacitor.png"), QString(), this),
systemBox_(QIcon(":resources/Res/box.png"), QString(), this),
platformBox_(QIcon(":resources/Res/circuit.png"), QString(), this),
options_()
{
    setupButton(&flatBox_, tr("Flat"));
    setupButton(&productBox_, tr("Product"));
    setupButton(&boardBox_, tr("Board"));
    setupButton(&chipBox_, tr("Chip"));
    setupButton(&socBox_, tr("SoC"));
	setupButton(&ipBox_, tr("IP"));
	setupButton(&systemBox_, tr("System"));
	setupButton(&platformBox_, tr("Platform"));

	auto layout = new FlowLayout(this, 2, 1, 1);
	layout->addWidget(&systemBox_);
	layout->addWidget(&productBox_);
	layout->addWidget(&boardBox_);
	layout->addWidget(&chipBox_);
	layout->addWidget(&socBox_);
    layout->addWidget(&ipBox_);
	layout->addWidget(&platformBox_);
    layout->addWidget(&flatBox_);

	flatBox_.setChecked(true);
	productBox_.setChecked(true);
	boardBox_.setChecked(true);
	chipBox_.setChecked(true);
	socBox_.setChecked(true);
	ipBox_.setChecked(true);
	systemBox_.setChecked(true);
	platformBox_.setChecked(true);

	connect(&flatBox_, SIGNAL(clicked(bool)), this, SLOT(onFlatChange(bool)), Qt::UniqueConnection);
	connect(&productBox_, SIGNAL(clicked(bool)), this, SLOT(onProductChange(bool)), Qt::UniqueConnection);
	connect(&boardBox_, SIGNAL(clicked(bool)), this, SLOT(onBoardChange(bool)), Qt::UniqueConnection);
	connect(&chipBox_, SIGNAL(clicked(bool)), this, SLOT(onChipChange(bool)), Qt::UniqueConnection);
	connect(&socBox_, SIGNAL(clicked(bool)), this, SLOT(onSocChange(bool)), Qt::UniqueConnection);
	connect(&ipBox_, SIGNAL(clicked(bool)),	this, SLOT(onIpChange(bool)), Qt::UniqueConnection);
	connect(&systemBox_, SIGNAL(clicked(bool)), this, SLOT(slotSystemChange(bool)), Qt::UniqueConnection);
	connect(&platformBox_, SIGNAL(clicked(bool)), this, SLOT(slotPlatformChange(bool)), Qt::UniqueConnection);
}

//-----------------------------------------------------------------------------
// Function: HierarchyGroup::setHierarchy()
// Changed: 26.11.2026 — Sync System/Platform checkboxes from HierarchyOptions.
//-----------------------------------------------------------------------------
void HierarchyGroup::setHierarchy(AL_KactusAPI::Utils::HierarchyOptions options)
{
    flatBox_.setChecked(options.flat_);
    productBox_.setChecked(options.product_);
    boardBox_.setChecked(options.board_);    
    chipBox_.setChecked(options.chip_);
    socBox_.setChecked(options.soc_);
    ipBox_.setChecked(options.ip_);
    systemBox_.setChecked(options.system_);
    platformBox_.setChecked(options.platform_);

    options_ = options;
    emit optionsChanged(options_);
}

//-----------------------------------------------------------------------------
// Function: HierarchyGroup::getHierarchy()
// Changed: 26.11.2026 — Include System/Platform checkbox state in returned options.
//-----------------------------------------------------------------------------
AL_KactusAPI::Utils::HierarchyOptions HierarchyGroup::getHierarchy() const
{
    AL_KactusAPI::Utils::HierarchyOptions options;
    options.flat_ = flatBox_.isChecked();
    options.product_ = productBox_.isChecked();
    options.board_ = boardBox_.isChecked();
    options.chip_ = chipBox_.isChecked();
    options.soc_ = socBox_.isChecked();
    options.ip_ = ipBox_.isChecked();
    options.system_ = systemBox_.isChecked();
    options.platform_ = platformBox_.isChecked();
    return options;
}

//-----------------------------------------------------------------------------
// Function: HierarchyGroup::selectAll()
// Changed: 26.11.2026 — Select/clear System and Platform with the other hierarchy filters.
//-----------------------------------------------------------------------------
void HierarchyGroup::selectAll(bool select)
{
    AL_KactusAPI::Utils::HierarchyOptions options;
    options.flat_ = select;
    options.product_ = select;
    options.board_ = select;
    options.chip_ = select;
    options.soc_ = select;
    options.ip_ = select;
    options.system_ = select;
    options.platform_ = select;

	setHierarchy(options);
}

//-----------------------------------------------------------------------------
// Function: HierarchyGroup::onFlatChange()
//-----------------------------------------------------------------------------
void HierarchyGroup::onFlatChange(bool checked)
{
	options_.flat_ = checked;
	emit optionsChanged(options_);
}

//-----------------------------------------------------------------------------
// Function: HierarchyGroup::onProductChange()
//-----------------------------------------------------------------------------
void HierarchyGroup::onProductChange(bool checked)
{
	options_.product_ = checked;
	emit optionsChanged(options_);
}

//-----------------------------------------------------------------------------
// Function: HierarchyGroup::onBoardChange()
//-----------------------------------------------------------------------------
void HierarchyGroup::onBoardChange(bool checked)
{
	options_.board_ = checked;
	emit optionsChanged(options_);
}

//-----------------------------------------------------------------------------
// Function: HierarchyGroup::onChipChange()
//-----------------------------------------------------------------------------
void HierarchyGroup::onChipChange(bool checked)
{
	options_.chip_ = checked;
	emit optionsChanged(options_);
}

//-----------------------------------------------------------------------------
// Function: HierarchyGroup::onSocChange()
//-----------------------------------------------------------------------------
void HierarchyGroup::onSocChange(bool checked)
{
	options_.soc_ = checked;
	emit optionsChanged(options_);
}

//-----------------------------------------------------------------------------
// Function: HierarchyGroup::onIpChange()
//-----------------------------------------------------------------------------
void HierarchyGroup::onIpChange(bool checked)
{
	options_.ip_ = checked;
	emit optionsChanged(options_);
}

//-----------------------------------------------------------------------------
// Function: HierarchyGroup::slotSystemChange()
// Date: 26.11.2026
// Updates hierarchy_.system_ when the System filter button is toggled.
//-----------------------------------------------------------------------------
void HierarchyGroup::slotSystemChange(bool checked)
{
	options_.system_ = checked;
	emit optionsChanged(options_);
}

//-----------------------------------------------------------------------------
// Function: HierarchyGroup::slotPlatformChange()
// Date: 26.11.2026
// Updates hierarchy_.platform_ when the Platform filter button is toggled.
//-----------------------------------------------------------------------------
void HierarchyGroup::slotPlatformChange(bool checked)
{
	options_.platform_ = checked;
	emit optionsChanged(options_);
}

}; // end of 'namespace AL_UI'
