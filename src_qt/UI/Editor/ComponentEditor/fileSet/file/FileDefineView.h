/* 
 *
 *  Created on: 15.2.2011
 *      Author: Antti Kamppi
 * 		filename: FileDefineView.h
 */

//-----------------------------------------------------------------------------
// File: FileDefineView.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 17.11.2015
//
// Description:
// <Short description of the class/file contents>
//-----------------------------------------------------------------------------

#pragma once



namespace AL_UI
{

	/*! \brief Table view to display the define-elements for the file.
	 *
	 */
	class FileDefineView : public QTableView{
		Q_OBJECT

	public:

		/*! \brief The constructor
		 *
		 * \param parent The owner of this widget.
		 *
		*/
		FileDefineView(QWidget* parent);

		//! \brief The destructor
		virtual ~FileDefineView();

	private:

		//! \brief No copying
		FileDefineView(const FileDefineView& other);

		//! No assignment
		FileDefineView& operator=(const FileDefineView& other);
	
	};

}; // end of 'namespace AL_UI'

