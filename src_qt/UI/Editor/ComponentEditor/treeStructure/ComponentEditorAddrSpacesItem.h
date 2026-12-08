//-----------------------------------------------------------------------------
// File: ComponentEditorAddrSpacesItem.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 09.05.2012
//
// Description:
// The Address spaces-item in the component editor navigation tree.
//-----------------------------------------------------------------------------

#pragma once

#include <Global/BuildOptions.h>
#include "ComponentEditorItem.h"

#include <KactusAPI/LibraryInterface.h>
#include <KactusAPI/ParameterFinder.h>


namespace AL_UI
{

	//-----------------------------------------------------------------------------
	//! The Address spaces-item in the component editor navigation tree.
	//-----------------------------------------------------------------------------
	class ComponentEditorAddrSpacesItem : public ComponentEditorItem
	{
		Q_OBJECT

	public:

		/*!
		 *  The constructor.
		 *
		 *      @param [in] model                   The model that owns the items.
		 *      @param [in] libHandler              The instance that manages the library.
		 *      @param [in] component               The component being edited.
		 *      @param [in] referenceCounter        The instance for counting references to parameters.
		 *      @param [in] parameterFinder         The parameter finder.
		 *      @param [in] expressionFormatter     The expression formatter.
		 *      @param [in] expressionParser        The expression parser to use.
		 *      @param [in] parent                  The parent item.
		 */
		ComponentEditorAddrSpacesItem(ComponentEditorTreeModel* model,
			AL_KactusAPI::LibraryInterface* libHandler,
			QSharedPointer<AL_IPXACTModels::Component> component,
			QSharedPointer<ReferenceCounter> referenceCounter,
			QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
			QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
			QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
			ComponentEditorItem* parent);

		//! The destructor.
		virtual ~ComponentEditorAddrSpacesItem();

		/*!
		 *  Get the font to be used for text of this item.
		 *
		 *      @return QFont instance that defines the font to be used.
		 */
		virtual QFont getFont() const;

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
		 *  Get pointer to the editor of this item.
		 *
		 *      @return The editor to use for this item.
		 */
		virtual ItemEditor* editor();

		/*!
		 *  Add a new child to the item.
		 * 
		 *      @param [in] index The index to add the child into.
		 */
		virtual void createChild(int index);

	private slots:

		/*!
		 *  Emitted when address unit bits change on an address space.
		 *
		 *      @param [in] spaceIndex  Index of the address space being changed.
		 */
		void addressUnitBitsChangedInRow(int spaceIndex);

	private:

		//! No copying.
		ComponentEditorAddrSpacesItem(const ComponentEditorAddrSpacesItem& other);
		ComponentEditorAddrSpacesItem& operator=(const ComponentEditorAddrSpacesItem& other);

		/*!
		 *  Create the necessary validators for address spaces.
		 */
		void createAddressSpaceValidator();

		/*!
		 *  Create the interface for address blocks.
		 */
		void createAddressBlockInterface();

		/*!
		 *  Create interface for accessing bus interfaces.
		 *
		 *      @param [in] parameterValidator  Validator for parameters.
		 *
		 *      @return Interface for accessing bus interfaces.
		 */
		AL_KactusAPI::BusInterfaceInterface* createInterfaceForBus(QSharedPointer<AL_KactusAPI::Validator::ParameterValidator> parameterValidator);

		//-----------------------------------------------------------------------------
		// Data.
		//-----------------------------------------------------------------------------

		//! The address spaces being edited.
		QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::AddressSpace> > > addressSpaces_;

		//! The expression parser to use.
		QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser_;

		//! The current address space validator.
		QSharedPointer<AL_KactusAPI::Validator::AddressSpaceValidator> spaceValidator_;

		//! Interface for address blocks.
		AL_KactusAPI::AddressBlockInterface* blockInterface_;
	};

}; // end of 'namespace AL_UI'

