//-----------------------------------------------------------------------------
// File: DesignDiagramResolverEx.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 04.05.2016
//
// Description:
// Resolver class containing functionality for calculating expressions within design diagrams.
//-----------------------------------------------------------------------------

#pragma once



#include <UI/BuildOptionsH.h>

#include <KactusAPI/Validators/common/ValueFormatter.h>

//#include <QSharedPointer>



class Component;
class ComponentParameterFinder;
class ExpressionFormatter;
class ExpressionParser;
class ListParameterFinder;
class MultipleParameterFinder;
class ValueFormatter;



namespace AL_UI
{
    class AdHocItemEx;

    //-----------------------------------------------------------------------------
    //! Resolver class containing functionality for calculating expressions within design diagrams.
    //-----------------------------------------------------------------------------
    class DesignDiagramResolverEx
    {
    public:

        /*!
         *  The constructor.
         *
         *      @param [in] designParameterFinder   Locates the design parameters.
         */
        DesignDiagramResolverEx(QSharedPointer<AL_KactusAPI::ListParameterFinder> designParameterFinder);

        // Disable copying.
        DesignDiagramResolverEx(DesignDiagramResolverEx const& rhs) = delete;
        DesignDiagramResolverEx& operator=(DesignDiagramResolverEx const& rhs) = delete;

        //! The destructor.
        ~DesignDiagramResolverEx() = default;

        void setContext(QSharedPointer<AL_IPXACTModels::Component const> component);

        QString parseToConstant(QString const& expression) const;

        /*!
         *  Resolve and draw a symbol for tie off in an ad hoc port item.
         *
         *      @param [in] tieOff      The tie off of the selected port.
         *      @param [in] tieOffPort  The selected port item.
         */
        void resolveAdhocTieOff(QString const& tieOff, AdHocItemEx* tieOffPort);

    private:


        /*!
         *  Get the parsed value from a tie off value.
         *
         *      @param [in] tieOffValue     The unparsed tie off value.
         *      @param [in] portName        The ad hoc port name.
         *      @param [in] ownerComponent  The encompassing component of the ad hoc port containing the tie off value.
         *
         *      @return Parsed tie off value.
         */
        QString getParsedTieOffValue(QString const& tieOffValue,
            QString const& portName, QSharedPointer < AL_IPXACTModels::Component const > ownerComponent) const;

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The used design parameter finder.
        QSharedPointer<AL_KactusAPI::ListParameterFinder> designParameterFinder_;

        //! The used design and component instance parameter finder.
        QSharedPointer<AL_KactusAPI::MultipleParameterFinder> designAndInstanceParameterFinder_;

        //! The used expression parser.
        QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser_;

        //! Used to format expressions from using referenced UUIDs to using referenced parameter names.
        QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter_;

        //! Formats the value to the base number of the expression.
        AL_KactusAPI::Validator::ValueFormatter valueFormatter_;
    };
}



