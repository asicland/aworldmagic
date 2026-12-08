//-----------------------------------------------------------------------------
// File: BusDefGroupEx.h
//-----------------------------------------------------------------------------
// Project: AWM
// Author: P.H.G
// Date: 19.06.2024
//
// Description:
// BusDefGroupEx contains elements to set the properties of a Bus Definition.
//-----------------------------------------------------------------------------

#pragma once



#include <UI/Widgets/listManager/ListManager.h>

//#include <UI/BusDefinitionEditor/SystemGroupListEditor.h>

//class VLNVEditor;


namespace AL_UI
{
    class VLNVDisplayer;

    //-----------------------------------------------------------------------------
    //! BusDefGroupEx contains elements to set the properties of a Bus Definition.
    //-----------------------------------------------------------------------------
    class BusDefGroupEx : public QWidget
    {
	    Q_OBJECT

    public:

	    /*!
         *  The constructor.
	     *
         *      @param [in] libraryHandler  Interface to the library.
	     *      @param [in] parent          The owner of this widget.
	     */
        BusDefGroupEx(AL_KactusAPI::LibraryInterface* libraryHandler, QWidget *parent);

        /*!
         *  The destructor.
         */
        virtual ~BusDefGroupEx() = default;

	    /*!
         *  Set the bus definition that is being edited.
	     *
	     *      @param [in] busDef The bus definition
	     */
	    void setBusDef(QSharedPointer<AL_IPXACTModels::BusDefinition> busDef);

    signals:

	    /*!
         *  Emitted when user changes the state of one of the elements.
         */
	    void contentChanged();

    private slots:

	    /*!
         *  Handler for state changes on direct connection check box.
         */
    //	void onDirectConnectionChanged(bool checked);

        /*!
         *  Handler for state changes on is broadcast check box.
         */
    //    void onIsBroadcastChanged(bool checked);

	    /*!
         *  Handler for state changes on is addressable check box.
         */
    //	void onIsAddressableChanged(bool checked);

	    /*!
         *  Handler for changes in max masters line edit.
         */
    //	void onMastersChanged();

	    /*!
         *  Handler for changes in max slaves line edit.
         */
    //	void onSlavesChanged();

        /*!
         *  Handler for changes in system group names.
         */
    //    void onSystemNamesChanged();

        /*!
         *  Handler for changes in author line edit.
         */
        void onAuthorChanged();

        /*!
         *  Handler for changes in the description.
         */
        void onDescriptionChanged();

        /*!
         *  Handles the changes in bus definition extend.
         */
    //    void onExtendChanged();

    private:
	    //! No copying. No assignment.
        BusDefGroupEx(const BusDefGroupEx& other);
        BusDefGroupEx& operator=(const BusDefGroupEx& other);

        /*!
         *  Sets the widget layout.
         */
        void setupLayout();

        /*!
         *  Setup the extended bus definition.
         */
        void setupExtendedBus();

        /*!
         *  Get the extended bus definition for the selected bus definition.
         *
         *      @param [in] busDefinition   The selected bus definition.
         *
         *      @return The extended bus definition.
         */
        QSharedPointer<const AL_IPXACTModels::BusDefinition> getExtendedBus(QSharedPointer<const AL_IPXACTModels::BusDefinition> busDefinition) const;
    
        /*!
         *  Lock editors according to the selected extended bus definition.
         *
         *      @param [in] extendedBus     The selected extended bus definition.
         */
        void extendBusDefinition(QSharedPointer<const AL_IPXACTModels::BusDefinition> extendedBus);

        /*!
         *  Remove extend system groups.
         */
    //    void removeSystemGroupsFromExtendedDefinition();

        /*!
         *  Remove the lock on editors caused by the previous extended bus definition.
         */
        void removeBusExtension();

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------
    
        //! The library interface.
        AL_KactusAPI::LibraryInterface* library_;

        //! The bus definition to edit.
	    QSharedPointer<AL_IPXACTModels::BusDefinition> busDef_;

	    //! Check box to set the direct connection option.
    //	QCheckBox directConnection_;

        //! Check box to set the broadcast option.
    //    QCheckBox isBroadcast_;

	    //! Check box to set the is addressable option.
    //	QCheckBox isAddressable_;

	    //! Editor to set the maximum number of masters.
    //	QLineEdit maxMastersEditor_;

	    //! Editor to set the maximum number of slaves.
    //	QLineEdit maxSlavesEditor_;

        //! Editor for system group names.
    //    SystemGroupListEditor systemGroupEditor_;

        //! Editor for bus Author.
        QLineEdit authorEditor_;

        //! Editor for bus definition description.
        QPlainTextEdit descriptionEditor_;

        //! Display for the bus definition VLNV.
        VLNVDisplayer* vlnvDisplay_;

        //! Editor for the bus definition extension.
    //    VLNVEditor* extendEditor_;
    };

}; // end of 'namespace AL_UI'

