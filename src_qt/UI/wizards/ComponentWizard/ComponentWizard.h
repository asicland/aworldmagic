//-----------------------------------------------------------------------------
// File: ComponentWizard.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 06.06.2013
//
// Description:
// Component wizard dialog.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>

namespace AL_UI
{
    class ReferenceCounter;

    //-----------------------------------------------------------------------------
    //! Component wizard dialog.
    //-----------------------------------------------------------------------------
    class AL_UI_EXPORT ComponentWizard : public QWizard
    {
        Q_OBJECT

    public:
 
        /*!
         *  Constructor.
         *
         *      @param [in] component   The component for which the wizard is run.
         *      @param [in] basePath    The base path where the component XML will be located.
         *      @param [in] designInterface	    Pointer to the instance which manages the design.
         *      @param [in] libraryInterface	    Pointer to the instance which manages the library.
         *      @param [in] parent      The parent widget.
         */
        ComponentWizard(QSharedPointer<AL_IPXACTModels::Component> component,
                        QString const& basePath,
                        AL_KactusAPI::LibraryInterface* designInterface,
                        AL_KactusAPI::LibraryInterface* libraryInterface,
                        QWidget* parent);

        /*!
         *  Destructor.
         */
        ~ComponentWizard();

        /*!
         *  Returns the component.
         */
        QSharedPointer<AL_IPXACTModels::Component> getComponent();

    protected:

        /*!
         *  Called when back has been selected on a wizard page.
         *
         *      @param [in] id  The id of the page.
         */
        virtual void cleanupPage(int id);

    private slots:

        /*!
         *  Called when a new component has been imported.
         *
         *      @param [in] component   The newly imported component.
         */
        virtual void onComponentChanged(QSharedPointer<AL_IPXACTModels::Component> component);

    private:
        // Disable copying.
        ComponentWizard(ComponentWizard const& rhs);
        ComponentWizard& operator=(ComponentWizard const& rhs);

        /*!
         *  Create an interface for accessing file sets.
         *
         *      @param [in] parser  Expression parser.
         *
         *      @return Interface for accessing file sets.
         */
        AL_KactusAPI::FileSetInterface* createFileSetInterface(QSharedPointer<AL_KactusAPI::ExpressionParser> parser);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The original component before import.
        QSharedPointer<AL_IPXACTModels::Component> originalComponent_;

        //! The working copy of a component after import.
        QSharedPointer<AL_IPXACTModels::Component> workingComponent_;

        //! The parameter finder used for finding parameters with parameter ids.
        QSharedPointer <AL_KactusAPI::ComponentParameterFinder> parameterFinder_;

        //! The expression formatter, used for showing the expressions as names instead of ids.
        QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter_;

        //! The counter that changes the amount of references to parameters.
        QSharedPointer<ReferenceCounter> referenceCounter_;
    };

}; // end of 'namespace AL_UI'

