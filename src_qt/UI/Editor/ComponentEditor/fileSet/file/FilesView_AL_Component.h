#pragma once

#include "FilesView.h"

namespace AL_UI
{

	//-----------------------------------------------------------------------------
	//! The view to display the files contained in a file set.
	//-----------------------------------------------------------------------------
	class FilesView_AL_Component : public FilesView
	{
		Q_OBJECT

	private:
		QAction* _CopyAndAddBrowsingAction;

	public:

		/*!
		 *  The constructor.
		 *
		 *      @param [in] handler     Pointer to the instance that manages the library.
		 *      @param [in] component   Pointer to the component being edited.
		 *      @param [in] parent      Pointer to the owner of this view.
		 */
		FilesView_AL_Component(AL_KactusAPI::LibraryInterface* handler, QSharedPointer<AL_IPXACTModels::Component> component, QWidget* parent);

		//! The destructor.
		virtual ~FilesView_AL_Component();

	protected:

		//! Handler for context menu events.
		void contextMenuEvent(QContextMenuEvent* event) override final;

	signals:
		//! Emitted when a new file should be added by file browsing.
		void singalCopyAndAddItemByBrowsing();

	};

}; // end of 'namespace AL_UI'


