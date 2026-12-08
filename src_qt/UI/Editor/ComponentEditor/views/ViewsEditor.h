//-----------------------------------------------------------------------------
// File: ViewsEditor.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 12.06.2012
//
// Description:
// The editor to add/remove/edit views of a component.
//-----------------------------------------------------------------------------
#pragma once

#include "ViewsModel.h"
#include <UI/Views/EditableTableView/EditableTableView.h>
#include <UI/Editor/ComponentEditor/ItemEditor.h>

namespace AL_UI
{
	//-----------------------------------------------------------------------------
	//! The editor to add/remove/edit views of a component.
	//-----------------------------------------------------------------------------
	class ViewsEditor : public ItemEditor
	{
		Q_OBJECT

	public:

		/*!
		 *  The constructor.
		 *
		 *      @param [in] component       Pointer to the component being edited.
		 *      @param [in] handler         Pointer to the instance managing the library.
		 *      @param [in] viewValidator   The validator used for views.
		 *      @param [in] parent          Pointer to the parent of this editor.
		 */
		ViewsEditor(QSharedPointer<AL_IPXACTModels::Component> component, AL_KactusAPI::LibraryInterface* handler,
			QSharedPointer<AL_KactusAPI::Validator::ViewValidator> viewValidator, QWidget* parent = 0);
	
		//! The destructor.
		virtual ~ViewsEditor();

		/*!
		 *  Reload the information from the model to the editor.
		 */
		virtual void refresh();

	protected:

		//! Handler for widget's show event.
		virtual void showEvent(QShowEvent* event);

	private:

		//! No copying.
		ViewsEditor(const ViewsEditor& other);

		//! No assignment.
		ViewsEditor& operator=(const ViewsEditor& other);

		//! The view to display the view info.
		AL_UI_BASE::EditableTableView view_;

		//! The proxy that does the sorting.
		QSortFilterProxyModel proxy_;

		//! The model to manage the views summary.
		ViewsModel model_;

	public slots:

		// Changed: 14.10.2026 — Renamed from onItemChanged to match the slot prefix rule.
		//! Called to update the view sorting when the model changes.
		virtual void slotItemChanged();
	};

}; // end of 'namespace AL_UI'


