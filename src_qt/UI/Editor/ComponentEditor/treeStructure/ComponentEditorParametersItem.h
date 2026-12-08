//-----------------------------------------------------------------------------
// File: ComponentEditorParametersItem.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 09.05.2012
//
// Description:
// The parameters-item in the component editor navigation tree.
//-----------------------------------------------------------------------------
#pragma once

#include <UI/BuildOptionsH.h>
#include <UI/Editor/ComponentEditor/treeStructure/ParameterizableItem.h>

namespace AL_UI
{
	//-----------------------------------------------------------------------------
	//! The parameters-item in the component editor navigation tree.
	//-----------------------------------------------------------------------------
	class ComponentEditorParametersItem : public ParameterizableItem
	{
		Q_OBJECT

	public:
	
		/*!
		 *  The constructor.
		 *
		 *      @param [in] model                   The model that owns the items.
		 *      @param [in] libHandler              The instance that manages the library.
		 *      @param [in] component               The component being edited.
		 *      @param [in] refCounter              The reference counter.
		 *      @param [in] parameterFinder         The parameter finder.
		 *      @param [in] expressionParser        The expression parser.
		 *      @param [in] expressionFormatter     The expression formatter.
		 *      @param [in] parent                  The parent item.
		 */
		ComponentEditorParametersItem(ComponentEditorTreeModel* model,
			AL_KactusAPI::LibraryInterface* libHandler,
			QSharedPointer<AL_IPXACTModels::Component> component,
			QSharedPointer<ReferenceCounter> refCounter,
			QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
			QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
			QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
			ComponentEditorItem* parent);

		//! The destructor.
		virtual ~ComponentEditorParametersItem() = default;

		/*!
		 *  Get the font to be used for text of this item.
		 *
		 *      @return QFont instance that defines the font to be used.
		 */
		virtual QFont getFont() const;

		/*!
		 *  @Get the tool tip for the item.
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
		 *  Check the validity of this item and sub items.
		 *
		 *      @return True if item is in valid state.
		 */
		virtual bool isValid() const;

		/*!
		 *  Get The editor of this item.
		 *
		 *      @return The editor to use for this item.
		 */
		virtual ItemEditor* editor();

	private:

		//! No copying. No assignment.
		ComponentEditorParametersItem(const ComponentEditorParametersItem& other);
		ComponentEditorParametersItem& operator=(const ComponentEditorParametersItem& other);

		//! Expression parser for parameter values.
		QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser_;

		//! Validator for parameters.
		QSharedPointer<AL_KactusAPI::Validator::ParameterValidator> validator_;

		//! Interface for parameters.
		AL_KactusAPI::ParametersInterface* parameterInterface_;
	};

}; // end of 'namespace AL_UI'


