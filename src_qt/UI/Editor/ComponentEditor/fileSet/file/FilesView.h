//-----------------------------------------------------------------------------
// File: FilesView.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 4.6.2012
//
// Description:
// The view to display the files contained in a file set.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/Views/EditableTableView/EditableTableView.h>

namespace AL_UI
{

	//-----------------------------------------------------------------------------
	//! The view to display the files contained in a file set.
	//-----------------------------------------------------------------------------
	class FilesView : public AL_UI_BASE::EditableTableView
	{
		Q_OBJECT

	public:

		/*!
		 *  The constructor.
		 * 
		 *      @param [in] handler     Pointer to the instance that manages the library.
		 *      @param [in] component   Pointer to the component being edited.
		 *      @param [in] parent      Pointer to the owner of this view.
		 */
		FilesView(AL_KactusAPI::LibraryInterface* handler, QSharedPointer<AL_IPXACTModels::Component> component, QWidget *parent);
	
		//! The destructor.
		virtual ~FilesView();

	signals:

		//! Emitted when a new file should be added by file browsing.
		void addItemByBrowsing();

	protected:

		//! Handler for context menu events.
		void contextMenuEvent(QContextMenuEvent* event) override;

	private:
	
		//! No copying. No assignment.
		FilesView(const FilesView& other);
		FilesView& operator=(const FilesView& other);

		//! The instance that manages the library.
		AL_KactusAPI::LibraryInterface* handler_;

		//! The component being edited.
		QSharedPointer<AL_IPXACTModels::Component> component_;

		//! Action for adding new files by browsing.
		QAction* addByBrowsingAction_;
	};

}; // end of 'namespace AL_UI'

