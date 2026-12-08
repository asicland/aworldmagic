//-----------------------------------------------------------------------------
// File: ComponentInstantiationEditor.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 26.10.2015
//
// Description:
// Contains the GUI items to edit the settings of a view component instance.
//-----------------------------------------------------------------------------

#pragma once

#include "FileSetRefEditor.h"
#include "ModuleParameterEditor.h"

#include <UI/Widgets/nameGroupEditor/NameGroupEditor.h>
#include <UI/Widgets/ParameterGroupBox/ParameterGroupBox.h>

#include <UI/Editor/ComponentEditor/ParameterItemEditor.h>
#include <UI/Editor/ComponentEditor/fileBuilders/FileBuildersEditor.h>







namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! Contains the GUI items to edit the general settings of non-hierarchical view.
    //-----------------------------------------------------------------------------
    class ComponentInstantiationEditor : public ParameterItemEditor
    {
	    Q_OBJECT

    public:

	    /*!
         *  The constructor.
	     *
	     *      @param [in] component               The component that contains the view.
	     *      @param [in] view                    The view being edited.
         *      @param [in] parameterFinder         Parameter finder for view parameter expressions.
         *      @param [in] parameterFinder         Finder used to identify parameters.
         *      @param [in] expressionParser        Parser used to calculate expressions.
         *      @param [in] expressionFormatter     Formatter for view parameter expressions.
         *      @param [in] instantiationInterface  Interface for accessing component instantiations.
	     *      @param [in] parent                  The owner of this widget.
	     */
	    ComponentInstantiationEditor(QSharedPointer<AL_IPXACTModels::Component> component,
            AL_KactusAPI::LibraryInterface* library,
            QSharedPointer<AL_IPXACTModels::ComponentInstantiation> componentInstantiation,
            QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
            QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
            QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
            AL_KactusAPI::ComponentInstantiationInterface* instantiationInterface,
            QWidget *parent);
	
	    /*!
         *  The destructor.
         */
	    virtual ~ComponentInstantiationEditor() = default;

	    /*!
         *  Restore the settings from the model to this editor.
         */
	    void refresh();

    protected:

	    /*!
         *  Handler for widget's show event
         */
	    virtual void showEvent(QShowEvent* event);

    private slots:

	    /*!
         *  Handler for changes in language setting.
         */
	    void onLanguageChange();

        /*!
         *  Handler for changes in library setting.
         */
        void onLibraryChange();

        /*!
         *  Handler for changes in package setting.
         */
        void onPackageChange();

	    /*!
         *  Handler for changes in model name.
         */
	    void onModelNameChange();

        /*!
         *  Handler for changes in package setting.
         */
        void onArchitectureChange();

        /*!
         *  Handler for changes in package setting.
         */
        void onConfigurationChange();

	    /*!
         *  Handler for changes in file set references.
         */
	    void onFileSetRefChange();

    private:
	
	    //! No copying.	No assignment. No regret.
	    ComponentInstantiationEditor(const ComponentInstantiationEditor& other);
	    ComponentInstantiationEditor& operator=(const ComponentInstantiationEditor& other);

        //! Sets the widget layout.
        void setupLayout();

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

	    //! Pointer to the component being edited.
	    QSharedPointer<AL_IPXACTModels::Component> component_;

        //! Editor for component instantiation name group.
        NameGroupEditor nameGroupEditor_;

	    //! Editor to set the hardware description language.
	    QLineEdit languageEditor_;

        //! Set the strict definition to the language.
        QCheckBox languageStrict_;

        //! Editor to set the compilation library.
        QLineEdit libraryEditor_;

        //! Editor to set the VHDL package for the model.
        QLineEdit packageEditor_;

	    //! Editor to set the model name element value.
	    QLineEdit modulelNameEditor_;

        //! Editor to set the VHDL architecture name.
        QLineEdit architectureEditor_;

        //! Editor to set the configuration name.
        QLineEdit configurationEditor_;

	    //! Editor to set the file set references.
	    FileSetRefEditor fileSetRefs_;

        //! Editor to set the default file builders.
        FileBuildersEditor fileBuilders_;

        //! Editor to set the module parameters
        ModuleParameterEditor moduleParameters_;

        //! Contains the parameters editor.
        ParameterGroupBox parameters_;

        //! Interface for accessing component instantiations.
        AL_KactusAPI::ComponentInstantiationInterface* instantiationInterface_;

        //! List of available component instantiations.
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ComponentInstantiation> > > availableInstantiations_;
    };

}; // end of 'namespace AL_UI'

