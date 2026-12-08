/* 
 *	Created on:	4.4.2013
 *	Author:		Antti Kamppi
 *	File name:	FileTypesView.h
 *	Project:		Kactus 2
*/

#pragma once

#include <UI/BuildOptionsH.h>
#include <UI/Views/EditableTableView/EditableTableView.h>

namespace AL_UI2
{

/*! \brief A view for the file type settings in the settings dialog.
 *
 */
	class FileTypesView : public AL_UI_BASE::EditableTableView {
		Q_OBJECT

	public:

		/*! \brief The constructor.
		 *
		 * Method: 		FileTypesView
		 * Full name:	FileTypesView::FileTypesView
		 * Access:		private 
		 *
		 * \param parent Pointer to the owner of the view.
		 *
		*/
		FileTypesView(QWidget *parent);
	
		//! \brief The destructor.
		virtual ~FileTypesView() = default;

		//! \brief No copying
		FileTypesView(const FileTypesView& other) = delete;

		//! \brief No assignment
		FileTypesView& operator=(const FileTypesView& other) = delete;

	protected:

		//! \brief Handler for context menu events
		virtual void contextMenuEvent(QContextMenuEvent* event) override final;

		//! \brief Handler for key press events
		virtual void keyPressEvent(QKeyEvent* event) override final;

	};

}; // end of 'namespace AL_UI'

