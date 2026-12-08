//-----------------------------------------------------------------------------
// File: AbsDefGroupEx.h
//-----------------------------------------------------------------------------
// Project: AWM
// Author: P.H.G
// Date: 19.06.2024
//
// Description:
// Editor for the logical ports of an abstraction definition.
//-----------------------------------------------------------------------------

#pragma once


#include "AbstractionPortsEditorEx.h"

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! Editor for the logical ports of an abstraction definition.
    //-----------------------------------------------------------------------------
    class AbsDefGroupEx : public QWidget
    {
	    Q_OBJECT

    public:

	    /*!
         *  The constructor.
	     *
         *      @param [in] libraryHandler  Allows access to the library.
         *      @param [in] portInterface   Interface for accssing port abstractions.
	     *      @param [in] parent          The owner of the editor.
	     */
            AbsDefGroupEx(AL_KactusAPI::LibraryInterface* libraryHandler,
                          AL_KactusAPI::PortAbstractionInterface* portInterface,
                          AL_KactusAPI::PortAbstractionInterface* extendInterface,
                          QWidget *parent);
	
	    /*!
         *  The destructor.
         */
            ~AbsDefGroupEx() override = default;

        //! No copying. No assignment.
        AbsDefGroupEx(const AbsDefGroupEx& other) = delete;
        AbsDefGroupEx& operator=(const AbsDefGroupEx& other) = delete;

	    /*!
         *  Saves the changes made in the editor.
         */
	    void save();

	    /*!
         *  Set the abstraction definition for the editor.
	     *
	     *      @param [in] absDef  The Abstraction definition to edit.
         */
	    void setAbsDef(QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef);

        /*!
         *  Focus the logical port row matching the given name in the wire ports table.
         *  Added: 05.06.2026
         */
        void FocusLogicalPort(QString const& logicalPortName);

        /*!
         *  Set the bus definition referenced by the abstraction definition.
         *
         *      @param [in] busDefinition   The referenced bus definition.
         */
        void setBusDef(QSharedPointer<AL_IPXACTModels::BusDefinition> busDefinition);


    signals:

	    /*!
         *  Emitted when contents of this editor changes.
         */
	    void contentChanged();

	    /*!
         *  Emitted when an error should be printed to user.
         */
	    void errorMessage(QString const& message);

	    /*!
         *  Emitted when a notification should be printed to user.
         */
	    void noticeMessage(QString const& message);

        /*!
         *  Inform that a port abstraction has been removed.
         *
         *      @param [in] portName    Name of the removed port abstraction.
         *      @param [in] mode        Mode of the removed port abstraction.
         */
        void portRemoved(QString const& portName, General::InterfaceMode const mode);

    private slots:

    private:

        /*!
         *  Setup the extended abstraction definition.
         */
        void setupExtendedAbstraction();

        /*!
         *  Get the extended abstraction definition.
         *
         *      @return The extended abstraction definition.
         */
        QSharedPointer<const AL_IPXACTModels::AbstractionDefinition> getExtendedAbstraction() const;

        /*!
         *  Extend the contained signals from the parent abstraction definition.
         *
         *      @param [in] extendAbstraction  The extended abstraction definition.
         */
        void extendSignals(QSharedPointer<const AL_IPXACTModels::AbstractionDefinition> extendAbstraction);

        /*!
         *  Sets the editor layout.
         */
        void setupLayout();

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! Contains tabs for wire and transactional ports.
        QTabWidget portTabs_;

        //! Interface for accessing port abstractions.
        AL_KactusAPI::PortAbstractionInterface* portInterface_;

        //! Interface for accessing extened port abstractions.
        AL_KactusAPI::PortAbstractionInterface* extendInterface_;

        //! The abstraction definition ports model.
        AbstractionPortsModelEx* portModel_;

        //! Editor for wire ports.
        AbstractionPortsEditorEx* wirePortsEditor_;

        //! The edited abstraction definition.
        QSharedPointer<AL_IPXACTModels::AbstractionDefinition> abstraction_ = nullptr;

        //! The library interface.
        AL_KactusAPI::LibraryInterface* libraryHandler_;
 
    };

}; // end of 'namespace AL_UI'

