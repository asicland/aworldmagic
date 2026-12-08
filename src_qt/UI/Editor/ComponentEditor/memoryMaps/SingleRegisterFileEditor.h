//-----------------------------------------------------------------------------
// File: SingleRegisterFileEditor.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Dan Chianucci
// Date: 19.06.2018
//
// Description:
// Editor for a single register file item in component editor tree.
//-----------------------------------------------------------------------------
#pragma once

#include "RegisterFileEditor.h"

#include <UI/Editor/ComponentEditor/ItemEditor.h>
#include <UI/Widgets/nameGroupEditor/NameGroupEditor.h>









class RegisterFileValidator;


namespace AL_UI
{
    class AddressBlockEditor; 
    class ExpressionEditor;

    //-----------------------------------------------------------------------------
    //! Editor for a single register file item in component editor tree.
    //-----------------------------------------------------------------------------
    class SingleRegisterFileEditor : public ItemEditor
    {
        Q_OBJECT

    public:

        /*!
         * The constructor.
         *
         *      @param [in] registerInterface       Interface for registers.
         *      @param [in] registerFile            The register file to edit.
         *      @param [in] component               The component containing the register file.
         *      @param [in] handler                 The available IP-XACT library.
         *      @param [in] parameterFinder         Finder for parameters.
         *      @param [in] expressionFormatter     Formatter for expressions.
         *      @param [in] registerFileValidator   Validator for register files.
         *      @param [in] parent                  The parent widget.
        */
        SingleRegisterFileEditor(AL_KactusAPI::RegisterInterface* registerInterface,
            QSharedPointer<AL_IPXACTModels::RegisterFile> registerFile,
            QSharedPointer<AL_IPXACTModels::Component> component,
            AL_KactusAPI::LibraryInterface* handler,
            QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
            QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
            QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
            QSharedPointer<AL_KactusAPI::Validator::RegisterFileValidator> registerFileValidator,
            QWidget* parent = 0);

        //! The destructor.
        virtual ~SingleRegisterFileEditor() = default;

        //! No copying.
        SingleRegisterFileEditor(const SingleRegisterFileEditor& other) = delete;
        SingleRegisterFileEditor& operator=(const SingleRegisterFileEditor& other) = delete;

        //! Refresh the editor.
        virtual void refresh() override final;

    signals:
    
        void addressingChanged();

        void childAddressingChanged(int index);

        void childGraphicsChanged(int index);

    signals:

        /*
         *  Informs of register name change.
         *
         *      @param [in] oldName     The old name.
         *      @param [in] newName     The new name.
         */
        void registerNameChanged(QString const& oldName, QString const& newName);

    protected:

        virtual void showEvent(QShowEvent* event);

    private slots:

        //! Called when offset is changed.
        void onOffsetEdited();

        //! Called when range is changed.
        void onRangeEdited();

        //! Called when dimension is changed.
        void onDimensionEdited();

        //! Called when isPresent is changed.
        void onIsPresentEdited();

    private:

        //! Set the editor layout.
        void setupLayout();

        //! Connect the editor signals.
        void connectSignals();

    
        /*!
         * Get the formatted value of a given expression.
         *
         *     @param [in] expression  The expression to format.
         *
         *     @return The formatted value.
         */
        QString formattedValueFor(QString const& expression) const;

        /*!
         * Block/unblock signals from expression editor.
         *
         *     @param [in] blockStatus  If true, signals are blocked, otherwise signals are enabled.
         */
         void changeExpressionEditorsSignalBlockStatus(bool blockStatus) const;

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The register file edited in the editor.
        QSharedPointer<AL_IPXACTModels::RegisterFile> registerFile_;

        //! The name editor.
        NameGroupEditor nameEditor_;

        //! The editor for registers.
        AddressBlockEditor* registersEditor_;

        //! The editor for the register files.
        RegisterFileEditor* registerFileEditor_;

        //! The editor for register file offset.
        ExpressionEditor* offsetEditor_;
    
        //! The editor for register file range.
        ExpressionEditor* rangeEditor_;

        //! The editor for register file dimension.
        ExpressionEditor* dimensionEditor_;

        //! The editor for register file isPresent property.
        ExpressionEditor* isPresentEditor_;

        //! Parser for expression.
        QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser_;

        //! Validator for register files.
        QSharedPointer<AL_KactusAPI::Validator::RegisterFileValidator> registerFileValidator_;
    };

}; // end of 'namespace AL_UI'

