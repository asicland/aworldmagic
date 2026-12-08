//-----------------------------------------------------------------------------
// File: DesignInstantiationEditor.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 26.01.2016
//
// Description:
// Editor for design configuration instantiation.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/Editor/ComponentEditor/ItemEditor.h>
#include <UI/Widgets/vlnvEditor/VLNVEditor.h>



class DesignInstantiation;


class DesignCompletionModel;

namespace AL_UI
{

    class NameGroupEditor;
    class InstantiationConfigurableElementEditor;
    //-----------------------------------------------------------------------------
    //! Editor for design configuration instantiation.
    //-----------------------------------------------------------------------------
    class DesignInstantiationEditor : public ItemEditor
    {
        Q_OBJECT

    public:

        /*!
         *  Constructor.
         *
         *      @param [in] component                   The component being edited.
         *      @param [in] instantiation	            The instantiation being edited.	
         *      @param [in] libHandler                  The available IP-XACT library.
         *      @param [in] componentParameterFinder    Finds the parameters contained within the component.
         *      @param [in] parent                      The parent widget.
         */
	    DesignInstantiationEditor(QSharedPointer<AL_IPXACTModels::Component> component,
            QSharedPointer<AL_IPXACTModels::DesignInstantiation> instantiation, AL_KactusAPI::LibraryInterface* libHandler,
            QSharedPointer<AL_KactusAPI::ParameterFinder> componentParameterFinder, QWidget* parent);

        //! Destructor.
        virtual ~DesignInstantiationEditor();

	    //! Reload the information from the model to the editor.
	    virtual void refresh();

    protected:

	    //! Handler for widget's show event.
	    virtual void showEvent(QShowEvent* event);

    private slots:

	    //! Handler for changes in design configuration reference.
	    void onHierRefChange();

    private:
        // Disable copying.
        DesignInstantiationEditor(DesignInstantiationEditor const& rhs);
        DesignInstantiationEditor& operator=(DesignInstantiationEditor const& rhs);

        //! Setup the layout.
        void setupLayout();

        /*!
         *  Setup the parameters as configurable element values.
         */
        void setupParametersAsConfigurableElements();

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The design instantiation being edited.
        QSharedPointer<AL_IPXACTModels::DesignInstantiation> instantiation_;

        //! Editor to set the name, display name and description of the view.
        NameGroupEditor* nameGroupEditor_;

        //! VLNV editor for the hierarchy reference.
        VLNVEditor* designEditor_;

        //! The configurable element value editor.
        InstantiationConfigurableElementEditor* elementEditor_;

        //! Finder for design parameters.
        QSharedPointer<AL_KactusAPI::ListParameterFinder> designParameterFinder_;
    };

    //-----------------------------------------------------------------------------

}; // end of 'namespace AL_UI'

