//-----------------------------------------------------------------------------
// File: InterfaceModeStack.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 20.06.2012
//
// Description:
// Container for editor on the general tab of a bus interface editor.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>

#include "BusIfInterfaceMaster.h"
#include "BusIfInterfaceMonitor.h"
#include "BusIfInterfaceMSlave.h"
#include "BusIfInterfaceSlave.h"
#include "BusIfInterfaceSystem.h"
#include "BusIfInterfaceMirroredMaster.h"





namespace AL_UI
{
    class BusIfGeneralTab;

    //-----------------------------------------------------------------------------
    //! This widget stack contains the different editors to edit interface mode specific details of bus interface.
    //-----------------------------------------------------------------------------
    class InterfaceModeStack : public QStackedWidget
    {
	    Q_OBJECT

    public:

        /*!
	     *  The constructor.
	     *
	     *      @param [in] busInterface        Interface for accessing bus interfaces.
         *      @param [in] busName             Name of the edited bus interface.
	     *      @param [in] component           The component being edited.
	     *      @param [in] parameterFinder     The parameter finder.
	     *      @param [in] handler             The instance that manages the library.
	     *      @param [in] expressionParser    The expression parser.
	     *      @param [in] parent              The owner of this stack.
	     */
        InterfaceModeStack(AL_KactusAPI::BusInterfaceInterface* busInterface,
            std::string const& busName,
            QSharedPointer<AL_IPXACTModels::Component> component,
            QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
            AL_KactusAPI::LibraryInterface* handler,
            QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
            QWidget* parent);

	    /*!
         *  The destructor.
         */
	    virtual ~InterfaceModeStack() = default;

	    /*!
         *  Refresh the contents of the stack's editors.
         */
	    void refresh();

        /*!
         *  Change the name of the edited bus interface.
         *
         *      @param [in] newName     New name of the edited bus interface.
         */
        void nameChanged(std::string const& newName);

    public slots:

	    /*!
         *  Select the correct editor for the given interface mode.
	     *
	     *      @param [in] mode The mode for the bus interface.
         */
	    void setMode(General::InterfaceMode mode);

    signals:

	    /*!
         *  Emitted when the state of one of the editors change.
         */
	    void contentChanged();

        /*!
         *  Increase the number of references made to the selected parameter.
         *
         *      @param [in] id      The id of the selected parameter.
         */
        void increaseReferences(QString const& id);

        /*!
         *  Decrease the number of references made to the selected parameter.
         *
         *      @param [in] id      The id of the selected parameter.
         */
        void decreaseReferences(QString const& id);

    private:
	
        //! No copying. No assignment.
	    InterfaceModeStack(const InterfaceModeStack& other);
	    InterfaceModeStack& operator=(const InterfaceModeStack& other);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

	    //! Interface for accessing bus interfaces.
        AL_KactusAPI::BusInterfaceInterface* busInterface_;

        //! Name of the edited bus interface.
        std::string busName_;

        //! The master interface.
	    BusIfInterfaceMaster master_;

        //! The slave interface.
	    BusIfInterfaceSlave slave_;

        //! The system interface.
	    BusIfInterfaceSystem system_;

        //! The mirrored master interface.
        BusIfInterfaceMirroredMaster mirroredMaster_;

        //! The mirrored slave interface.
	    BusIfInterfaceMSlave mirroredSlave_;

        //! The mirrored system interface.
	    BusIfInterfaceSystem mirroredSystem_;

        //! The monitor interface.
	    BusIfInterfaceMonitor monitor_;
    };

}; // end of 'namespace AL_UI'

