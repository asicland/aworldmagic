//-----------------------------------------------------------------------------
// File: InstantiationsItem.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 25.01.2016
//
// Description:
// The item for one component instantiation in the component editor's navigation tree.
//-----------------------------------------------------------------------------

#pragma once



#include <UI/Editor/ComponentEditor/treeStructure/ParameterizableItem.h>







namespace AL_UI
{
    //-----------------------------------------------------------------------------
    //! The item for one component instantiation in the component editor's navigation tree.
    //-----------------------------------------------------------------------------
    class SingleComponentInstantiationItem : public ParameterizableItem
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
	 *      @param [in] parent                  The parent item.
	 */
	SingleComponentInstantiationItem(ComponentEditorTreeModel* model,
        AL_KactusAPI::LibraryInterface* libHandler,
        QSharedPointer<AL_IPXACTModels::Component> component,
        QSharedPointer<AL_IPXACTModels::ComponentInstantiation> instantiation,
        QSharedPointer<AL_KactusAPI::Validator::InstantiationsValidator> validator,
        QSharedPointer<ReferenceCounter> referenceCounter,
        QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
        QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
        QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
        AL_KactusAPI::ComponentInstantiationInterface* instantiationInterface,
        ComponentEditorItem* parent);

	//! The destructor.
	virtual ~SingleComponentInstantiationItem();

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

    //! Checks if the item represented by the item is valid.
    virtual bool isValid() const;

	/*!
     *  Get The editor of this item.
	 *
	 *      @return The editor to use for this item.
	 */
	virtual ItemEditor* editor();

private:

	//! No copying.
	SingleComponentInstantiationItem(const SingleComponentInstantiationItem& other);
	SingleComponentInstantiationItem& operator=(const SingleComponentInstantiationItem& other);

    //! The component instantiation represented by this item.
    QSharedPointer<AL_IPXACTModels::ComponentInstantiation> instantiation_;

    //! Validator for component instantiations.
    QSharedPointer<AL_KactusAPI::Validator::InstantiationsValidator> validator_;

    //! The used expression parser.
    QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser_;

    //! Interface for accessing component instantiations.
    AL_KactusAPI::ComponentInstantiationInterface* instantiationInterface_;
    };

}; // end of 'namespace AL_UI'

