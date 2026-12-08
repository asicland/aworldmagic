//-----------------------------------------------------------------------------
// File: SingleIndirectInterfaceItem.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: 
// Date: 
//
// Description:
// The item for single bus interface in the component editor's navigation tree.
//-----------------------------------------------------------------------------

#pragma once

#include <Global/BuildOptions.h>
#include <UI/Editor/ComponentEditor/treeStructure/ParameterizableItem.h>

#include <KactusAPI/LibraryInterface.h>
#include <KactusAPI/ParameterFinder.h>
#include <KactusAPI/ExpressionFormatter.h>


class IndirectInterface;
class IndirectInterfaceValidator;
class ExpressionParser;
class BusInterfaceInterface;

namespace AL_UI
{
    //-----------------------------------------------------------------------------
    //! The item for single bus interface in the component editor's navigation tree.
    //-----------------------------------------------------------------------------
    class SingleIndirectInterfaceItem : public ParameterizableItem
    {
	    Q_OBJECT

public:

    /*!
	 *  The constructor.
	 *
	 *      @param [in] busif                   The bus interface being edited.
	 *      @param [in] model                   The model that owns the items.
	 *      @param [in] libHandler              The instance that manages the library.
	 *      @param [in] component               The component being edited.
	 *      @param [in] referenceCounter        The reference counter.
	 *      @param [in] parameterFinder         The parameter finder.
	 *      @param [in] expressionFormatter     The expression formatter.
	 *      @param [in] expressionParser        The expression parser.
     *      @param [in] validator               The validator for bus interfaces.
     *      @param [in] busInterface            Interface for accessing bus interfaces.
	 *      @param [in] parent                  The owner of this item.
	 *      @param [in] parentWnd               The parent window.
	 */
	SingleIndirectInterfaceItem(QSharedPointer<IndirectInterface> busif,
		ComponentEditorTreeModel* model,
		AL_KactusAPI::LibraryInterface* libHandler,
		QSharedPointer<Component> component,
        QSharedPointer<ReferenceCounter> referenceCounter,
        QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
        QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
        QSharedPointer<ExpressionParser> expressionParser,
        QSharedPointer<IndirectInterfaceValidator> validator,
        BusInterfaceInterface* busInterface,
        ComponentEditorItem* parent,
        QWidget* parentWnd);

	//! The destructor
	virtual ~SingleIndirectInterfaceItem();

	/*! Get the tool tip for the item.
	 * 
	 *      @return The text for the tool tip to print to user.
	*/
	virtual QString getTooltip() const;

	/*! Get the text to be displayed to user in the tree for this item.
	 *
	 *      @return QString Contains the text to display.
	*/
	virtual QString text() const;

	/*! Check the validity of this item and sub items.
	 *
	 *      @return bool True if item is in valid state.
	*/
	virtual bool isValid() const;

	/*! Get The editor of this item.
	 *
	 *      @return The editor to use for this item.
	*/
	virtual ItemEditor* editor();

private:
	//! No copying
	SingleIndirectInterfaceItem(const SingleIndirectInterfaceItem& other);

	//! No assignment
	SingleIndirectInterfaceItem& operator=(const SingleIndirectInterfaceItem& other);

	//! The bus interface being edited.
	QSharedPointer<IndirectInterface> indirectInterface_;

	//! The parent window.
	QWidget* parentWnd_;

    //! The expression parse used to form the results of the expressions.
    QSharedPointer<ExpressionParser> expressionParser_;

    //! The validator for indirect interfaces.
    QSharedPointer<IndirectInterfaceValidator> validator_;

    //! Interface for accessing bus interfaces.
    BusInterfaceInterface* busInterface_;
    };

}; // end of 'namespace AL_UI'

