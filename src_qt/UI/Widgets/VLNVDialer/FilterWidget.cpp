#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: FilterWidget.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Antti Kamppi
// Date: 11.07.2011
//
// Description:
// Contains the widgets to set the filter options for VLNVDialer.
//-----------------------------------------------------------------------------

#include "FilterWidget.h"



namespace AL_UI
{

//-----------------------------------------------------------------------------
// Function: FilterWidget::FilterWidget()
//-----------------------------------------------------------------------------
FilterWidget::FilterWidget(QWidget *parent):
QWidget(parent),
firmness_(this),
implementation_(this),
type_(this),
hierarchy_(this)
{
    QString uncheckedText =
        "QCheckBox::indicator:unchecked {image: url(:resources/Res/traffic-light_gray.png);}";
    QString checkedText =
        "QCheckBox::indicator:checked {image: url(:resources/Res/traffic-light_green.png);}";
    QString styleText = uncheckedText + checkedText;

    setStyleSheet(styleText);

	QVBoxLayout* layout = new QVBoxLayout(this);
	layout->addWidget(&type_);
	layout->addWidget(&implementation_);
	layout->addWidget(&hierarchy_);
	layout->addWidget(&firmness_);
	layout->addStretch();
	layout->setSpacing(0);
	layout->setContentsMargins(0, 0, 0, 0);

	connect(&firmness_, SIGNAL(optionsChanged(const AL_KactusAPI::Utils::FirmnessOptions&)),
		this, SIGNAL(firmnessChanged(const AL_KactusAPI::Utils::FirmnessOptions&)), Qt::UniqueConnection);
	connect(&implementation_, SIGNAL(optionsChanged(const AL_KactusAPI::Utils::ImplementationOptions&)),
		this, SIGNAL(implementationChanged(const AL_KactusAPI::Utils::ImplementationOptions&)), Qt::UniqueConnection);
	connect(&type_, SIGNAL(optionsChanged(const AL_KactusAPI::Utils::TypeOptions&)),
		this, SIGNAL(typeChanged(const AL_KactusAPI::Utils::TypeOptions&)), Qt::UniqueConnection);
	connect(&hierarchy_, SIGNAL(optionsChanged(const AL_KactusAPI::Utils::HierarchyOptions&)),
		this, SIGNAL(hierarchyChanged(const AL_KactusAPI::Utils::HierarchyOptions&)), Qt::UniqueConnection);
}

//-----------------------------------------------------------------------------
// Function: FilterWidget::~FilterWidget()
//-----------------------------------------------------------------------------
FilterWidget::~FilterWidget()
{
}

//-----------------------------------------------------------------------------
// Function: FilterWidget::setFilters()
//-----------------------------------------------------------------------------
void FilterWidget::setFilters(AL_KactusAPI::Utils::FilterOptions options)
{
    blockSignals(true);
    type_.setTypes(options.type);  
    implementation_.setImplementation(options.implementation);  
    hierarchy_.setHierarchy(options.hierarchy);  
    firmness_.setFirmness(options.firmness);    
    blockSignals(false);

    emit optionsChanged(options);
}

//-----------------------------------------------------------------------------
// Function: FilterWidget::getFilters()
//-----------------------------------------------------------------------------
AL_KactusAPI::Utils::FilterOptions FilterWidget::getFilters() const
{
    AL_KactusAPI::Utils::FilterOptions options;
    options.type = type_.getTypes();
    options.implementation = implementation_.getImplementation();
    options.hierarchy = hierarchy_.getHierarchy();
    options.firmness = firmness_.getFirmness();
    return options;
}

//-----------------------------------------------------------------------------
// Function: FilterWidget::selectAll()
//-----------------------------------------------------------------------------
void FilterWidget::selectAll(bool select)
{
    type_.selectAll(select);
    implementation_.selectAll(select);
    hierarchy_.selectAll(select);
    firmness_.selectAll(select);
}

}; // end of 'namespace AL_UI'
