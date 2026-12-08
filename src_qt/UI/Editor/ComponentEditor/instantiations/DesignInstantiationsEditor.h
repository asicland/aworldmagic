//-----------------------------------------------------------------------------
// File: DesignInstantiationsEditor.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 28.01.2016
//
// Description:
// Editor for design instantiations.
//-----------------------------------------------------------------------------
#pragma once

#include "DesignInstantiationsModel.h"
#include <UI/Editor/ComponentEditor/ItemEditor.h>

namespace AL_UI_BASE
{
	class EditableTableView;
}

namespace AL_UI
{
	//-----------------------------------------------------------------------------
	//! Editor for design instantiations.
	//-----------------------------------------------------------------------------
	class DesignInstantiationsEditor : public ItemEditor
	{
		Q_OBJECT

	public:

		/*!
		 *  The constructor.
		 *
		 *      @param [in] component       The component being edited.
		 *      @param [in] handler         The instance managing the library.
		 *      @param [in] validator       The validator used for design instantiations.
		 *      @param [in] parent          The parent of this editor.
		 */
		DesignInstantiationsEditor(QSharedPointer<AL_IPXACTModels::Component> component, AL_KactusAPI::LibraryInterface* handler,
			QSharedPointer<AL_KactusAPI::Validator::InstantiationsValidator> validator, QWidget* parent = 0);
	
		//! The destructor.
		virtual ~DesignInstantiationsEditor();

		//! Reload the information from the model to the editor.
		virtual void refresh();

	protected:

		//! Handler for widget's show event.
		virtual void showEvent(QShowEvent* event);

	private:

		//! No copying.
		DesignInstantiationsEditor(const DesignInstantiationsEditor& other);
		DesignInstantiationsEditor& operator=(const DesignInstantiationsEditor& other);

		//! The view to display the view info.
		AL_UI_BASE::EditableTableView* view_;

		//! The proxy that does the sorting.
		QSortFilterProxyModel* proxy_;

		//! The model to manage the design instantiations summary.
		DesignInstantiationsModel model_;
	};

}; // end of 'namespace AL_UI'


