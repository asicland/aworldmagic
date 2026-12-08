//-----------------------------------------------------------------------------
// File: AbstractionTransactionalPortsDelegate.h
//-----------------------------------------------------------------------------
// Project: AWorldMagic (AbstractionDefinitionEditorEx2)
// Author: Mikko Teuho
// Date: 06.06.2018
//
// Description:
// The delegate that provides editors for transactional port properties in Abstraction Definition.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>

#include "AbstractionPortsDelegate.h"

namespace AL_UI_ABSDEF_EDITOR
{

	//-----------------------------------------------------------------------------
	//! The delegate that provides editors for transactional port properties in Abstraction Definition.
	//-----------------------------------------------------------------------------
	// Changed: 11.09.2026 — AL_UI_EXPORT so Linux CONFIG+=plugin exports Q_OBJECT vtable.
	class AL_UI_EXPORT AbstractionTransactionalPortsDelegate : public AbstractionPortsDelegate
	{
		Q_OBJECT

	public:

		/*!
		 *  The constructor.
		 *
		 *      @param [in] libraryAccess   Interface to the library.
		 *      @param [in] parent          The owner of this instance
		 */
		AbstractionTransactionalPortsDelegate(AL_KactusAPI::LibraryInterface* libraryAccess, QObject *parent);

		/*!
		 *  The destructor.
		 */
		virtual ~AbstractionTransactionalPortsDelegate() = default;

		/*!
		 *  Create a new editor for the given item
		 *
		 *      @param [in] parent  Owner for the editor.
		 *      @param [in] option  Contains options for the editor.
		 *      @param [in] index   Model index identifying the item.
		 *
		 *      @return The editor to be used to edit the item.
		 */
		virtual QWidget* createEditor(QWidget* parent, QStyleOptionViewItem const& option, QModelIndex const& index)
			const;

		//! No copying. No assignment.
		AbstractionTransactionalPortsDelegate(const AbstractionTransactionalPortsDelegate& other) = delete;
		AbstractionTransactionalPortsDelegate& operator=(const AbstractionTransactionalPortsDelegate& other) = delete;
	};

} // namespace AL_UI_ABSDEF_EDITOR

