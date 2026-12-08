//-----------------------------------------------------------------------------
// File: ExpressionFormatterFactoryImplementation.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 16.02.2015
//
// Description:
// Class for expression formatter factory.
//-----------------------------------------------------------------------------

#pragma once



#include "ExpressionFormatterFactory.h"



namespace AL_KactusAPI
{

    //-----------------------------------------------------------------------------
    //! Class for constructing expression formatters.
    //-----------------------------------------------------------------------------
    //class KACTUS2_API ExpressionFormatterFactoryImplementation : public ExpressionFormatterFactory
    class AL_KactusAPI_EXPORT ExpressionFormatterFactoryImplementation : public ExpressionFormatterFactory
    {

    public:
        /*!
         *  Constructor.
         */
        ExpressionFormatterFactoryImplementation();

        /*!
         *  Destructor.
         */
        ~ExpressionFormatterFactoryImplementation();

        /*!
         *  Create an expression formatter using the given component.
         *
         *      @param [in] component   Pointer to the component, whose parameters are used in the formatter.
         */
        virtual ExpressionFormatter* makeExpressionFormatter(QSharedPointer<AL_IPXACTModels::Component> component);
    
        /*!
         *  Create an expression formatter for a component instance within a design.
         *
         *      @param [in] component   The component of the selected component instance.
         *      @param [in] design      Design containing the component instance.
         */
        virtual ExpressionFormatter* createDesignInstanceFormatter(QSharedPointer<AL_IPXACTModels::Component> component,
            QSharedPointer<AL_IPXACTModels::Design> design);

    private:
        // Disable copying.
        ExpressionFormatterFactoryImplementation(ExpressionFormatterFactoryImplementation const& rhs);
        ExpressionFormatterFactoryImplementation& operator=(ExpressionFormatterFactoryImplementation const& rhs);
    };

}; // end of 'namespace AL_KactusAPI'

