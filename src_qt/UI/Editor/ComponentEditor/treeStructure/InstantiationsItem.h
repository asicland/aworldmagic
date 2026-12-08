//-----------------------------------------------------------------------------
// File: InstantiationsItem.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 25.01.2016
//
// Description:
// The Instantiations-item in the component editor's navigation tree.
//-----------------------------------------------------------------------------
#pragma once

#include <UI/BuildOptionsH.h>
#include "ComponentEditorItem.h"

namespace AL_KactusAPI
{
    class ComponentInstantiationInterface;
}

namespace AL_UI
{
    //-----------------------------------------------------------------------------
    //! The Instantiations-item in the component editor's navigation tree.
    //-----------------------------------------------------------------------------
    class InstantiationsItem : public ComponentEditorItem
    {
	    Q_OBJECT

    public:

        // Changed: 06.10.2026 — Qualify library, component, and expression types with
        // AL_KactusAPI / AL_IPXACTModels so Component Editor can construct this item.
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
	     *      @param [in] parent                  The parent item.
	     */
        InstantiationsItem(ComponentEditorTreeModel* model,
            AL_KactusAPI::LibraryInterface* libHandler,
            QSharedPointer<AL_IPXACTModels::Component> component,
            QSharedPointer<ReferenceCounter> referenceCounter,
            QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
            QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
            QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
            ComponentEditorItem* parent);

	    //! The destructor.
	    virtual ~InstantiationsItem();

	    /*!
         *  Get the tool tip for the item.
	     * 
	     *      @return The text for the tool tip to print to user.
	     */
	    virtual QString getTooltip() const;

	    /*!
         *  Get the font to be used for text of this item.
	     *
	     *      @return QFont instance that defines the font to be used.
	     */
        virtual QFont getFont() const;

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
	    InstantiationsItem(const InstantiationsItem& other);
	    InstantiationsItem& operator=(const InstantiationsItem& other);

        /*!
         *  Construct interfaces for instantiations.
         */
        void constructInterfaces();

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        // Changed: 06.10.2026 — Expression parser type is AL_KactusAPI::ExpressionParser.
        //! The used expression parser.
        QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser_;

        // Changed: 06.10.2026 — Validator lives in AL_KactusAPI::Validator, not IPXACTModels.
        //! Validator for instantiations.
        QSharedPointer<AL_KactusAPI::Validator::InstantiationsValidator> validator_;

        //! Child item for component instantiations.
        QSharedPointer<ComponentEditorItem> componentInstantiationsItem_;

        //! Child item for design configuration instantiations.
        QSharedPointer<ComponentEditorItem> designConfigurationInstantiationsItem_;

        //! Child item for design instantiations.
        QSharedPointer<ComponentEditorItem> designInstantiationsItem_;

        // Changed: 06.10.2026 — Interface type is AL_KactusAPI::ComponentInstantiationInterface.
        //! Interface for accessing component instantiations.
        AL_KactusAPI::ComponentInstantiationInterface* componentInstantiationInterface_;
    };

}; // end of 'namespace AL_UI'


