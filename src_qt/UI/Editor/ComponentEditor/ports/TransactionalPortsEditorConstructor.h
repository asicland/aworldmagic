//-----------------------------------------------------------------------------
// File: TransactionalPortsEditorConstructor.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 29.04.2019
//
// Description:
// Constructs transactional ports editor items.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>
#include <UI/Editor/ComponentEditor/ports/PortsEditorConstructor.h>


namespace AL_UI
{
    class ParameterCompleter;
    class PortsView;
    class PortsModel;
    class PortsDelegate;

    //-----------------------------------------------------------------------------
    //! Constructs transactional ports editor items.
    //-----------------------------------------------------------------------------
    class TransactionalPortsEditorConstructor : public PortsEditorConstructor
    {
    public:

        /*!
         *  The constructor.
         */
        TransactionalPortsEditorConstructor() = default;

        /*!
         *  The destructor.
         */
        virtual ~TransactionalPortsEditorConstructor() = default;

        /*!
         *  Construct a ports model.
         *
         *      @param [in] parameterFinder     Locates the different parameters of the containing component.
         *      @param [in] portsInterface      Interface for accessing the component ports.
         *      @param [in] signalInterface     Interface for accessing abstraction signals.
         *      @param [in] filter              Filter for ports model.
         *      @param [in] parent              The owner of the constructed model.
         *
         *      @return The created ports model.
         */
        virtual PortsModel* constructModel(QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
            QSharedPointer<AL_KactusAPI::PortsInterface> portsInterface,
            QSharedPointer<AL_KactusAPI::PortAbstractionInterface> signalInterface,
            QSortFilterProxyModel* filter,
            QObject* parent = 0)
            const override final;

        /*!
         *  Construct a filter.
         *
         *      @param [in] portsInterface  Interface for accessing the component ports.
         *      @param [in] parent          Owner of the filter.
         *
         *      @return The created ports filter.
         */
        virtual PortsFilter* constructFilter(QSharedPointer<AL_KactusAPI::PortsInterface> portsInterface, QObject* parent = 0) const
            override final;

        /*!
         *  Construct a view.
         *
         *      @param [in] defaultPath     Default import / export path.
         *      @param [in] busInterface    Interface for accessing bus interfaces.
         *      @param [in] parent          Owner of the view.
         *
         *      @return The created view.
         */
        virtual PortsView* constructView(QString const& defaultPath,
            AL_KactusAPI::BusInterfaceInterface* busInterface,
            QWidget* parent) const override final;

        /*!
         *  Construct a delegate.
         *
         *      @param [in] component           The component being edited.
         *      @param [in] parameterCompleter  Completer for expressions.
         *      @param [in] parameterFinder     The parameter finder.
         *      @param [in] portValidator       Validator used for ports.
         *      @param [in] parent              The owner of the delegate.
         *
         *      @return The created delegate.
         */
        virtual PortsDelegate* constructDelegate(QSharedPointer<AL_IPXACTModels::Component> component,
            ParameterCompleter* parameterCompleter, QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
            QSharedPointer<AL_KactusAPI::Validator::PortValidator> portValidator, QObject* parent = 0) const override final;

        //! No copying.
        TransactionalPortsEditorConstructor(const TransactionalPortsEditorConstructor& other) = delete;
        TransactionalPortsEditorConstructor& operator=(const TransactionalPortsEditorConstructor& other) = delete;
    };

}; // end of 'namespace AL_UI'

