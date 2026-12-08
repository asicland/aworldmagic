//-----------------------------------------------------------------------------
// File: InstantiationsEditor.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 29.01.2016
//
// Description:
// Editor for component, design and design configuration instantiations.
//-----------------------------------------------------------------------------

#pragma once

#include "ComponentInstantiationsEditor.h"

#include <UI/Editor/ComponentEditor/ItemEditor.h>







namespace AL_UI
{
    class DesignInstantiationsEditor;
    class DesignConfigurationInstantiationsEditor;

    //-----------------------------------------------------------------------------
    //! Editor for component, design and design configuration instantiations. 
    //-----------------------------------------------------------------------------
    class InstantiationsEditor : public ItemEditor
    {
	    Q_OBJECT

    public:

	    /*!
         *  The constructor.
	     *
	     *      @param [in] component                           The component being edited.
         *      @param [in] parameterFinder                     Finder used to identify parameters.
	     *      @param [in] handler                             The instance managing the library.
         *      @param [in] validator                           The validator used for instantiations.
         *      @param [in] componentInstantiationInterface     Interface for accessing component instantiations.
	     *      @param [in] parent                              The parent of this editor.
	     */
        InstantiationsEditor(QSharedPointer<AL_IPXACTModels::Component> component,
            QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
            AL_KactusAPI::LibraryInterface* handler,
            QSharedPointer<AL_KactusAPI::Validator::InstantiationsValidator> validator,
            AL_KactusAPI::ComponentInstantiationInterface* componentInstantiationInterface,
            QWidget* parent = 0);

	    /*!
         *  The destructor.
         */
	    virtual ~InstantiationsEditor();

	    /*!
         *  Reload the information from the model to the editor.
	     */
	    virtual void refresh();

    signals:

        //! Emitted when a new component instantiation is added.
        void componentInstanceAdded(int);
    
        //! Emitted when a component instantiation is removed.
        void componentInstanceRemoved(int);

        //! Emitted when a new design configuration instantiation is added.
        void designConfigurationInstanceAdded(int);

        //! Emitted when a design configuration instantiation is removed.
        void designConfigurationInstanceRemoved(int);

        //! Emitted when a new design instantiation is added.
        void designInstanceAdded(int);

         //! Emitted when a new design instantiation is removed.   
        void designInstanceRemoved(int);

    protected:

	    //! Handler for widget's show event.
	    virtual void showEvent(QShowEvent* event);

    private:

	    //! No copying.
	    InstantiationsEditor(const InstantiationsEditor& other);

	    //! No assignment.
	    InstantiationsEditor& operator=(const InstantiationsEditor& other);

        //! Editor for component instantiations.
	    ComponentInstantiationsEditor* componentInstantiationsEditor_;

        //! Editor for design configuration instantiations.
        DesignConfigurationInstantiationsEditor* designConfigurationInstantiationsEditor_;

        //! Editor for design instantiations.
        DesignInstantiationsEditor* designInstantiationsEditor_;

    };

}; // end of 'namespace AL_UI'

