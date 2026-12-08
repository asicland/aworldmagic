//-----------------------------------------------------------------------------
// File: ParametersEditor.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 04.04.2011
//
// Description:
// The editor to add/remove/edit parameters.
//-----------------------------------------------------------------------------

#pragma once




#include <UI/Editor/ComponentEditor/ParameterItemEditor.h>
#include <UI/Editor/ComponentEditor/parameters/ParametersModel.h>






class ParameterValidator;

namespace AL_UI
{
    class ParametersView;

    //-----------------------------------------------------------------------------
    //! Editor to add/edit/remove parameters of a component.
    //-----------------------------------------------------------------------------
    class ParametersEditor : public ParameterItemEditor
    {
	    Q_OBJECT

    public:

	    /*!
	     *  The constructor.
	     *
	     *      @param [in] component               Pointer to the component being edited.
	     *      @param [in] handler                 Pointer to the instance managing the library.
         *      @param [in] validator               The validator to use for checking parameter validity.
         *      @param [in] parameterFinder         Pointer to the instance searching for parameters.
         *      @param [in] expressionParser        Expression parser for configurable elements.
	     *      @param [in] expressionFormatter     Pointer to the instance formatting the expressions.
         *      @param [in] parameterInterface      Interface for accessing parameters.
         *      @param [in] parent                  Pointer to the owner of this widget.
	     */
        ParametersEditor(QSharedPointer<AL_IPXACTModels::Component> component,
            AL_KactusAPI::LibraryInterface* handler,
            QSharedPointer<AL_KactusAPI::Validator::ParameterValidator> validator,
            QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
            QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
            QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
            AL_KactusAPI::ParametersInterface* parameterInterface,
            QWidget *parent = 0);

	    /*!
         *  The destructor.
         */
	    virtual ~ParametersEditor() = default;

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

	    //! No copying.
	    ParametersEditor(const ParametersEditor& other);

	    //! No assignment.
	    ParametersEditor& operator=(const ParametersEditor& other);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The view that displays the parameters.
        ParametersView* view_;

	    //! The model that holds the data to be displayed to the user
	    ParametersModel* model_;

        //! Interface for accessing parameters.
        AL_KactusAPI::ParametersInterface* parameterInterface_;
    };

}; // end of 'namespace AL_UI'

