//-----------------------------------------------------------------------------
// File: ExpressionFormatterFactory.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 16.02.2015
//
// Description:
// Interface for expression formatter factory.
//-----------------------------------------------------------------------------

#pragma once






namespace AL_KactusAPI
{

    //-----------------------------------------------------------------------------
    //! Interface for constructing design widgets.
    //-----------------------------------------------------------------------------
    class ExpressionFormatterFactory
    {

    public:

        /*!
         *  Destructor.
         */
        virtual ~ExpressionFormatterFactory() {};

        /*!
         *  Create an expression formatter using the given component.
         *
         *      @param [in] component   Pointer to the component, whose parameters are used in the formatter.
         */
        virtual ExpressionFormatter* makeExpressionFormatter(QSharedPointer<AL_IPXACTModels::Component> component) = 0;

        /*!
         *  Create an expression formatter for a component instance within a design.
         *
         *      @param [in] component   The component of the selected component instance.
         *      @param [in] design      Design containing the component instance.
         */
        virtual ExpressionFormatter* createDesignInstanceFormatter(QSharedPointer<AL_IPXACTModels::Component> component,
            QSharedPointer<AL_IPXACTModels::Design> design) = 0;
    };

}; // end of 'namespace AL_KactusAPI'

