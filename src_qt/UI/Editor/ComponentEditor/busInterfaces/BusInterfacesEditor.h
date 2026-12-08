#pragma once

//-----------------------------------------------------------------------------
// File: BusInterfacesEditor.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 15.06.2012
//
// Description:
// Editor to add/remove/edit the bus interfaces of a component.
//-----------------------------------------------------------------------------

#include <UI/BuildOptionsH.h>

#include <UI/Views/EditableTableView/EditableTableView.h>
#include <UI/Editor/ComponentEditor/ItemEditor.h>

#include "BusInterfacesModel.h"
#include "BusInterfaceView_AL.h"
#include "BusInterfacesFilter_AL.h"

namespace AL_UI
{

	//-----------------------------------------------------------------------------
	//! Editor to add/remove/edit the bus interfaces of a component.
	//-----------------------------------------------------------------------------
	class BusInterfacesEditor : public ItemEditor
	{
		Q_OBJECT

	public:

		//! The width of the name column
		static const int NAME_COLUMN_WIDTH = 100;

		//! The width of the bus definition column.
		static const int BUS_COLUMN_WIDTH = 200;

		//! The width of the abs def column.
		static const int ABS_COLUMN_WIDTH = 200;

		//! The width of the interface mode column.
		static const int IF_MODE_COLUMN_WIDTH = 100;

		/*!
		 *  The constructor.
		 *
		 *      @param [in] handler             The instance that manages the library.
		 *      @param [in] component           The component being edited.
		 *      @param [in] busInterface        Interface for accessing bus interfaces.
		 *      @param [in] parameterFinder     The parameter finder.
		 *      @param [in] parent              The owner of this editor.
		 *      @param [in] referenceLibrary    Library for AbsDef drop checks. Null uses handler.
		 *
		 * Changed: 18.10.2026 — referenceLibrary selects Global or Project Library for AbsDef drops.
		 */
		BusInterfacesEditor(AL_KactusAPI::LibraryInterface* handler,
			QSharedPointer<AL_IPXACTModels::Component> component,
			AL_KactusAPI::BusInterfaceInterface* busInterface,
			QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
			QWidget* parent = 0,
			AL_KactusAPI::LibraryInterface* referenceLibrary = nullptr);
	
		/*!
		 *  The destructor.
		 */
		virtual ~BusInterfacesEditor() = default;

		/*!
		 *  Reload the information from the model to the editor.
		 */
		virtual void refresh();

	protected:

		/*!
		 *  Handler for widget's show event.
		 */
		virtual void showEvent(QShowEvent* event);

	private:

		//! No copying
		BusInterfacesEditor(const BusInterfacesEditor& other);
		BusInterfacesEditor& operator=(const BusInterfacesEditor& other);

		//-----------------------------------------------------------------------------
		// Data.
		//-----------------------------------------------------------------------------

		//! The view that displays the summary of the bus interfaces.
#ifdef __AL_AWM_MODIFY__
		BusInterfaceView_AL view_;
#else
		AL_UI_BASE::EditableTableView view_;
#endif

		//! The model that does the sorting of items.
#ifdef __AL_AWM_MODIFY__
		BusInterfacesFilter_AL proxy_;
#else
		QSortFilterProxyModel proxy_;
#endif

		//! The model that manages the bus interfaces being displayed.
		BusInterfacesModel model_;
	};

}; // end of 'namespace AL_UI'
