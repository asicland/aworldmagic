//-----------------------------------------------------------------------------
// File: WriteValueConstraintComboBox.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 28.08.2012
//
// Description:
// Editor for editing the enumerated values of a field.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/Editor/ComponentEditor/ItemEditor.h>






class EnumeratedValue;
class EnumeratedValueValidator;


// Changed: 02.09.2026 — Forward-declare EditableTableView in AL_UI_BASE (Linux incomplete-type error).
namespace AL_UI_BASE
{
	class EditableTableView;
}

namespace AL_UI
{
	class EnumeratedValueModel;

	//-----------------------------------------------------------------------------
	//! Editor for editing the enumerated values of a field.
	//-----------------------------------------------------------------------------
	class FieldEditor : public QGroupBox
	{
		Q_OBJECT

	public:

		/*!
		 *  The constructor.
		 *
		 *      @param [in] enumeratedValues            List of enumerated values being edited.
		 *      @param [in] enumeratedValueValidator    The validator for enumerated values.
		 *      @param [in] component                   Pointer to the component being edited.
		 *      @param [in] handler                     Pointer to the instance managing the library.
		 *      @param [in] parent                      Pointer to the parent of this editor.
		 */
		FieldEditor(QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::EnumeratedValue> > > enumeratedValues,
			QSharedPointer<AL_KactusAPI::Validator::EnumeratedValueValidator> enumeratedValueValidator, QSharedPointer<AL_IPXACTModels::Component> component,
			AL_KactusAPI::LibraryInterface* handler, QWidget* parent = 0);

		/*!
		 *  The destructor.
		 */
		virtual ~FieldEditor();

		/*!
		 *  Reload the information from the model to the editor.
		 */
		virtual void refresh();

	signals:

		/*!
		 *  Informs of changes to the component editor tree.
		 */
		void contentChanged();

	private:
	
		//! No copying
		FieldEditor(const FieldEditor& other);

		//! No assignment
		FieldEditor& operator=(const FieldEditor& other);

		// Changed: 02.09.2026 — EditableTableView lives in AL_UI_BASE (Linux incomplete-type error).
		//! The view to display the enumerated values.
		AL_UI_BASE::EditableTableView* enumView_;

		//! The proxy that does the sorting of enumerated values.
		QSortFilterProxyModel* enumProxy_;

		//! The model that manages the enumerated values.
		EnumeratedValueModel* enumModel_;
	};

}; // end of 'namespace AL_UI'

