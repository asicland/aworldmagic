/* 
 *  	Created on: 9.5.2012
 *      Author: Antti Kamppi
 * 		filename: ComponentEditorModelParamsItem.h
 *		Project: Kactus 2
 */

#pragma once

#include <Global/BuildOptions.h>
#include "ComponentEditorItem.h"

//#include <IPXACTModels/modelparameter.h>

#include <KactusAPI/LibraryInterface.h>
#include <KactusAPI/ParameterFinder.h>
#include <KactusAPI/ExpressionFormatter.h>

namespace AL_UI
{

	/*! \brief The Model parameters-item in the component editor navigation tree.
	 *
	 */
	class ComponentEditorModelParamsItem : public ComponentEditorItem {
		Q_OBJECT

	public:

		/*!
		 *  The constructor.
		 *
		 *      @param [in] model                   Pointer to the model that owns the items.
		 *      @param [in] libHandler              Pointer to the instance that manages the library.
		 *      @param [in] component               Pointer to the component being edited.
		 *      @param [in] refCounter              Pointer to the reference counter.
		 *      @param [in] parameterFinder         Pointer to the parameter finder.
		 *      @param [in] expressionFormatter     Pointer to the expression formatter.
		 *      @param [in] parent                  Pointer to the parent item.
		 */
		ComponentEditorModelParamsItem(ComponentEditorTreeModel* model,
			AL_KactusAPI::LibraryInterface* libHandler,
			QSharedPointer<Component> component,
			QSharedPointer<ReferenceCounter> refCounter,
			QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
			QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
			ComponentEditorItem* parent);

		//! \brief The destructor
		virtual ~ComponentEditorModelParamsItem();

		/*! \brief Get the font to be used for text of this item.
		*
		* The font is bold, if model parameters exist, otherwise not bold.
		*
		* \return QFont instance that defines the font to be used.
		*/
		virtual QFont getFont() const;

		/*! \brief Get the tool tip for the item.
		 * 
		 * \return The text for the tool tip to print to user.
		*/
		virtual QString getTooltip() const;

		/*! \brief Get the text to be displayed to user in the tree for this item.
		 *
		 * \return QString Contains the text to display.
		*/
		virtual QString text() const;

		/*! \brief Check the validity of this item and sub items.
		 *
		 * \return bool True if item is in valid state.
		*/
		virtual bool isValid() const;

		/*! \brief Get pointer to the editor of this item.
		 *
		 * \return Pointer to the editor to use for this item.
		*/
		virtual ItemEditor* editor();

	private:
		//! \brief No copying
		ComponentEditorModelParamsItem(const ComponentEditorModelParamsItem& other);

		//! \brief No assignment
		ComponentEditorModelParamsItem& operator=(const ComponentEditorModelParamsItem& other);

		//! \brief The map that contains the model parameters.
		QSharedPointer<QList<QSharedPointer<ModelParameter> > > modelParams_;
	};

}; // end of 'namespace AL_UI'

