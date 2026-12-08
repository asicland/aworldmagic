//-----------------------------------------------------------------------------
// File: RegisterEditor.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 24.08.2012
//
// Description:
// Editor for editing the details of fields in a register.
//-----------------------------------------------------------------------------

#pragma once









class FieldValidator;

class Field;

// Changed: 02.09.2026 — Forward-declare EditableTableView in AL_UI_BASE (Linux incomplete-type error).
namespace AL_UI_BASE
{
    class EditableTableView;
}

namespace AL_UI
{
    class RegisterTableModel;

    //-----------------------------------------------------------------------------
    //! Editor for editing the details of fields in a register.
    //-----------------------------------------------------------------------------
    class RegisterEditor : public QGroupBox
    {
	    Q_OBJECT

    public:

	    /*!
	     *  The constructor.
	     *
         *      @param [in] fields              Pointer to the available fields.
	     *      @param [in] component           Pointer to the component being edited.
	     *      @param [in] handler             Pointer to the instance that manages the library.
	     *      @param [in] parameterFinder     Pointer to the parameter finder.
         *      @param [in] fieldInterface      Interface for fields.
	     *      @param [in] parent              Pointer to the parent of this editor.
	     */
        RegisterEditor(QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Field> > > fields,
            QSharedPointer<AL_IPXACTModels::Component> component,
            AL_KactusAPI::LibraryInterface* handler,
            QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
            AL_KactusAPI::FieldInterface* fieldInterface,
            QWidget* parent = 0);

	    /*!
         *  The destructor.
         */
	    virtual ~RegisterEditor() = default;

	    /*!
         *  Reload the information from the model to the editor.
	     */
	    virtual void refresh();

    signals:
    
        /*
         *  Informs of field name change.
         *
         *      @param [in] oldName     The old name.
         *      @param [in] newName     The new name.
         */
        void fieldNameChanged(QString const& oldName, QString const& newName);

        /*!
         *  Informs of changes to the component editor tree.
         */
        void contentChanged();

        /*!
         *  Informs of a need to redraw the visualization.
         */
        void graphicsChanged(int index);

        void addressingChanged(int);

        /*!
         *  Sends an error message forward.
         *
         *      @param [in] message     The error message.
         */
        void errorMessage(QString const& message) const;

        /*!
         *  Sends a notification forward.
         *
         *      @param [in] message     The notification.
         */
        void noticeMessage(QString const& message) const;

        /*!
         *  Increase the amount of references made to the given parameter.
         *
         *      @param [in] id  The id of the given parameter.
         */
        void increaseReferences(QString const& id) const;

        /*!
         *  Decrease the amount of references made to the given parameter.
         *
         *      @param [in] id  The id of the given parameter.
         */
        void decreaseReferences(QString const& id) const;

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

    private:

	    //! No copying.
	    RegisterEditor(const RegisterEditor& other);

	    //! No assignment.
	    RegisterEditor& operator=(const RegisterEditor& other);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

	    // Changed: 02.09.2026 — EditableTableView lives in AL_UI_BASE (Linux incomplete-type error).
	    //! Pointer to the view that displays the items.
        AL_UI_BASE::EditableTableView* view_;

	    //! Pointer to the model that manages the details of items.
	    RegisterTableModel* model_;

        //! Interface for accessing fields.
        AL_KactusAPI::FieldInterface* interface_;

        //! Pointer to the available fields.
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Field> > > fields_;
    };

}; // end of 'namespace AL_UI'

