#include <UI/BuildOptions.h>
/* 
 *
 *  Created on: 17.2.2011
 *      Author: Antti Kamppi
 * 		filename: FileDefineView.cpp
 */

#include "FileDefineView.h"



namespace AL_UI
{

	FileDefineView::FileDefineView(QWidget *parent): QTableView(parent)
	{
		setCornerButtonEnabled(false);
		setShowGrid(true);
		setSortingEnabled(true);
		setWordWrap(true);
		setAlternatingRowColors(true);
		setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::SelectedClicked |
			QAbstractItemView::EditKeyPressed);
		horizontalHeader()->setStretchLastSection(true);
	}

	FileDefineView::~FileDefineView()
	{
	}

}; // end of 'namespace AL_UI'