//-----------------------------------------------------------------------------
// File: AddressBlockEditor.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 24.08.2012
//
// Description:
// Editor for editing the details of registers in an address block.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>






class RegisterBase;

// Changed: 02.09.2026 — Forward-declare EditableTableView in AL_UI_BASE (Linux incomplete-type error).
namespace AL_UI_BASE
{
    class EditableTableView;
}

namespace AL_UI
{
    class AddressBlockModel;

    //-----------------------------------------------------------------------------
    //! Editor for editing the details of registers in an address block.
    //-----------------------------------------------------------------------------
    class AddressBlockEditor : public QGroupBox
    {
	    Q_OBJECT

    public:

	    /*!
	     *  The constructor.
	     *
         *      @param [in] registers           Registers for the interface.
         *      @param [in] registerInterface   Interface for registers.
	     *      @param [in] component           The component being edited.
	     *      @param [in] handler             The instance managing the library.
	     *      @param [in] parameterFinder     The parameter finder.
	     *      @param [in] parent              The parent of this editor.
	     */
        AddressBlockEditor(QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::RegisterBase> > > registers,
            AL_KactusAPI::RegisterInterface* registerInterface, QSharedPointer<AL_IPXACTModels::Component> component,
            AL_KactusAPI::LibraryInterface* handler, QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder, QWidget* parent = 0);

	    //! The destructor.
	    virtual ~AddressBlockEditor() = default;

        //! No copying.
        AddressBlockEditor(const AddressBlockEditor& other) = delete;

        //! No assignment.
        AddressBlockEditor& operator=(const AddressBlockEditor& other) = delete;

	    /*!
         *  Reload the information from the model to the editor.
	     */
	    virtual void refresh();

    signals:

        /*
         *  Informs of register name change.
         *
         *      @param [in] oldName     The old name.
         *      @param [in] newName     The new name.
         */
        void registerNameChanged(QString const& oldName, QString const& newName);

        /*!
         *  Change the value for address unit bits in the model.
         *
         *      @param [in] newAddressUnitBits  The new address unit bits value.
         */
        void addressUnitBitsChanged(int newAddressUnitBits);

        /*!
         *  Informs that the contents of the editor have changed.
         */
        void contentChanged();

        /*!
         *  Informs of a need to redraw the visualizer.
         */
        void graphicsChanged(int);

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

        /*!
         *  Informs of a change in item addressing.
         *
         *      @param [in] index   Index of the item whose addressing is changed.
         */
        void childAddressingChanged(int index);

    private:
	

	    // Changed: 02.09.2026 — EditableTableView lives in AL_UI_BASE (Linux incomplete-type error).
	    //! The view to display the items.
        AL_UI_BASE::EditableTableView* view_;

	    //! The model that manages the details of address block.
	    AddressBlockModel* model_;

        //! Interface for accessing registers.
        AL_KactusAPI::RegisterInterface* interface_;

        //! Pointer to the registers for the interface.
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::RegisterBase> > > registers_;
    };

}; // end of 'namespace AL_UI'

