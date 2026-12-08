//-----------------------------------------------------------------------------
// File: PhysicalPortDeleteCommand.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Esko Pekkarinen
// Date: 30.09.2015
//
// Description:
// Undo command for removing a physical port in component.
//-----------------------------------------------------------------------------

#pragma once








namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! Undo command for removing a physical port in component.
    //-----------------------------------------------------------------------------
    class DeletePhysicalPortCommand : public QUndoCommand
    {

    public:
        /*!
         *  Constructor.
         *
         *      @param [in] component  The component from which to delete a physical port.
	     *      @param [in] port       The port to delete.
         *      @param [in] parent     The parent command.
         */
       DeletePhysicalPortCommand(QSharedPointer<AL_IPXACTModels::Component>, QSharedPointer<AL_IPXACTModels::Port> port, QUndoCommand* parent = 0);

        /*!
         *  Destructor.
         */
        ~DeletePhysicalPortCommand();

        /*!
         *  Undoes the command.
         */
        virtual void undo();

        /*!
         *  Redoes the command.
         */
        virtual void redo();

    private:
        // Disable copying.
       DeletePhysicalPortCommand(DeletePhysicalPortCommand const& rhs);
       DeletePhysicalPortCommand& operator=(DeletePhysicalPortCommand const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The target component model.
        QSharedPointer<AL_IPXACTModels::Component> component_;

        //! The port to delete.
	    QSharedPointer<AL_IPXACTModels::Port> port_;
    };

    //-----------------------------------------------------------------------------

}; // end of 'namespace AL_UI'

