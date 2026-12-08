#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: GroupManager.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 04.02.2011
//
// Description:
// GroupManager is a widget to manage group names within FileSet.
//-----------------------------------------------------------------------------

#include "GroupManager.h"

#include "GroupManagerDelegate.h"

#include <UI/Dialogs/comboSelector/ComboSelector.h>

namespace AL_UI
{

	//-----------------------------------------------------------------------------
	// Function: GroupManager::GroupManager()
	//-----------------------------------------------------------------------------
	GroupManager::GroupManager(QString const& title, QWidget* parent):
	ListManager(title, parent)
	{

	}

	//-----------------------------------------------------------------------------
	// Function: GroupManager::~GroupManager()
	//-----------------------------------------------------------------------------
	GroupManager::~GroupManager()
	{

	}

	//-----------------------------------------------------------------------------
	// Function: GroupManager::initialize()
	//-----------------------------------------------------------------------------
	void GroupManager::initialize(QStringList const& items)
	{
		ListManager::initialize(items);

		view_->setItemDelegate(new GroupManagerDelegate(this));
	}

}; // end of 'namespace AL_UI'