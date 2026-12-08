#include <UI/BuildOptions.h>
#include <AL_Theme/Widgets/Dialogs/MetroMessageDialog.h>
/* 
 *	Created on:	24.5.2013
 *	Author:		Antti Kamppi
 *	File name:	K2EnvVariableSettingsPage.cpp
 *	Project:    Kactus2
*/

#include <UI/Delegates/LineEditDelegate/LineEditDelegate.h>

#include "K2EnvVariableSettingsPage.h"
#include "K2EnvVarModel.h"

namespace AL_UI2
{

	//-----------------------------------------------------------------------------
	// Function: K2EnvVariableSettingsPage::K2EnvVariableSettingsPage()
	//-----------------------------------------------------------------------------
	K2EnvVariableSettingsPage::K2EnvVariableSettingsPage(QSettings& settings):
	SettingsPage(settings),
		view_(new AL_UI_BASE::EditableTableView(this)),
		model_(new K2EnvVarModel(settings, this)) 
	{
		view_->setAllowImportExport(false);
		view_->setItemsDraggable(false);
		view_->setSortingEnabled(false);
		view_->setItemDelegate(new AL_UI::LineEditDelegate(this));

		view_->setModel(model_);

		QVBoxLayout* layout = new QVBoxLayout(this);    
		layout->addWidget(view_);

		// Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
		connect(view_, &AL_UI_BASE::EditableTableView::signalAddItem, model_, &K2EnvVarModel::onAddItem, Qt::UniqueConnection);
		// Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
		connect(view_, &AL_UI_BASE::EditableTableView::signalRemoveItem, model_, &K2EnvVarModel::onRemoveItem, Qt::UniqueConnection);
	}

	//-----------------------------------------------------------------------------
	// Function: K2EnvVariableSettingsPage::apply()
	//-----------------------------------------------------------------------------
	void K2EnvVariableSettingsPage::apply()
	{
		model_->apply(settings());
	}

	//-----------------------------------------------------------------------------
	// Function: K2EnvVariableSettingsPage::prevalidate()
	//-----------------------------------------------------------------------------
	bool K2EnvVariableSettingsPage::prevalidate() const
	{
		return !model_->containsEmptyVariables();
	}

	//-----------------------------------------------------------------------------
	// Function: K2EnvVariableSettingsPage::validate()
	//-----------------------------------------------------------------------------
	bool K2EnvVariableSettingsPage::validate()
	{
		if (!prevalidate())
		{
			MetroMessageDialog::ShowError(this, QCoreApplication::applicationName(),
				tr("All environment variables must have defined name."));
			return false;
		}

		return true;
	}

}; // end of 'namespace AL_UI'
