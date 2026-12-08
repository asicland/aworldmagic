//-----------------------------------------------------------------------------
// File: InstantiationsItem.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 25.01.2016
//
// Description:
// The component instantiations-item in the component editor's navigation tree.
//-----------------------------------------------------------------------------
#pragma once

#include <UI/BuildOptionsH.h>
#include "ComponentEditorItem.h"

namespace AL_UI
{
	class SingleComponentInstantiationItem;

	//-----------------------------------------------------------------------------
	//! The component instantiations-item in the component editor's navigation tree.
	//-----------------------------------------------------------------------------
	class ComponentInstantiationsItem : public ComponentEditorItem
	{
		Q_OBJECT

	public:

		/*!
		 *  The constructor.
		 *
		 *      @param [in] model                   The model that owns the items.
		 *      @param [in] libHandler              The instance that manages the library.
		 *      @param [in] component               The component being edited.
		 *      @param [in] referenceCounter        The reference counter.
		 *      @param [in] parameterFinder         The parameter finder.
		 *      @param [in] expressionFormatter     The expression formatter.
		 *      @param [in] expressionParser        The used expression parser.
		 *      @param [in] instantiationInterface  Interface for accessing component instantiations.
		 *      @param [in] parent                
		 he parent item.
		 */
		ComponentInstantiationsItem(ComponentEditorTreeModel* model,
			AL_KactusAPI::LibraryInterface* libHandler,
			QSharedPointer<AL_IPXACTModels::Component> component,
			QSharedPointer<AL_KactusAPI::Validator::InstantiationsValidator> validator,
			QSharedPointer<ReferenceCounter> referenceCounter,
			QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
			QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
			QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
			AL_KactusAPI::ComponentInstantiationInterface* instantiationInterface,
			ComponentEditorItem* parent);

		//! The destructor.
		virtual ~ComponentInstantiationsItem();

		/*!
		 *  Get the tool tip for the item.
		 * 
		 *      @return The text for the tool tip to print to user.
		 */
		virtual QString getTooltip() const;

		/*!
		 *  Get the text to be displayed to user in the tree for this item.
		 *
		 *      @return QString Contains the text to display.
		 */
		virtual QString text() const;

		/*!
		 *  Get The editor of this item.
		 *
		 *      @return The editor to use for this item.
		 */
		virtual ItemEditor* editor();

		/*!
		 *  Add a new child to the item.
		 * 
		 *      @param [in] index   The index to add the child into.
		 */
		virtual void createChild(int index);

	private:

		//! No copying.
		ComponentInstantiationsItem(const ComponentInstantiationsItem& other);
		ComponentInstantiationsItem& operator=(const ComponentInstantiationsItem& other);

		//! Create a child component instantiation item.
		QSharedPointer<SingleComponentInstantiationItem> createChildItem(
			QSharedPointer<AL_IPXACTModels::ComponentInstantiation> instantiation);

		//! Validator for component instantiations.
		QSharedPointer<AL_KactusAPI::Validator::InstantiationsValidator> validator_;

		//! The used expression parser.
		QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser_;

		//! Interface for accessing component instantiations.
		AL_KactusAPI::ComponentInstantiationInterface* instantiationInterface_;
	};

}; // end of 'namespace AL_UI'


