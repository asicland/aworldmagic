//-----------------------------------------------------------------------------
// File: RegisterFileEditor.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Dan Chianucci
// Date: 19.06.2018
//
// Description:
// Editor for register files.
//-----------------------------------------------------------------------------

#pragma once




class RegisterBase;




class RegisterFileValidator;

// Changed: 02.09.2026 — Forward-declare EditableTableView in AL_UI_BASE (Linux incomplete-type error).
namespace AL_UI_BASE
{
    class EditableTableView;
}

namespace AL_UI
{
    class RegisterFileModel;

    //-----------------------------------------------------------------------------
    //! Editor for register files.
    //-----------------------------------------------------------------------------
    class RegisterFileEditor : public QGroupBox
    {
        Q_OBJECT

    public:

        /*!
         * The constructor.
         *
         *     @param [in] registerFile             The register file to edit.
         *     @param [in] component                The component containing the register file.
         *     @param [in] handler                  The available IP-XACT library.
         *     @param [in] parameterFinder          Finder for parameters.
         *     @param [in] expressionFormatter      Formatter for expressions.
         *     @param [in] registerFileValidator    Validator for register files.
         *     @param [in] parent                   The parent widget.
         */
         RegisterFileEditor(QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::RegisterBase> > >  registerFile,
            QSharedPointer<AL_IPXACTModels::Component> component,
            AL_KactusAPI::LibraryInterface* handler,
            QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
            QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
            QSharedPointer<AL_KactusAPI::Validator::RegisterFileValidator> registerFileValidator,
            QWidget* parent = 0);

        //! The destructor.
        virtual ~RegisterFileEditor() = default;

        //! No copying.
        RegisterFileEditor(const RegisterFileEditor& other) = delete;

        //! No assignment.
        RegisterFileEditor& operator=(const RegisterFileEditor& other) = delete;

        //! Refresh the editor content.
        void refresh();

    signals:
        /*!
         *  Informs that the contents of the editor have changed.
         */
        void contentChanged();

        /*!
         *  Informs of a need to redraw the visualizer.
         */
        void graphicsChanged(int index);

        /*!
         *  Sends an error message forward.
         *
         *      @param [in] msg     The error message.
         */
        void errorMessage(const QString& msg) const;

        /*!
         *  Sends a notification message forward.
         *
         *      @param [in] msg     The notification message.
         */
        void noticeMessage(const QString& msg) const;

        /*!
         *  Increase the amount of references made to the given parameter.
         *
         *      @param [in] id  The id of the given parameter.
         */
        void increaseReferences(QString id) const;

        /*!
         *  Decrease the amount of references made to the given parameter.
         *
         *      @param [in] id  The id the given parameter.
         */
        void decreaseReferences(QString id) const;

        /*!
         *  Informs that a new item has been created.
         *
         *      @param [in] index   The index of the new item.
         */
        void childAdded(int index);

        /*!
         *  Informs that an item has been removed.
         *
         *      @param [in] index   The index of the removed item.
         */
        void childRemoved(int index);

        void addressUnitBitsChanged(int);

        void childAddressingChanged(int index);

    private:

        // Changed: 02.09.2026 — EditableTableView lives in AL_UI_BASE (Linux incomplete-type error).
        //! The view to display the items.
        AL_UI_BASE::EditableTableView* view_;

        //! Pointer to the model that manages the details of address block.
        RegisterFileModel* model_;
    };

}; // end of 'namespace AL_UI'

