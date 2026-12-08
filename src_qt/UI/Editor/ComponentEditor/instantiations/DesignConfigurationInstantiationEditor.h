//-----------------------------------------------------------------------------
// File: AL_IPXACTModels::DesignConfigurationInstantiationEditor.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 26.01.2016
//
// Description:
// Editor for design configuration instantiations.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>

#include <UI/Editor/ComponentEditor/ParameterItemEditor.h>
#include <UI/Widgets/ParameterGroupBox/ParameterGroupBox.h>





namespace AL_UI
{
    class VLNVEditor;
    class NameGroupEditor;
    class InstantiationConfigurableElementEditor;

    //-----------------------------------------------------------------------------
    //! Editor for design configuration instantiations.
    //-----------------------------------------------------------------------------
    class DesignConfigurationInstantiationEditor : public ParameterItemEditor
    {
        Q_OBJECT

    public:
        /*!
         *  Constructor.
         *
         *      @param [in] component               The component being edited.
         *      @param [in] instantiation	        The instantiation being edited.	
         *      @param [in] libHandler              The available IP-XACT library.
         *      @param [in] parameterFinder         Pointer to the parameter finder.
         *      @param [in] expressionFormatter     Pointer to the expression formatter.
         *      @param [in] parent                  The parent widget.
         */
	    DesignConfigurationInstantiationEditor(QSharedPointer<AL_IPXACTModels::Component> component, 
            QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation> instantiation,
            QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
            QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
		    AL_KactusAPI::LibraryInterface* libHandler,
            QWidget* parent);
    
        // Disable copying.
        DesignConfigurationInstantiationEditor(DesignConfigurationInstantiationEditor const& rhs) = delete;
        DesignConfigurationInstantiationEditor& operator=(DesignConfigurationInstantiationEditor const& rhs) = delete;

        //! Destructor.
        virtual ~DesignConfigurationInstantiationEditor() = default;

	    //! Reload the information from the model to the editor.
	    virtual void refresh() override;

    protected:

	    //! Handler for widget's show event.
	    virtual void showEvent(QShowEvent* event) override;

    private slots:

	    //! Handler for changes in design configuration reference.
	    void onHierRefChange();

    private:

        //! Setup the layout.
        void setupLayout();

        /*!
         *  Setup the design configuration parameters as configurable element values.
         */
        void setupParametersAsConfigurableElements();

        /*!
         *  Create configurable element editor.
         *
         *      @param [in] parameterFinder     The component parameter finder.
         */
        void createConfigurableElementEditor(QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The design configuration instantiation being edited.
        QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation> instantiation_;

        //! Editor to set the name, display name and description of the design configuration instantiation.
        NameGroupEditor* nameGroupEditor_;

        //! VLNV editor for the design configuration reference.
        VLNVEditor* designConfigurationEditor_;

        //! Contains the parameters editor.
        ParameterGroupBox parameters_;

        //! Contains the configurable element values editor.
        InstantiationConfigurableElementEditor* elementEditor_;

        //! Parameter finder for the referenced design configuration.
        QSharedPointer<AL_KactusAPI::ListParameterFinder> designConfigurationParameterFinder_;
    };

    //-----------------------------------------------------------------------------

}; // end of 'namespace AL_UI'


